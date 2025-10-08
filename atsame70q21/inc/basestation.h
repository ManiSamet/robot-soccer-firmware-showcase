
#ifndef BASESTATION_H
#define BASESTATION_H
//#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define N_ROBOTS 6 // there are 6 robots in a game
#define COMMAND_SIZE 5 // number of bytes per command for each robot
                       // therefore the payload for each packet is 6*7 = 42 bytes

/* Defining the bit bang interfaces that we need */
// static spi_bb_t sx1280_spi_bb_dev_board = {
//     .bitrate  = RF_SPI_BB_DEFAULT_BITRATE
// };
// This is the default bitrate for SPI, used for Dev board and motherboard SPI communication
#define RF_SPI_BASESTATION_BITRATE 1000000


/* RF command stucture type
 * 
 * leadingZeros -> the first two bits of every command will always be padded with zeros
 *                 this is because we need every command to be an integer number of bytes such that it can be recieved by the UART interrupt handler
 *                 UART interrupt handler can only recieve one byte at a time
 * 
 * id -> How we differentiate the robots from eachother. Each robot will have its own unique ID. 
 *       Each packet transmitted from the base station (and recieved by all 6 robots) will contain commands for all 6 robots
 *       Each robot only pays attention to the command beginning with its ID
 * 
 * dribble -> this field only needs one bit since the dribbler is either on or it's off
 *            speed is either constant or scales with robot speed such that robot can figure it out on its own
 * 
 * kick -> turning this bit on corresponds with starting charging the kicker
 *         turning this bit off again discharges the kicker and kicks the ball
 *         we are assuming that we send RF packets at a fixed rate, 
 *         therefore charging the kicker for a specific time is done by keeping kick on for a certain number of packets
 * 
 * driveSpeed -> Speed to drive along the forwards/backwards axis
 *               TODO: clarify whether this is in m/s or simply throttle value
 * 
 * strafeSpeed -> Speed to drive along the left/right axis
 *                left is negative, right is positive
 *                TODO: clarify whether this is in m/s or simply throttle value
 * 
 * rotateSpeed -> Speed to turn robot yaw-wise (ajust heading)
 *                left is negative (counter-clockwise), right is positive (clockwise)
 *                *direcions assume robot viewed from above
 *                TODO: clarify whether this is in rad/s, deg/s or simply throttle value
 * 
 */

/* we have one global RF packet array which consists of 6 commands, one for each robot
 * as UART data comes in, it gets put into this array and sent once full
 * since each command is exactly 54 bits long, after we recieve 6*54 = 324 bits of data over uart
 * we know a command is finished and we should initiate SPI transfer to the RF board so it can transmit
 */

//Bit masking of the command attributes (First Byte)
typedef enum{
    ID_MASK = (0xF << 2), 
    dribble_MASK = (1 << 6),
    kick_MASK = (1 << 7),
}command_mask;

typedef union {
    struct {
        uint32_t crc : 16;       
        uint32_t id : 4;
        signed int forward : 4; 

        signed int left : 4; 
        uint32_t rotation : 4;  

        uint32_t dribbler : 2; 
        uint32_t chipper : 2; 
        uint32_t kicker : 4; 
    } __attribute__((packed));

    uint8_t bytes[COMMAND_SIZE];
} rf_command_packet_t;


void parse_command(rf_command_packet_t command);
void basestation_main();
void print_command(rf_command_packet_t* cmd);
uint16_t crc16_ccitt(const uint8_t* data, size_t length); 
#endif // BASESTATION_H