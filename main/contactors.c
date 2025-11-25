/*Function to operate contactors and check contactor states*/
#include <stdio.h>
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_err.h"
#include "sfrtypes.h"


#define CONTACTOR_ON_VOLTAGE_THRESHOLD 5.0  // Voltage threshold to consider contactor as ON
#define DUTYCYCLE_CONTACOTR_ON 100  // Duty cycle to turn on contactor

void turn_on_contactor(byte byNContactorID, byte byNContactorGPIOPin) {
    //write to GPIO
    gpio_set_level(byNContactorGPIOPin, TRUE);

    ESP_LOGI("Contactor", "Contactor %d turned ON\n", byNContactorID);
}


void turn_off_contactor(byte byNContactorID, byte byNContactorGPIOPin) {
    //write to GPIO
    gpio_set_level(byNContactorGPIOPin, FALSE);

   ESP_LOGI("Contactor", "Contactor %d turned OFF\n", byNContactorID);
}

// Function to check contactor state based on output voltage from relay closed terminal
int check_contactor_state(byte byNContactorID, float fVContactorOut) {
    // Code to check the state of the contactor based on voltage
    if (fVContactorOut > CONTACTOR_ON_VOLTAGE_THRESHOLD) {  // Assuming 5.0V as threshold for ON state
        ESP_LOGI("Contactor", "Contactor %d is closed(Voltage: %.2fV)\n", byNContactorID, fVContactorOut);
        return TRUE;  // ON
    } else {
        ESP_LOGI("Contactor", "Contactor %d is open (Voltage: %.2fV)\n", byNContactorID, fVContactorOut);
        return FALSE;  // OFF
    }
}




