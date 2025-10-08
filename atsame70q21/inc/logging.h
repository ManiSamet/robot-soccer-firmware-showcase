/*  logging.h

    February 18th 2024
    Dan Renardson
    SFU Robot Soccer
*/
#ifndef LOGGING_H
#define LOGGING_H

#define LOG(message) print_log_message(__FILE__, __LINE__, message)
#define LOGd(number) {char buffer[20]; convert_to_string(buffer, number); print_log_message(__FILE__, __LINE__, buffer);}
#define LOGh(number) {char buffer[20]; uint_to_string(buffer, number, 16); print_log_message(__FILE__, __LINE__, buffer);}


#include "uart.h"

// TODO: Make functions for game-time logging communications and telemetry

void log_init_uartn(Uart* uartn);
void print_log_message(char* fileName, int lineNumber, char* message);
void log_init();
void convert_to_string(char* buffer, uint32_t h);
void uint_to_string(char* buffer, uint32_t h, uint32_t base);

#endif // LOGGING_H