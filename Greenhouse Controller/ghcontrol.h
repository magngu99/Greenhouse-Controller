/**@brief Gh Control Constants, structures, and function prototypes
 * @file ghcontrol.h
 * @version ceng153, Serial: 418a7a2a
 * @author Maggie Nguyen
 * @since 2025-04-10
 * @return void
 */
 
#ifndef GHCONTROL_H
#define GHCONTROL_H
#define GHUPDATE 2000

// Includes
#include <time.h>
#include "led2472g.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hts221.h"
#include "lps25h.h"

//Constants
#define SENSORS 3
#define TEMPERATURE 0
#define HUMIDITY 1
#define PRESSURE 2

#define SIMULATE 0
#define USTEMP 50
#define LSTEMP -10
#define USHUMID 100
#define LSHUMID 0
#define USPRESS 1016
#define LSPRESS 975
#define STEMP 25.0
#define SHUMID 55.0
#define SIMTEMPERATURE 0
#define SIMHUMIDITY 0
#define SIMPRESSURE 0

#define NUMBARS 8
#define NUMPTS 8.0
#define TBAR 7
#define HBAR 5
#define PBAR 3

#define ON 1
#define OFF 0

#define CTIMESTRSZ 25
#define SENSEHAT 1
#define NALARMS 7

//typedef structs

typedef struct readings{
    time_t rtime;
    float temperature;
    float humidity;
    float pressure;
} readings_s;


typedef struct setpoints{
    float temperature;
    float humidity;
    float pressure;
} setpoints_s;


typedef struct controls{
    int heater;
    int humidifier;
} controls_s;

typedef enum { NOALARM, HTEMP, LTEMP, HUMID, LHUMID, HPRESS, LPRESS } alarm_codes;

typedef struct alarmlimits {
    float hight; 
    float lowt;  
    float highh; 
    float lowh;  
    float highp;
    float lowp;  
} alarmlimit_s;

typedef struct alarms {
    alarm_codes code;    // Alarm code (e.g., HTEMP, LTEMP, etc.)
    time_t atime;   // Time the alarm was triggered
    float value;     // Sensor value that triggered the alarm
} alarm_s;

//Structures

struct GhData {
    time_t rtime;        
    float temperature; 
    float humidity;     
    float pressure;    
};

setpoints_s GhSetTargets(void);

readings_s GhGetReadings(void);

controls_s GhSetControls(setpoints_s target, readings_s rdata);

setpoints_s GhRetrieveSetpoints(const char *fname);

///@cond INTERNAL
// Function Prototypes

void GhDisplayHeader(const char * sname);

int GhGetRandom(int range);

void GhDelay(int milliseconds);

void GhControllerInit(void);

void GhDisplayControls(controls_s ctrl);

void GhDisplayReadings(readings_s rdata);

void GhDisplayTargets(setpoints_s spts);

float GhGetHumidity(void);

float GhGetPressure(void);

float GhGetTemperature(void);

int GhLogData(const char *fname, const struct GhData ghdata);

int GhSaveSetpoints(const char *fname, setpoints_s spts);

void GhDisplayAll(readings_s rd,setpoints_s sd, struct fb_t *fb);

void ShCloseFramebuffer(struct fb_t *fb);

int GhSetVerticalBar(int bar, COLOR_SENSEHAT pxc, uint8_t value, struct fb_t *fb);

alarmlimit_s GhSetAlarmLimits(void);

void GhSetAlarms(alarm_s calarm[NALARMS], alarmlimit_s alarmp, struct readings rdata);

void GhDisplayAlarms(alarm_s alarms[NALARMS]);

extern const char *alarmnames[NALARMS];

///@endcond

#endif
