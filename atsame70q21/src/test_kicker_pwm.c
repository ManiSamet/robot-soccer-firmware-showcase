// #include "test_kicker_pwm.h"

//  /* Connect D7 and D2 on J503 */

// extern bldc_motor_t back_right_motor_global; // using PA5 to generate PWM
// volatile uint32_t duty_cycle = 0;

// enum {
//     STATE0,
//     STATE1,
//     STATE2,
//     STATE3,
// };

// static void kicker_pwm_callback(uint32_t data);

// void init_kicker_read_test(){

//     uart_init(UART0, UART_DEFAULT_BAUD_RATE, UART_NO_PARITY); 

//     /* using back right motor as test for kicker pwm */
//     pwm_init(PWM1, F_PCLK);
//     pwm_channel_init(back_right_motor_global.pwm_controller, back_right_motor_global.pwm_channel, 60000); // 400us period
//     pio_set_alt(back_right_motor_global.pwm_pin, back_right_motor_global.pwm_pio_mode);

//     /* start PWM at 50*/
//     int duty = 50;
//     pwm_channel_set_duty(back_right_motor_global.pwm_controller, back_right_motor_global.pwm_channel, 100-duty);
 
//     // 32 Khz rtt. we only care about duty cycle not frequency 
// 	rtt_init(1); 

//     init_test_pin_as_interrupt(kicker_pwm_callback);

//     LOG("Finished initialization");
// }

// void test_kicker_reading(){

//     for (int j = 0; j <10; j++){
//         for (int i = 0; i<=100; i++){
//             // Read duty cycle
//             int x = duty_cycle; // TODO: Put this into a function getter
//             uart_transmit_dec(UART0, x);
//             uart_transmit_string(UART0, "\n");
//             delay_ms(10);

//             // Apply new duty cycle
//             pwm_channel_set_duty(back_right_motor_global.pwm_controller, back_right_motor_global.pwm_channel, 100-i);
//             delay_ms(100);

//         }
//         delay_ms(1000);

//     }
        
// }


// /* Function under test */
// static void kicker_pwm_callback(uint32_t data){
    
//     static uint32_t state = STATE0;
//     static uint32_t t1 = 0;
//     static uint32_t t2 = 0;
//     static uint32_t t3 = 0;
//     static uint32_t state = STATE0;
//     static uint32_t t1 = 0;
//     static uint32_t t2 = 0;
//     static uint32_t t3 = 0;

//     bool rising = data & TEST_PIN.pin;
//     bool rising = data & TEST_PIN.pin;

//     switch (state)
//     {
//     case STATE0:
//         if (rising){
//             t1 = rtt_get_counter();
//             state = STATE1;
//         }
//     switch (state)
//     {
//     case STATE0:
//         if (rising){
//             t1 = rtt_get_counter();
//             state = STATE1;
//         }
        
//         break;
//     case STATE1:
//         break;
//     case STATE1:

//             t2 = rtt_get_counter();
//             state = STATE2;
//         break;
//             t2 = rtt_get_counter();
//             state = STATE2;
//         break;
    
//     case STATE2:
//     case STATE2:

//             t3 = rtt_get_counter();
//             state = STATE3;
//         break;
//     case STATE3:
//             t3 = rtt_get_counter();
//             state = STATE3;
//         break;
//     case STATE3:

//             // div by zero
//             if (t1 != t3){
//                 duty_cycle = 100*(t2-t1)/(t3-t1);
//             }
//             state = STATE0;
//         break;
//     default:
//         break;
//     }
// }
//             // div by zero
//             if (t1 != t3){
//                 duty_cycle = 100*(t2-t1)/(t3-t1);
//             }
//             state = STATE0;
//         break;
//     default:
//         break;
//     }
// }