//Variables that belong only to this implementation, tho may change
//Battery voltage information
#define REFERENCE_VOLTAGE 3.3f //analog reference voltage (the board is powered by 3.3V)
#define BATTERY_FULL_VOLTAGE 4.2f
#define ADC_RES_BITS 12 //ADC resolution (bits) - ???
#define ADC_STEPS ((1 << ADC_RES_BITS) - 1) //number of steps -> 2^ADC_RES_BITS - 1