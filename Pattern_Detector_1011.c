/* =============================================================================
 UPC - EETAC - CSD - http://digsys.upc.edu 
  
PATTERN DETECTOR DAVID 
Thus, this example can be used to adapt other FSM containing a small number 
of states. 

============================================================================= */

// This general header file includes the device specific headers like
// "pic18f4520.h". This file contains all the microcontroller declarations.
#include <xc.h>  
#include "lcd.h"  //we add the lcd library
#include <stdio.h>   //we add the library to use the sprintf c command
/* 	============================================================================
	Definitions 
   	========================================================================= */

// Our counter has 5 states defined as follows:
#define 	Zero_Bits 			'A'	//States enumeration. "Char"
#define 	One_bit 			'B'
#define 	Two_Bits 			'C'
#define 	Three_Bits 			'D'
#define 	Pattern_Detected 	'E'

/* 	============================================================================
	Function prototypes
   	========================================================================= */
// The three basic functions to organise the code to emulate a FSM
void init_system (void);         
char state_logic(void);
char output_logic(void);    
static char var_buf;
//The interrupt service routine (ISR) to detect the Var_CLK_Flag (external INT0)
// or the ST_SP signal (RB interrupt, or the TMR2 interrupt
static void interrupt ISR(void); 

// The auxiliary functions to read/poll and write port pins and be able to
// organise the software variables, to make the main program hardware
// independent and compatible for many microcontrollers. 
void write_outputs (void);
void read_inputs(void);  

/* 	============================================================================
	Global variables  
  	========================================================================= */
// Even if some variables are 'bit' type, we use 'char' (byte) to make them easy 
// to watch while debugging.
static char Var_T; //input 
static char Var_Z; //ouput
static float  n;  //number of outputs 
static char n_ASCII[6]; //ascii to write in the LCD

static int aux; //auxiliar number to provoque the sampling every 200 ms 
//The flag that will be set from the interrupt service routine to indicate that 
// a new CLK_Flag has arrived
static char Var_CLK_Flag;	
static char Var_LCD_Flag; //write in the lcd

// Initial state 
static char current_state = Zero_Bits;	

static char var_TMR2_prescaler_TC_N1;	// prescaler terminal count value N1
static char var_TMR2_TC_N2;				// TMR2 terminal count value N2
static char var_TMR2_postscaler_TC_N3; 	// postscaler terminal count value N3
static char var_TMR2_postscaler;


void main(void){
    init_system ();
    while(1) {                      /* loop forever the FSM */
		if (state_logic()) break;
		if (output_logic()) break;
    }
    while (1){
        __nop();//The system has crashed in an illegal state and needs attention
                //This second infinite loop is never reached in normal operation
    }           // The only way to scape is clicking reset (CD)
}	

/* 	============================================================================
	Function definitions
  	========================================================================= */

//*****************************************************************************
//State variable logic routine  (The CC1)
//*****************************************************************************
char state_logic(void){
	char error = 0;	

     //sample input values so that the CC1 can decide transitions
    read_inputs();
	if (Var_CLK_Flag == 1){ //every 200ms 
		Var_CLK_Flag = 0; //reset the flag
    	switch (current_state) {
            case Zero_Bits:				
                if (Var_T == 1){
                    current_state = One_bit;                         
                }
                else{
                    current_state = Zero_Bits;  
                }                    
            break;

            case One_bit:				
                if (Var_T == 0) current_state = Two_Bits;                         
                else current_state = One_bit;                    
            break;
            
            case Two_Bits:		
                             
                if (Var_T == 1) 
                    current_state = Three_Bits; 
				else current_state = Zero_Bits; 				
            break;

            case Three_Bits:				
                if (Var_T == 1) 
                    current_state = Pattern_Detected;   
				else current_state = Two_Bits; 
            break;
            case Pattern_Detected:	
				Var_LCD_Flag = 1;//to write in the LCD 
                if (Var_T == 1) 
                    current_state = One_bit; 
				else current_state= Two_Bits;
				
            break;
            

            default:
            // If no states have been selected, there is an error
            // and the systems must be stopped                     
                error = 1;	
            break;
        }
	
	}
	return (error);
}

