/** @brief Constants, structures, function prototypes for lsm9ds1
 *  @file lsm9ds1.h
 *  @since 2024-03-12
 */
#ifndef LSM9DS1_H
#define LSM9DS1_H

// Includes
#include <fcntl.h>
#include <i2c/smbus.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

// Constants
#ifndef DEV_PATH
#define DEV_PATH "/dev/i2c-1"
#endif // DEV_PATH
//magnetometer 0x1c(0x1e) and accelerometer/gyroscope 0x6a(0x6b)
#define LSM9DS1_I2C_ADDR_MG 0x1C
#define LSM9DS1_I2C_ADDR_AG 0x6A
#define LSM9DS1_WHO_AM_I 0x0F
#define LSM9DS1_DEV_ID_MG 0x3D
#define LSM9DS1_DEV_ID_AG 0x68

#ifndef CTRL_REG1
#define CTRL_REG1 0x20
#endif // CTRL_REG1

// Enumerated Types

// Structures

// Function Prototypes
/// @cond INTERNAL
double ShGetMG();
double ShGetAG();
/// @endcond

#endif // LSM9DS1_H