/**@brief Gh Control Functions
 * @file ghcontrol.c
 * @version ceng153, Serial: 418a7a2a
 * @author Maggie Nguyen
 * @since 2025-04-10
 * @return void
 */
 
#include "ghcontrol.h"
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define ALARMNMSZ 18

/**
 * @brief Displays the header for the greenhouse controller.
 * @param sname Pointer to a constant character string representing the name.
 * @return void
 */
void GhDisplayHeader(const char * sname)
{
	fprintf(stdout,"%s's CENG153 Greenhouse Controller\n",sname);
}

/**
 * @brief Generates a random number within a specified range.
 * @param range Integer representing the range for the random number.
 * @return int Random number within the specified range.
 */
int GhGetRandom(int range)
{
	return rand() % range;
}

/**
 * @brief Delays the program execution for a specified number of milliseconds.
 * @param milliseconds Integer representing the delay duration in milliseconds.
 * @return void
 */
void GhDelay(int milliseconds)
{
	long wait;
	clock_t now,start;

	wait = milliseconds*(CLOCKS_PER_SEC/1000);
	start = clock();
	now = start;
	while( (now-start) < wait )
	{
	now = clock();
	}
}

/**
 * @brief Initializes the greenhouse controller.
 * @return void
 */
void GhControllerInit(void){
	
	srand((unsigned) time(NULL));
	GhDisplayHeader("Maggie Nguyen");
}

/**
 * @brief Sets and manages the greenhouse target values.
 * @return struct setpoints Returns the updated setpoints structure
 *  containing the new target values.
 */
setpoints_s GhSetTargets(void) {
    setpoints_s cpoints = GhRetrieveSetpoints("setpoints.dat");
    
    if (cpoints.temperature == 0) {
    cpoints.temperature = STEMP;
    cpoints.humidity = SHUMID;
    GhSaveSetpoints("setpoints.dat", cpoints);
    }

    return cpoints;
}

/**
 * @brief Displays the target values for the sensors.
 * @return void
 */
void GhDisplayTargets(setpoints_s spts) {
    
    fprintf(stdout, "Setpoints\tT: %5.1fC\tH: %5.1f%%\t\n", spts.temperature, spts.humidity);
    //printf("Pressure Target: %.0lfmb\n", spts.pressure);
}

/**
 * @brief Displays the control values.
 * @param heater Pointer to the heater control value.
 * @param humidifier Pointer to the humidifier control value.
 * @param readings Array of sensor readings.
 * @return void
 */
void GhDisplayControls(controls_s ctrl) {
    
    fprintf(stdout, "Controls\tHeater: %d, Humidifier: %d\n", ctrl.heater, ctrl.humidifier);
}

/**
 * @brief Sets control values based on sensor readings.
 * @param heater Pointer to the heater control value.
 * @param humidifier Pointer to the humidifier control value.
 * @param readings Array of sensor readings.
 * @return void
 */
controls_s GhSetControls(setpoints_s target, readings_s rdata){
    
    controls_s cset;
    cset.heater = (rdata.temperature < target.temperature) ? ON : OFF;
    cset.humidifier = (rdata.humidity < target.humidity) ? ON : OFF;
    
    return cset;
}

/**
 * @brief Displays the sensor readings.
 * @param time Time of the readings.
 * @param readings Array of sensor readings.
 * @return void
 */
void GhDisplayReadings(readings_s rdata) {
		
    fprintf(stdout, "Unit: %LX %sReadings\tT: %5.1fC\tH: %5.1f%%\tP: %6.1fmb\n", ShGetSerial(),
    ctime(&rdata.rtime), rdata.temperature, rdata.humidity, rdata.pressure);
}


/**
 * @brief Retrieves the humidity reading.
 * @return float Humidity value.
 */
float GhGetHumidity(void)
{
    #if SIMHUMIDITY
        return GhGetRandom(USHUMID-LSHUMID) + LSHUMID;
    #else
        return ShGetHumidity();
    #endif
}

/**
 * @brief Retrieves the pressure reading.
 * @return float Pressure value.
 */
float GhGetPressure(void)
{
    #if SIMPRESSURE
        return GhGetRandom(USPRESS-LSPRESS) + LSPRESS;
    #else
        return ShGetPressure();
    #endif
}

