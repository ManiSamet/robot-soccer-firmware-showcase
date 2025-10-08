#include "robot_assert.h"
#include "led.h"
#include "logging.h"
#include "robot.h"

void rassert(int value, char *fileName, int lineNumber, char *message) {
  if (value == 0) {
    print_log_message(fileName, lineNumber, message);
  }

#if DEBUG_MODE == 1
  while (!value) {

    print_log_message(fileName, lineNumber, message);
    // led_print(2, 01, 1);
    // led_print(2, 11, 1);
    delay_ms(500);
  }
#endif
}
