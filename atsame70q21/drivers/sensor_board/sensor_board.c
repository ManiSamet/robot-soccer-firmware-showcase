/**
 * @file            sensor_board.c
 * @brief           Source code for all sensor_board related functions
 */

/************************************************************************
 * Copyright (c) 2023 Bandits-FC SFURS                                  *
 *                                                                      *
 * Permission is hereby granted, free of charge, to any person          *
 * obtaining a copy of this software and associated documentation       *
 * files (the "Software"), to deal in the Software without restriction, *
 * including without limitation the rights to use, copy, modify, merge, *
 * publish, distribute, sublicense, and/or sell copies of the Software, *
 * and to permit persons to whom the Software is furnished to do so,    *
 * subject to the following conditions:                                 *
 *                                                                      *
 * The above copyright notice and this permission notice shall be       *
 * included in all copies or substantial portions of the Software.      *
 *                                                                      *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,      *
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES      *
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE                 *
 * AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT      *
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,         *
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING         *
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR        *
 * OTHER DEALINGS IN THE SOFTWARE.                                      *
 *                                                                      *
 * This file is part of sensor_board.                                   *
 *                                                                      *
 * Author:        Bandits-FC SFURS <sfurs@sfu.ca>                     *
 ************************************************************************/

#include "sensor_board.h"

// Initialize to null pointer.
sensor_board_t *sb = NULL;