//*****************************************************************************
//Output logic routine (The combinational circuit CC2)
//*****************************************************************************
char output_logic(void){
unsigned char error = 0;	 
	switch (current_state) {	
		case Zero_Bits:
            Var_Z = 0;
			
			break;
		case One_bit:
            Var_Z = 0;
			
			break;
		case Two_Bits:
            Var_Z = 0;
			
			break;
		case Three_Bits:
            Var_Z = 0;
			
			break;
		case Pattern_Detected:
            
			Var_Z = 1;
			if(Var_LCD_Flag ==1) //we update the value n in the lcd every time the pattern is detected
			{
				
				n=n+1;
				lcd_home2();
				sprintf(n_ASCII,"%.1f",n);
				lcd_puts(n_ASCII);
				Var_LCD_Flag = 0;
            }
            
			break;

		default:
			error = 1;	// If no states have been selected, there is an error
						// and the systems must be stopped 
			break;
	}
    write_outputs(); // The interface with the hardware to convert variables 
					 // into voltages at a given microcontroller pin. 
    
	return (error);

}

//***************************************************************************
//Interrupt Service Routine 
//***************************************************************************

static void interrupt ISR (void){	//"interrupt" is the key word here
	GIE = 0; 		//Disable interrupts while attending one of them ...

	 if (TMR2IF == 1) { //TMR2If is every 1 ms in this case but as in this case the t input is 10 hz we make the clk flag high every 10hz too
		if(aux==199) // when aux = 200 ms 
		{
			
			
			Var_CLK_Flag = 1;
			
			aux=0;
		}	
		else
		{
			
			aux=aux+1; //aux = aux + 1ms 
		}
		
		TMR2IF = 0;   //Reset the TMR2IF
	} 		
	GIE = 1; 		//Enable interrupts 
}


/* =============================================================================
 Scan inputs and process the bits so that we can set our convenient variables 
 many of the variables are "char" because we can easily monitor them using
 the watch window for debugging purposes.
  =========================================================================== */
void read_inputs (void){     

// Like in P9, read the port, mask the bit of interest and set the variable 
    Var_T = (PORTB & 0b01000000)>>6;
    
}

/* =============================================================================
	Driving the output pins. Let's drive the output ports, converting 
	microcontroller variables into electrical signals.    
   ========================================================================== */
void write_outputs(void){
	
    //To write a given output pin:
    // Read and mask to preserve all the bits not to be written
	PORTC=(Var_Z&0b00000001)<<7;
    // Shift the bit of interest to the pin position, compose the port bits (OR)
    // and write the port


    //The same procedure to write the Q(3..0) to the assigned PORTD pins (7..4)

 
}


