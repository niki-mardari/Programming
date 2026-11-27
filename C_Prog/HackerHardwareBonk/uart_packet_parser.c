// Parsing an imaginary uart packet 

#include <stdio.h>
#include <stdint.h>

// Predefined array positions 
#define HEADER_INDEX 0U
#define DEVICE_ID_INDEX 1U
#define TEMPERATURE_INDEX 2U
#define STATUS_INDEX 3U
#define END_INDEX 4U

// Valid array values
#define VALID_HEADER 0xAA
#define VALID_ENDBYTE 0x55

/*
0000 0000
0000 0000 
0000 0000 
0000 0000 
0000 0000
*/

// Predefined status masks
#define SENSOR_READY (1U << 0)
#define BATTERY_LOW (1U << 1)
#define DATA_AVAILABLE (1U << 2)
#define SENSOR_ERROR (1U << 3)

uint8_t packet[5] = {
    0xAA,   // Header
    0x03,   // Device ID
    0x19,   // Temperature
    0x05,   // Status flags
    0x55    // End byte
};

/*
Byte 0 → Header       must equal 0xAA
Byte 1 → Device ID
Byte 2 → Temperature  unsigned °C
Byte 3 → Status register
Byte 4 → End byte     must equal 0x55

// Status flags byte:
Bit 0 → SENSOR_READY
Bit 1 → BATTERY_LOW
Bit 2 → DATA_AVAILABLE
Bit 3 → SENSOR_ERROR
*/

/*
1.Checks whether the header is 0xAA.
2.Checks whether the end byte is 0x55.
3.If either is wrong, print "Invalid packet" and stop processing.
4.Print the device ID.
5.Print the temperature.
6.Decode and print every active status flag.
*/
void decodeStatus(uint8_t status);
int isHeaderInvalid(uint8_t header);
int isEndInvalid(uint8_t endbyte);
void printPackets(uint8_t* packets, uint8_t order);

int main(){
   
    if(isHeaderInvalid(packet[HEADER_INDEX]) || isEndInvalid(packet[END_INDEX])) {
        return 0;
    }
    else{
        printPackets(packet, DEVICE_ID_INDEX);
        printPackets(packet, TEMPERATURE_INDEX);
        decodeStatus(packet[STATUS_INDEX]);
    }

    return 0;
}

// Expected Values:
// 0x03
// 25 degrees C
// Status Reg = 0000 0101
// So SENSOR_READY, DATA_AVAILABLE


void decodeStatus(uint8_t status){ // Pass value by copy, no need to modify
    for(uint8_t i = 0; i < 4; i++){
        // Loop through each bit
        if(status & (1U << i)){
            switch(i){
                case 0: 
                    printf("\nSENSOR_READY"); 
                    break;
                case 1: 
                    printf("\nBATTERY_LOW"); 
                    break;
                case 2:
                    printf("\nDATA_AVAILABLE"); 
                    break;
                case 3:
                    printf("\nSENSOR_ERROR"); 
                    break;
            }
        }
    }
}

int isHeaderInvalid(uint8_t header){
    if(header != VALID_HEADER){
        printf("Invalid Header!");
        return 1;
    }
    else {
        return 0;
    }
}

int isEndInvalid(uint8_t endbyte){
    if (endbyte != VALID_ENDBYTE){
        printf("Invalid ENDBYTE!");
        return 1;
    }
    else {
        return 0;
    }
}

void printPackets(uint8_t* packets, uint8_t order){
    switch(order){
        case 0:
            printf("\n\nHeader = 0x%02X\n", packets[order]);
            break;
        case 1:
            printf("\n\nDevice ID = 0x%02X\n", packets[order]);
            break;
        case 2:
            printf("\n\nTemperature = %u degrees C\n", packets[order]);
            break;
        case 3:
            printf("\n\nStatus register = 0x%02X\n", packets[order]);
            break;
        case 4:
            printf("\n\nEnd byte   = 0x%02X\n", packets[order]);
            break;
    } 
}