int8_t sensor_board_rev = 0;
int8_t sensor_board_imu = IMU_UNSUPPORTED;
/*
* Initialized the sensor board and its connected IMU
* Pointer s to the the sensor_board_t structure representing the sensor board
* Can be NULL if not available  */
void sensor_board_init(sensor_board_t *s)
{
    // Point the global sensor_board_t *sb to where *s is pointing
    // (required for writing / reading functions to work).
    if (s != NULL) sb = s;

    // Initialize auxiliary output pins as inputs to determine the rev.
    pio_init(sb->aux1, PIO_INPUT | PIO_INPUT_PULLX_DISABLE);
    pio_init(sb->aux2, PIO_INPUT | PIO_INPUT_PULLX_DISABLE);
    pio_init(sb->aux3, PIO_INPUT | PIO_INPUT_PULLX_DISABLE);
    pio_init(sb->aux4, PIO_INPUT | PIO_INPUT_PULLX_DISABLE);

    // Determine the sensor board revision using the AUX pins.
    sensor_board_rev |= (pio_read(sb->aux1) << 0);
    sensor_board_rev |= (pio_read(sb->aux2) << 1);
    sensor_board_rev |= (pio_read(sb->aux3) << 2);
    sensor_board_rev |= (pio_read(sb->aux4) << 3);

    // If rev == 0 (rev A) then all pins are available as outputs and 
    // are connected to LEDs.
    pio_init(sb->aux1, PIO_OUTPUT);
    pio_init(sb->aux2, PIO_OUTPUT);
    pio_init(sb->aux3, PIO_OUTPUT);
    pio_init(sb->aux4, PIO_OUTPUT);

    // Initialize bit bang SPI bus.
    spi_bb_init(sb->sensor_spi_bb);

    // Determine which IMU is mounted to the sensor board.
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, 0b10001111);
    uint8_t recv_byte = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);

    // If LSM6, then register 0x0F = 0b01101100.
    if (recv_byte == 0b01101100)
    {
        sensor_board_imu = IMU_LSM6;
    }
    
    // TODO: Implement checks for other IMU types here.

    // Initialize the LSM6 IMU
    if (sensor_board_imu == IMU_LSM6)
    {
        xl_set_fs(LSM6_XL_FS_2G);
        xl_set_odr(LSM6_XL_ODR_208HZ);
        gyr_set_fs(LSM6_GYR_FS_250DPS);
        gyr_set_odr(LSM6_GYR_ODR_208HZ);
    }
}
/* 
* Sets full-scale range for the accelerometer
* @param fs the full-scale range value
*/
void xl_set_fs(uint8_t fs)
{
    if (sb == NULL) return;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_CTRL1_XL);
    uint8_t d = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    d &= 0b11110011;
    d |= (fs & 0b11) << 2;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (0 << 7) | LSM6_REG_CTRL1_XL);
    spi_bb_transfer_byte(sb->sensor_spi_bb, d);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
}
/*
* @brief Set the output data rate for the accelerometer
* 
* @param odr The output data rate value*/
void xl_set_odr(uint8_t odr)
{
    if (sb == NULL) return;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_CTRL1_XL);
    uint8_t d = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    d &= 0b00001111;
    d |= (odr & 0b1111) << 4;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (0 << 7) | LSM6_REG_CTRL1_XL);
    spi_bb_transfer_byte(sb->sensor_spi_bb, d);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
}
/*
* @brief Sets the full-scale range for the gyroscope
*
* @param fs the full-scale range value
*/
void gyr_set_fs(uint8_t fs)
{
    if (sb == NULL) return;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_CTRL2_G);
    uint8_t d = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    d &= 0b11110011;
    d |= (fs & 0b11) << 2;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (0 << 7) | LSM6_REG_CTRL2_G);
    spi_bb_transfer_byte(sb->sensor_spi_bb, d);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
}
/*
* @brief Sets the output data rate for the gyroscope
*
* @param odr The output data rate value
*/
void gyr_set_odr(uint8_t odr)
{
    if (sb == NULL) return;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_CTRL2_G);
    uint8_t d = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    d &= 0b00001111;
    d |= (odr & 0b1111) << 4;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (0 << 7) | LSM6_REG_CTRL2_G);
    spi_bb_transfer_byte(sb->sensor_spi_bb, d);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
}
/*
* This function reads the accelaration data from a sensor's X-axis
* It returns ) to indicate an error or that the sensor is not available
*/
int16_t xl_get_x(void)
{
    if (sb == NULL) return 0;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_OUTX_L_A);
    uint8_t l = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    uint8_t h = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    return (h << 8) | l;
}
/*
* This function reads the accelaration data from a sensor's Y-axis
* It returns ) to indicate an error or that the sensor is not available
*/
int16_t xl_get_y(void)
{
    if (sb == NULL) return 0;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_OUTY_L_A);
    uint8_t l = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    uint8_t h = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    return (h << 8) | l;
}
/*
* This function reads the accelaration data from a sensor's Z-axis
* It returns 0 to indicate an error or that the sensor is not available
*/
int16_t xl_get_z(void)
{
    if (sb == NULL) return 0;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_OUTZ_L_A);
    uint8_t l = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    uint8_t h = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    return (h << 8) | l;
}
/*
* This function reads the angular velocity date from a gyroscope sensor's X-axis
* This function returs 0 to indicate where there is an error or the sensor is unavailable 
*/
int16_t gyr_get_x(void)
{
    if (sb == NULL) return 0;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_OUTX_L_G);
    uint8_t l = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    uint8_t h = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    return (h << 8) | l;
}
/*
* This function reads the angular velocity date from a gyroscope sensor's Y-axis
* This function returs 0 to indicate where there is an error or the sensor is unavailable 
*/
int16_t gyr_get_y(void)
{
    if (sb == NULL) return 0;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_OUTY_L_G);
    uint8_t l = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    uint8_t h = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    return (h << 8) | l;
}
/*
* This function reads the angular velocity date from a gyrospcope sensor's Z-axis
* This function returs 0 to indicate where there is an error or the sensor is unavailable 
*/
int16_t gyr_get_z(void)
{
    if (sb == NULL) return 0;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_OUTZ_L_G);
    uint8_t l = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    uint8_t h = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    return (h << 8) | l;
}
/*
* This function reads the temperature from a sensor connected via SPI communication
* and retruns it as a 16-bit integer
* This function also returns 0 to indicated if there is an error or simply that the sensor is 
* unavailable*/
int16_t get_temp(void)
{
    if (sb == NULL) return 0;
    spi_bb_write_ncs(sb->sensor_spi_bb, 0);
    spi_bb_transfer_byte(sb->sensor_spi_bb, (1 << 7) | LSM6_REG_OUT_TEMP_L);
    uint8_t l = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    uint8_t h = spi_bb_transfer_byte(sb->sensor_spi_bb, 0);
    spi_bb_write_ncs(sb->sensor_spi_bb, 1);
    return (h << 8) | l;
}