//*****************************************************************************
// Initialise the microcontroller system  
//*****************************************************************************
void init_system (void){
// Configuration bits

// These are the configuration bits translated to the XC8 Compiler
// Microcontroller general configuration bits. You don't have to change them.
// PIC18F4520 Configuration Bit Settings. They can be generated automatically 
// in the MPLAB X IDE

// CONFIG1H
#pragma config OSC = XT       // Oscillator Section bits (XT oscillator)
#pragma config FCMEN = OFF     
// Fail-Safe Clock Monitor E bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       
// Internal/External Osc Switch-over bit (Oscillator Switch-over mode disabled)

// CONFIG2L
#pragma config PWRT = ON       // Power-up Timer E bit (PWRT enabled)
#pragma config BOREN = SBORDIS 
// Brown-out Reset E bits (Brown-out Reset enabled in hardware 
// only (SBOREN is disabled))
#pragma config BORV = 3    // Brown Out Reset Voltage bits (Minimum setting)

// CONFIG2H
#pragma config WDT = OFF
// Watchdog Timer E bit (WDT disabled (control is on the SWDTEN bit))
#pragma config WDTPS = 32768    
// Watchdog Timer Postscale Sect bits (1:32768)

// CONFIG3H
#pragma config CCP2MX = PORTC  
// CCP2 MUX bit (CCP2 input/output is multiplexed with RC1)
#pragma config PBADEN = OFF    
// PORTB A/D E bit (PORTB<4:0> pins are configured 
// as digital I/O on Reset)
#pragma config LPT1OSC = OFF   
// Low-Power Timer1 Oscillator E bit (Timer1 configured for 
// higher power operation)
#pragma config MCLRE = ON
// MCLR Pin E bit (MCLR pin enabled; RE3 input pin disabled)
 
// CONFIG4L
#pragma config STVREN = ON      
// Stack Full/Underflow Reset E bit (Stack full/underflow will cause Reset)
#pragma config LVP = OFF
// Single-Supply ICSP E bit (Single-Supply ICSP disabled)
#pragma config XINST = OFF
// Extended Instruction Set E bit (Instruction set extension and Indexed 
// Addressing mode disabled (Legacy mode))

// CONFIG5L
#pragma config CP0 = OFF
// Code Protection bit (Block 0 (000800-001FFFh) not code-protected)
#pragma config CP1 = OFF        
// Code Protection bit (Block 1 (002000-003FFFh) not code-protected)
#pragma config CP2 = OFF        
// Code Protection bit (Block 2 (004000-005FFFh) not code-protected)
#pragma config CP3 = OFF        
// Code Protection bit (Block 3 (006000-007FFFh) not code-protected)

// CONFIG5H
#pragma config CPB = OFF        
// Boot Block Code Protection bit 
// (Boot block (000000-0007FFh) not code-protected)
#pragma config CPD = OFF        
// Data EEPROM Code Protection bit (Data EEPROM not code-protected)

// CONFIG6L
#pragma config WRT0 = OFF       
// Write Protection bit (Block 0 (000800-001FFFh) not write-protected)
#pragma config WRT1 = OFF       
// Write Protection bit (Block 1 (002000-003FFFh) not write-protected)
#pragma config WRT2 = OFF       
// Write Protection bit (Block 2 (004000-005FFFh) not write-protected)

#pragma config WRT3 = OFF       
// Write Protection bit (Block 3 (006000-007FFFh) not write-protected)

// CONFIG6H
#pragma config WRTC = OFF       
// Configuration Register Write Protection bit (Configuration registers 
// (300000-3000FFh) not write-protected)
#pragma config WRTB = OFF
// Boot Block Write Protection bit (Boot block (000000-0007FFh) 
// not write-protected)
#pragma config WRTD = OFF
// Data EEPROM Write Protection bit (Data EEPROM not write-protected)

// CONFIG7L
#pragma config EBTR0 = OFF      
// Table Read Protection bit (Block 0 (000800-001FFFh) not protected from 
// table reads executed in other blocks)
#pragma config EBTR1 = OFF      
// Table Read Protection bit (Block 1 (002000-003FFFh) not protected from 
// table reads executed in other blocks)
#pragma config EBTR2 = OFF      
// Table Read Protection bit (Block 2 (004000-005FFFh) not protected from table 
// reads executed in other blocks)
#pragma config EBTR3 = OFF      
// Table Read Protection bit (Block 3 (006000-007FFFh) not protected from table 
// reads executed in other blocks)

// CONFIG7H
#pragma config EBTRB = OFF      
// Boot Block Table Read Protection bit (Boot block (000000-0007FFh) 
// not protected from table reads executed in other blocks)

    /* -+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+*/
// Initialise starts here:

/* All the PORTA, PORTB and PORTE is set to be digital I/O (The can be 
     * defined as analogue inputs*/
    ADCON1 	= 0x0F;	// read the datasheet chapter on the A/D converter
// All unused pins are defined as outputs and reset
   
	PORTB 	= 0x00;         // Reset all Flip-Flops at PORTB                
	LATB 	= 0x00;         
	TRISB 	= 0b01000000; 	// RB6 is input t
    
	PORTC 	= 0x00;         
	LATC 	= 0x00;
	TRISC 	= 0b00000000;	  
    


	var_TMR2_prescaler_TC_N1 = 0b00000011; // (1/16)
	var_TMR2_TC_N2 = 24; 
	var_TMR2_postscaler_TC_N3 = 0b00000100; //(5 is a 1/4 division)
	//The TMR2 interrupts is evey 1 ms beacuse Tp=4/8MHz*16*125*5=1000 us
	var_buf = T2CON & 0b11111100; 
    T2CON = var_buf | var_TMR2_prescaler_TC_N1; 
            //T2CKPS0 = 1; // "11" programs a 1:16 prescaler value        
            //T2CKPS1 = 1;

    PR2 = var_TMR2_TC_N2;
    var_buf = T2CON & 0b10000111; 
    T2CON = var_buf | var_TMR2_postscaler_TC_N3<<3;
		
	TMR2ON = 1; // Start TMR2/* 	============================================================================
	TMR2IE = 1; // Enable TMR2 interrupts  	Main function 
	Var_CLK_Flag = 1; 
	IPEN = 0; 	// Interrupt priority disabled
	PEIE = 1;   // Disable all the other sources of interrupt
	GIE = 1;		// Global interrupts allowed 
	lcd_init(FOURBIT_MODE); //It only has this message beacuse as the specificacions says the pattern detector is functioning continuosly and it is continuosly detecting patterns
	lcd_clear();
    lcd_home();						// select line 1
    lcd_puts("Patron detectado");
    lcd_home2();			// select line 2 to write
    lcd_puts("0");
	lcd_goto2(3); 
	lcd_puts("veces");
    Var_LCD_Flag = 1;

}

