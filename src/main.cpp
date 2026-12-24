//Start of Program

#define F_CPU 10000000UL // Setting Clock Frequency as 10MHz, uses External Clock

#define Charge PD2
#define Discharging PD3

//Importing Libraries
#include <avr/io.h>
#include <stdio.h>
#include <stdlib.h>
#include <ADC.h>
#include <uart_transmit.h>
#include <util/delay.h>
#include <string.h>
#include <LCD.h>

//Main Function
int main(void)
{
    DDRD = 0xFF; //Set Port B as output
    UART_Start(); //Starting UART communication
    adc_init(); //Initializing Analog to Digital Converter
    lcd_start(); //LCD for Direct Atmega16A

    uint16_t adc; //Stores adc value
    uint16_t adc_ref;
    char adc_ref_char[20];
    uint16_t count; //Stores no of ticks
    uint32_t raw_time = 0; //Srores the total ticks
    const double one_tick = 8.0/F_CPU; //One Tick, prescaler at 8
    double time = 0; //Stores Time
    const double resistance = 10080.0; //Actual Resistance in t = RC
    double capacitance = 0; //Stores Capacitance
    int overflow = 0; //Stores OverFlow
    char capacitance_value[20];

    /*
    
    char ticked[20];
    char overflowed[20];
    char time_elapsed[20];
    char Raw[20];
    char val[20];
    */
    
    uint8_t started = 0; //Check Point to Start Timer

    adc_ref = adc_read(1);
    _delay_ms(50);
    sprintf(adc_ref_char,"%u",adc_ref);
   
    TCCR1A = 0x00;   // Normal mode
    TCCR1B = 0x00;   // Timer stopped
    
    //We using Timer1 at 16 Bit so it has 65536 ticks which is 2^16

    lcd_cmd(0x80);
    //lcd_string("    Afentec");
    lcd_string(adc_ref_char);
    _delay_ms(2);

    //Entering Into Loop of Main Program
    while (1)
    {
        

        adc = adc_read(0); //Reads ADC Value at Port A in A0

        
        if ((adc <= 200)) //Checks if ADC is Less than 200 means No Capacitor Charged or Connected
        {
            TCCR1B = 0x00;      // Stop timer

            PORTD |= (1<<Charge); //Turn On Port B in B1 for Charging
            UART_Send("Charging "); //Displays the Status as Charging
            _delay_ms(2);

            //Code For Direct LCD from Atmega16A
            lcd_string("                      ");
            _delay_ms(2);
            lcd_cmd(0xC0);
            _delay_ms(2);
            lcd_string("Charging");
            
            _delay_ms(2000); //Charging for only 2 seconds


            PORTD &= ~(1<<Charge); //Turn of Charging

            //This Condition Run Countinously If Capacitor is Not Inserted
            
        }

        if ((adc > 350) && (started == 0)) // Checks if Charged Capacitor Connected
        {
            
            TCNT1 = 0;                  //Starts the Timer        // Reset timer
            //TCCR1B = (1 << CS10); // Start timer, no prescaling (prescaler = 1)
            //TCCR1B = (1<<CS12) | (1<<CS10); // Start timer, prescaler 1024
            TCCR1B = (1<<CS11);   //Prescale 8
            started = 1; //This Prevents from this coindtion runs continously, then it will count timers for every time
        }
        
       

        if ((TIFR & (1<<TOV1)) && (adc > 350)) //Cheking for Overflow, in this Setup Overflow Time is 6.5 ms only 
        {   
            overflow++; //Iterate Overflow
            TIFR |= (1<<TOV1);// Overflow Flag Cleared, Making Steps Clear for Next Overflow
            UART_Send("Measuring");
            

        }
        
        
        if ((adc <= 350) && (started == 1)  && (adc >= 200)) //Real Capacitance Cheking, It Checks the Capacitor reached its 36.8% of Charged Value, means 1 Time constant
        {
            TCCR1B = 0x00;      // Stop timer
            
            count = TCNT1; //In this How Many Ticks are Stored
            UART_Send("Measuring");
            _delay_ms(300);

            //Code For Direct LCD from Atmega16A
            lcd_string("                                  ");
            _delay_ms(2);
            lcd_cmd(0xC0);
            _delay_ms(2);
            lcd_string("Measuring");
            _delay_ms(300);

            raw_time = ((uint32_t)overflow * 65536UL) + count; //Calculating the Total Ticks
            time = (raw_time*one_tick); //Measure the Time in Seconds

            //dtostrf(time,0,3,time_elapsed);
            //UART_Send(time_elapsed);
           // _delay_ms(1000);

            capacitance = (time/resistance)*1000000.0; //Real Hero Calculating the Capacitance
            dtostrf(capacitance,0,2,capacitance_value);
            strcat(capacitance_value," uF");
            UART_Send(capacitance_value); //Real Heroine Sending Capacitance Value to Display
            _delay_ms(3000);

            //Code For Direct LCD from Atmega16A
            lcd_string("                                     ");
            _delay_ms(2);
            lcd_cmd(0xC0);
            _delay_ms(2);
            lcd_string(capacitance_value);
            _delay_ms(3000);

            //Resetting the Values So that Next Calculation Will Not Affected
            time = 0;
            capacitance = 0;
            raw_time = 0;
            count = 0;
            overflow = 0; // Very Important to set zero after a calculation,Otherwise it iterates time, Will Be HEAD ACHE
            started = 0;        // Ready for next measurement
            TCCR1A = 0x00;   // Normal mode
            TCCR1B = 0x00;   // Timer stopped
        }

    }
}


//End of Program