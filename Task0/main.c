#include <stdint.h>
#include <stdio.h>

// For reading/writing the maxmin variable
#define max_Pos 16
#define max_Mask (0xFFFFU << max_Pos)
#define min_Pos 0
#define min_Mask (0xFFFFU << min_Pos)

// Temperature thresholds
const float LOW_TEMP = 11.0f;
const float HIGH_TEMP = 15.0f;


// Convert raw data into a float temperature
void raw_to_temp(float *temp, uint16_t raw) {
    *temp = raw / 100.0f;
}

// Returns a string depending in how the inputted temperature compares to the thresholds
char *tempStatus(float temp) {
    if (temp >= HIGH_TEMP) {
        return "high";
    }
    else if (temp <= LOW_TEMP) {
        return "low";
    }
    else {
        return "normal";
    }
}


// The sensor struct that holds the sensors data
typedef struct {
    uint16_t raw;
    float temperature;
    uint16_t average;
} SensorData;


int main(void) {
    uint16_t readings[] = {1200, 1215, 1190, 1400, 1600, 1550, 1100, 1050};
    SensorData sensor;

    // For tracking the max, min, and average values
    uint32_t maxmin = 0x0000FFFFU; // Two 16 bit nums squished together (for the bitwise operation requirement)
    uint16_t runningTotal = 0;

    for (uint32_t i = 0; i < (sizeof(readings) / sizeof(readings[0])); i++) {
        // Get the reading and update sensor values
        sensor.raw = readings[i];
        raw_to_temp(&sensor.temperature, sensor.raw);

        runningTotal += sensor.raw;
        sensor.average = runningTotal / (i + 1);

        printf("Temp %u: %f (%s)", (unsigned)i + 1, sensor.temperature, tempStatus(sensor.temperature));

        // Extract the max and min values from maxmin
        uint16_t currMax = (maxmin >> max_Pos) & 0xFFFFU;
        uint16_t currMin = maxmin & 0xFFFFU;
        // Update maxmin if applicable, and print " New x!" on the same line as above
        if (sensor.raw > currMax) {
            maxmin = (maxmin & ~max_Mask) | ((uint32_t)sensor.raw << max_Pos);
            printf(" New max!");
        }
        if (sensor.raw < currMin) {
            maxmin = (maxmin & ~min_Mask) | ((uint32_t)sensor.raw << min_Pos);
            printf(" New min!");
        }

        // Send the log to a new line for the next iteration
        printf("\r\n");
    }

    // Print out the final values
    printf("Final Max: %u, Final Min: %u, Average: %u", (uint16_t)((maxmin >> 16) & 0xFFFFU), (uint16_t)(maxmin & 0xFFFFU), sensor.average);

    return 0;
}