/**
 * @brief Retrieves the temperature reading.
 * @return float Temperature value.
 */
float GhGetTemperature(void)
{
    #if SIMTEMPERATURE
        return GhGetRandom(USTEMP-LSTEMP) + LSTEMP;
    #else
        return ShGetTemperature();
    #endif
}


/**
 * @brief Retrieves the sensor readings.
 * @param readings Array to store the sensor readings.
 * @return void
 */
readings_s GhGetReadings(void){
	
	readings_s now = {0};
	now.rtime = time(NULL);
	now.temperature = GhGetTemperature();
	now.humidity = GhGetHumidity();
	now.pressure = GhGetPressure();
	
	return now;	
}

/**
 * @brief Logs greenhouse data into a file in a structured format.
 * @param fname The name of the file to log the data into.
 * @param ghdata The greenhouse data structure containing the
 *               timestamp, temperature, humidity, and pressure
 *               values to be logged.
 * @return Returns 1 on successful logging, or 0 if file could not be opened.
 */
int GhLogData(const char *fname, const struct GhData ghdata) {
    FILE *fp;
    char ltime[CTIMESTRSZ];
    
    fp = fopen(fname, "a");
    if (!fp) {
        return 0;
    }

    strcpy(ltime, ctime(&ghdata.rtime));
    ltime[3] = ',';
    ltime[7] = ',';
    ltime[10] = ',';
    ltime[19] = ',';

    fprintf(fp, "\n%24s,%5.1lf,%5.1lf,%6.1lf",
            ltime, ghdata.temperature, ghdata.humidity,
            ghdata.pressure);

    fclose(fp);
    return 1;
}

/**
 * @brief Saves setpoints to file.
 * @param *fname File name where setpoints will be saved.
 * @param spts Setpoints data that needs to be saved to file.
 * @return 0 If file cannot be opened
 * @return 1 If file was successfully written and closed.
 */
int GhSaveSetpoints(const char *fname, setpoints_s spts) {
    FILE *fp = fopen(fname, "w"); 
    if (!fp) {
        return 0; 
    }
    fwrite(&spts, sizeof(setpoints_s), 1, fp); 
    fclose(fp); 
    return 1; 
}

/**
 * @brief Retrieves setpoint data from file.
 * @param *fname File name to read setpoint data from
 * @return setpoints
 */
setpoints_s GhRetrieveSetpoints(const char *fname) {
    setpoints_s spts = {0.0, 0.0}; 
    FILE *fp = fopen(fname, "r"); 
    if (!fp) {
        return spts; 
    }
    fread(&spts, sizeof(setpoints_s), 1, fp); 
    fclose(fp); 
    return spts; 
}

/**
 * @brief Lights up a vertical bar on the Sense HAT LED matrix.
 * @param bar Index of the vertical bar (0-7).
 * @param pxc Color to display on the LED bar.
 * @param value Height of the bar (0-7).
 * @param fb Pointer to the framebuffer structure.
 * @return int Returns EXIT_SUCCESS on success or EXIT_FAILURE if the parameters are out of range.
 */
int GhSetVerticalBar(int bar, COLOR_SENSEHAT pxc, uint8_t value, struct fb_t *fb) {
    int i;

    if (value > 7) {
        value = 7;
    }

    if (bar < 0 || bar >= 8 || value < 0) {
        return EXIT_FAILURE;
    }

    for (i = 0; i <= value; i++) {
        ShLightPixel(i, bar, pxc, fb);
    }

    for (i = value + 1; i < 8; i++) {
        ShLightPixel(i, bar, BLACK, fb); 
    }

    return EXIT_SUCCESS;
}

/**
 * @brief Displays environmental data on the Sense HAT LED matrix.
 * @param rd Struct containing environmental readings (temperature, humidity, pressure).
 * @param sd Struct containing setpoints for temperature and humidity.
 * @param fb Pointer to the framebuffer structure.
 */
