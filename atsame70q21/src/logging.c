#include <stdint.h>

#include "logging.h"
#include "common.h"
#include "uart.h"
#include "rtt.h"

// define default logging macros
static Uart* PC_UART = UART0;

#define DEFAULT_LOG(x) uart_transmit_string(PC_UART, x)


static void send_header(char* fileName, int lineNumber){

    #if BASESTATION == 1
    DEFAULT_LOG("BASE");
    #endif

    #if DEBUG_MODE == 1
    DEFAULT_LOG("DBG");
    #endif
    DEFAULT_LOG("[");
    DEFAULT_LOG(fileName);
    DEFAULT_LOG(":");
    
    // TODO: Find a way to make this generic ie not rely on a specific uart call
    uart_transmit_dec(PC_UART, lineNumber);
    
    DEFAULT_LOG(":");

    uart_transmit_dec(PC_UART, rtt_get_counter());

    DEFAULT_LOG("ms] ");
}

static void send_termination(){
    DEFAULT_LOG("\r\n");
}

void print_log_message(char* fileName, int lineNumber, char* message)
{
    send_header(fileName, lineNumber);
    DEFAULT_LOG(message);
    send_termination();
};

void convert_to_string(char* buffer, uint32_t h) { 
    itoa(h, buffer, 10);
}

void uint_to_string(char* buffer, uint32_t h, uint32_t base) { 
    itoa(h, buffer, base);
}

void log_init()
{
    uart_init(PC_UART, UART_DEFAULT_BAUD_RATE, UART_NO_PARITY); 
}


void log_init_uartn(Uart* uartn){
    PC_UART= uartn;
    log_init();
}
