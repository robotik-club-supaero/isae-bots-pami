#include <Wire.h>
#include <Arduino.h>
#include <Irsensor.h>
#include <define.h>

float ir_measurment = 0;

float ir_get_dist(float mes) {
    // Returns calibrated distance in cm
    return (mes-(ir_range_offset-IR_OFFSET_MES))/10.f;
}

void ir_ISR() {
    ir_data_ready = true;
}

void ir_sensor_setup()
{
    pinMode(IR_LPN_PIN, OUTPUT);
    digitalWrite(IR_LPN_PIN, HIGH);

    Wire.begin(IR_SDA_PIN, IR_SCL_PIN); // This resets I2C bus to 100kHz
    Wire.setClock(500000);            // Sensor has max I2C freq of 1MHz

    ir_sensor.setTimeout(500);
    if (!ir_sensor.init())
    {
        Serial.println(F("## FAILED : Sensor not found - check your wiring. Freezing ##"));
        while (1) {}
    }

    // Serial.println("ToF initialized!");
    attachInterrupt(digitalPinToInterrupt(IR_INT_PIN), ir_ISR, RISING);
    ir_sensor.setMeasurementTimingBudget(200000);


    // ir_sensor.setResolution(8 * 8); // Enable all 64 pads

    // imageResolution = ir_sensor.getResolution(); // Query sensor for current resolution - either 4x4 or 8x8
    // imageWidth = sqrt(imageResolution);         // Calculate printing width

    ir_range_offset = (float)(ir_sensor.readRangeSingleMillimeters());
    ir_set_ranging_mode(PREC_RANGING);
}

void ir_set_ranging_mode(int ranging_mode) {
    ir_data_ready = false;  //prevents the ir_data_poll from trying to read while ranging has stopped
    ir_sensor.stopContinuous();
    if (ranging_mode==PREC_RANGING) {
        ir_sensor.setMeasurementTimingBudget(200000);
        // lower the return signal rate limit (default is 0.25 MCPS)
        ir_sensor.setSignalRateLimit(0.1);
        // increase laser pulse periods (defaults are 14 and 10 PCLKs)
        ir_sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodPreRange, 18);
        ir_sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodFinalRange, 14);
    } else if (ranging_mode==FAST_RANGING) {
        ir_sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodPreRange, 14);
        ir_sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodFinalRange, 10);
        ir_sensor.setSignalRateLimit(0.25);
        ir_sensor.setMeasurementTimingBudget(20000);
    }
    else {
        ir_sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodPreRange, 14);
        ir_sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodFinalRange, 10);
        ir_sensor.setSignalRateLimit(0.25);
        ir_sensor.setMeasurementTimingBudget(200000);
    }
    ir_sensor.startContinuous();
}


float ir_data_poll()
{
    // Poll sensor for new data
    if (ir_data_ready) {ir_measurment = ir_sensor.readRangeContinuousMillimeters();}
    return ir_measurment;
}
