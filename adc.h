
#include<lpc21xx.h>

// ADC channel selection definitions
#define AIN0 0
#define AIN1 1
#define AIN2 2
#define AIN3 3
#define AIN4 4
#define AIN5 5
#define AIN6 6
#define AIN7 7

// Define oscillator frequency as 12 MHz
#define FOSC 12000000

// Define CPU clock frequency as 5 times oscillator frequency
#define CCLK (5*FOSC)

// Define peripheral clock frequency as CCLK/4
#define PCLK (CCLK/4)

// Required ADC clock frequency (3 MHz)
#define ADC_CLK 3000000

// Calculate ADC clock divider value
#define CLK_DIV ((PCLK/ADC_CLK)-1)

// ADC Burst mode bit position
#define BURST 16

// ADC clock divider field starting bit position
#define CLKDIV_POS 8

// ADC Power Down bit position
#define PDN 21

// ADC Start conversion bit position
#define START 24

// ADC Result starting bit position
#define RESULT 6

// ADC Conversion Done flag bit position
#define DONE 31

// Function declarations

// Function to initialize ADC
void init_adc(void);

// Function to read ADC value and calculate analog voltage
void read_adc(int chno, int *dval, float *aval);

// Function to display temperature on LCD
void temp_display(float);
