#include <xc.h>
#include "robot/robot.h"

/*
    Initialize the boost converter duty cycle to 0 which creates
    a soft-start and reduces inrush current of the boost converter.
*/
volatile uint16_t duty = 0;

/*
    This is the value to be written to the DAC (controls the output
    voltage regulation). This value is de-coupled from m_bst_v_set_ptr.
*/
volatile uint8_t dac_val = 0;

/// @brief Refer to the MCP4725A0T-E/CH data sheet.
/// @param dac_val
void set_ref_voltage(uint32_t dac_val)
{

    if (dac_val > 4095)
    {
        dac_val = 4095; // clamp the max value

        // 5 / 2 = 2.5 V -----> 4095 / 2
        //  set_ref_voltage(0); // should set to 2.5 V
        //  set_ref_voltage(0);
    }

    uint8_t data[3];
    data[0] = 0x40;                  // Command byte for MCP4725 (write to DAC register)
    data[1] = (dac_val >> 4) & 0xFF; // High byte
    data[2] = (dac_val & 0x0F) << 4; // Low byte (shifted to the upper nibble) (12 bit data)

    I2C_sendBytes(0x61, &data, 3);
    I2C_sendBytes(0x60, &data, 3);
}
void main(void)
{
    // Initialize the load switch
    load_switch_PIC_init();
    
    // Initialize the I2C
    //   I2C_initPins();
    //   I2C_initHost();

    // Initialize the ADC and DMA channels to automatically fill register
    // contents when the CPU is not accessing memory.
    // adc_init();

    // Initialize the boost converter.
    boost_init();

    // Initialize the motor tachometer counter.
    // motortach_init();

    // Set up the indicator LED as an output.
    // LED_INIT();
    // LED_WRITE(0);

    // Main program loop.
    while (1)
    {

        // Send bytes for I2C test
        //  I2C_sendByte(0x20,0b11000111);
        //  __delay_ms(1);
        // tacho_check();

        // Limit the duty cycle to (100 / 2^7) = 69%
        // We set duty value to control the Duty cycle
        duty = duty < 707 ? duty + 1 : 707;
        
        // Set the motor boost converter duty cycle.
        ccp1_set_duty(duty);
        
        // TODO: Test if needed, can likely be implemented without the max function. Not incrementing slowly currently
        dac_val = MAX(dac_val, 240); // converting to 23 Volts

        // Set the desired output voltage for the motor boost converter
        dac2_write(dac_val);

        // Wait some time before the next iteration
        __delay_ms(1);
    }
}