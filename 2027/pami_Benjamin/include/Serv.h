/**
 * @file Serv.h
 * @brief Classe servant à controler un servo moteur
 * Pas utilisé pour la coupe 2024
 */

/**
 * Classe servo
 */
#ifndef SERV_H
#define SERV_H
#include <Arduino.h>
#include <ESP32Servo.h>

/*
SERVO
*/
#define SERVPIN 18 // Broche du servo moteur sur D15
#define ANGLE1 0   // Valeur en degrés comprises entre 0° et 180° max
#define ANGLE2 180
#define TEMPS_BLINK 100 // Temps clignotement (ms).

class Serv
{

private:
    Servo servo;
    int etat;
    int pin;
    long temps_servo;

public:
    Serv(int pin);

    /* Fait bouger le servomoteur entre deux angles
      - Temps en ms
      - Angles en degrés
    */
    void blink(long temps_blink, int angle1, int angle2);
    void setup();
    void loop();
    void set_position(float angle);
};

#endif