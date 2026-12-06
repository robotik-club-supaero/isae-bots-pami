#include <Wire.h>
#include <Arduino.h>
#include <VL53L0X.h>
#ifndef IRSENSOR_H
#define IRSENSOR_H

/*
SENSORS (IR, Ultrason, ect...)
L'IR Sensor demande :
    - PIN I2C SCL & SDA définits dessous
    - Pin AVDD & IOVDD à 3.3V (pas de 5V)
    - Pin LPn à 3.3V
*/
#define IR_SCL_PIN 22 // Ligne SCL de l'I2C du capteur ToF
#define IR_SDA_PIN 21 // Ligne SDA de l'I2C du capteur ToF
#define IR_LPN_PIN 0  // Ligne LPn du capteur ToF (pour le réveiller) - Branché au 3.3V direct c'est plus simple
#define IR_INT_PIN 1 // TODO : to define
#define IR_OFFSET_MES 100   // initial theoretical measurment distance, use for offset calculation 
//ranging modes 
#define PREC_RANGING 0
#define FAST_RANGING 1
#define FAR_RANGING 2


int ir_range_offset = 0;
VL53L0X ir_sensor;
volatile bool ir_data_ready = false;      // Goes true when interrupt fires
extern float ir_measurment;

/**
 * @brief Fonction d'interruption
 * Raise le flag dataReady
 */
void ir_ISR();

/**
 * @brief Initialisation du capteur IR
 * Si ne marche pas, affiche une erreur et s'arrête
 */
void ir_sensor_setup();

/**
 * @brief Boucle de lecture du capteur IR, met à jour la distance
 */
float ir_data_poll();

/**
 * @brief Met à jour le type de ranging fait : FAST_RANGING, PREC_RANGING, FAR_RANGING
 */
void ir_set_ranging_mode(int ranging_mode);

#endif