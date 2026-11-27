// Similar to control_register.c but this time operations implemented as functions 

#include<stdio.h>
#include<stdint.h>

// Predefined masks 
#define ENABLE_SENSOR (1U << 0)
#define ENABLE_LED (1U << 1)
#define ENABLE_BUZZER (1U << 2)
#define ENABLE_LOGGING (1U << 3)

// Control Register 
uint8_t control_reg = 0b00000000;
uint8_t *reg = &control_reg;  

// Prototype functions 
void setBits(uint8_t *reg, uint8_t mask){
    *reg |= mask;
}
void clearBits(uint8_t *reg, uint8_t mask){
    *reg &= ~(mask);
}

uint8_t isBitSet(uint8_t reg, uint8_t mask){
    return (reg & mask) != 0;
}

void isFeatureSet(uint8_t reg, uint8_t mask){
            switch(mask){
                case ENABLE_SENSOR:
                    isBitSet(reg, mask) ? printf("\nSensor Enabled") : printf("\nSensor Disabled");
                    break;
                case ENABLE_LED:
                    isBitSet(reg, mask) ? printf("\nLED Enabled") : printf("\nLED Disabled");
                    break;
                case ENABLE_BUZZER: 
                    isBitSet(reg, mask) ? printf("\nBuzzer Enabled") : printf("\nBuzzer Disabled");
                    break;
                case ENABLE_LOGGING:
                    isBitSet(reg, mask) ? printf("\nLogging Enabled") : printf("\nLogging Disabled");
                    break;
                default:
                    break;
            }
}

/*
// Steps to do:
1. Enable SENSOR
2. Enable LED
3. Enable BUZZER
4. Disable LED
5. Check whether SENSOR is enabled
6. Check whether LED is enabled
7. Print the final register as hexadecimal
*/

int main(){

    setBits(reg, ENABLE_SENSOR);
    setBits(reg, ENABLE_LED);
    setBits(reg, ENABLE_BUZZER);

    clearBits(reg, ENABLE_LED);

    if(isBitSet(control_reg, ENABLE_SENSOR)) printf("\nSensor enabled!");
    if(isBitSet(control_reg, ENABLE_LED)) printf("\nLED enabled");
    else printf("\nLED not enabled");

    fprintf(stdout, "\nControl Register = 0x%02X", control_reg);

    isFeatureSet(control_reg, ENABLE_LED);

    return 0;
}