void GhDisplayAll(readings_s rd, setpoints_s sd, struct fb_t *fb) {
    int rv, sv, hv, pv;  
    COLOR_SENSEHAT pxc;

    ShWipeScreen(BLACK, fb);

    rv = (int)(8.0 * ((rd.temperature - LSTEMP) / (USTEMP - LSTEMP) + 0.05)) - 1;
    pxc = GREEN; 
    GhSetVerticalBar(TBAR, pxc, rv, fb);

    sv = (int)(8.0 * ((sd.temperature - LSTEMP) / (USTEMP - LSTEMP) + 0.05)) - 1;
    ShLightPixel(sv, TBAR, MAGENTA, fb);

    hv = (int)(8.0 * ((rd.humidity - LSHUMID) / (USHUMID - LSHUMID) + 0.05)) - 1;
    pxc = BLUE;
    GhSetVerticalBar(HBAR, pxc, hv, fb);

    int sv_humidity = (int)(8.0 * ((sd.humidity - LSHUMID) / (USHUMID - LSHUMID) + 0.05)) - 1;
    ShLightPixel(sv_humidity, HBAR, MAGENTA, fb);

    pv = (int)(8.0 * ((rd.pressure - LSPRESS) / (USPRESS - LSPRESS) + 0.05)) - 1;
    pxc = RED; 
    GhSetVerticalBar(PBAR, pxc, pv, fb);

}

/**
 * @brief Creates and returns a structure with alarm limits.
 * @return alarmlimit_s Struct containing predefined alarm limits for temperature, humidity, and pressure.
 */
alarmlimit_s GhSetAlarmLimits(void) {
    alarmlimit_s calarm;

    // Alarm limits
    calarm.hight = 30.0; 
    calarm.lowt = 10.0;   
    calarm.highh = 70.0; 
    calarm.lowh = 25.0;  
    calarm.highp = 1016.0; 
    calarm.lowp = 985.0;  

    return calarm;
}

/**
 * @brief Sets alarms based on environmental readings and alarm limits.
 * @param calarm Array of alarm_s structures to store triggered alarms.
 * @param alarmp Structure containing alarm limit values.
 * @param rdata Structure containing current environmental readings.
 */
void GhSetAlarms(alarm_s calarm[NALARMS], alarmlimit_s alarmp, struct readings rdata) {
    int i;

    // Initialize all alarms to NOALARM
    for (i = 0; i < NALARMS; i++) {
        calarm[i].code = NOALARM;
        calarm[i].atime = 0;
        calarm[i].value = 0.0;
    }

    // Check conditions and set alarms
    if (rdata.temperature >= alarmp.hight) {
        calarm[HTEMP].code = HTEMP;
        calarm[HTEMP].atime = rdata.rtime;
        calarm[HTEMP].value = rdata.temperature;
    }

    if (rdata.temperature <= alarmp.lowt) {
        calarm[LTEMP].code = LTEMP;
        calarm[LTEMP].atime = rdata.rtime;
        calarm[LTEMP].value = rdata.temperature;
    }

    if (rdata.humidity >= alarmp.highh) {
        calarm[HUMID].code = HUMID;
        calarm[HUMID].atime = rdata.rtime;
        calarm[HUMID].value = rdata.humidity;
    }

    if (rdata.humidity <= alarmp.lowh) {
        calarm[LHUMID].code = LHUMID;
        calarm[LHUMID].atime = rdata.rtime;
        calarm[LHUMID].value = rdata.humidity;
    }

    if (rdata.pressure >= alarmp.highp) {
        calarm[HPRESS].code = HPRESS;
        calarm[HPRESS].atime = rdata.rtime;
        calarm[HPRESS].value = rdata.pressure;
    }

    if (rdata.pressure <= alarmp.lowp) {
        calarm[LPRESS].code = LPRESS;
        calarm[LPRESS].atime = rdata.rtime;
        calarm[LPRESS].value = rdata.pressure;
    }
}

/**
 * @brief Displays the current state of alarms on the console.
 * @param alarms Array of alarm_s structures containing alarm data.
 */
void GhDisplayAlarms(alarm_s alarms[NALARMS]) {
    for (int i = 1; i < NALARMS; i++) { 
        if (alarms[i].code != NOALARM) {
            printf("Alarm: %s %s\n", alarmnames[i], ctime(&(alarms[i].atime))); // Print alarm name
        }
    }
}

/**
 * @brief Array of alarm names corresponding to alarm_s enum values.
 */
const char *alarmnames[NALARMS] = {
    "No Alarms", "High Temperature", "Low Temperature",
    "High Humidity", "Low Humidity", "High Pressure", "Low Pressure"
};

