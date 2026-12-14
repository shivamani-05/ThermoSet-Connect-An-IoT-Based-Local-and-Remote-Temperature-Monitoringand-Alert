
#include<lpc21xx.h>
#include "adc.h"
#include "delay.h"
#include "lcd_defines.h"

// Function to initialize ADC
void init_adc()
{
        // Configure P0.28 pin as ADC input (AD0.1)
        PINSEL1 = PINSEL1 & ~(3 << 2*(28-16));
        PINSEL1 = PINSEL1 | (1 << 2*(28-16));

        // Enable ADC power and configure ADC clock
        ADCR = (1 << PDN) | (CLK_DIV << CLKDIV_POS);
}

// Function to read ADC value from the selected channel
void read_adc(int chno, int *dval, float *aval)
{
        // Clear previous channel selection and START bits
        ADCR &= ~0XFF;

        // Select the required ADC channel
        ADCR |= (1 << chno);

        // Start ADC conversion
        ADCR |= 1 << START;

        // Provide a small delay for ADC conversion
        delay_us(3);

        // Wait until ADC conversion is completed
        while(((ADDR >> DONE) & 1) == 0);

        // Stop ADC conversion
        ADCR &= ~(1 << START);

        // Extract 10-bit digital ADC result
        *dval = ((ADDR >> RESULT) & 0X3FF);

        // Convert digital value into analog voltage
        *aval = (*dval) * (3.3 / 1023);

        // ADCR &= ~(7 << START);
}

// Function to display temperature on LCD
void temp_display(float aval)
{
        int temp;

        // Move LCD cursor to the required position
        cmd_lcd(0x89);

        // Display temperature label
        char_lcd('T');
        char_lcd(':');

        // Convert voltage into temperature (LM35: 10mV per degree Celsius)
        temp = aval * 100;

        // Display temperature value
        int_lcd(temp);

        // Display degree symbol
        char_lcd(0);

        // Display Celsius symbol
        char_lcd('C');
}
