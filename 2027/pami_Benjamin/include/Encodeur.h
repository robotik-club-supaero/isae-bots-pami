#include <ESP32Encoder.h>
#include <Arduino.h>
#include "define.h"

#ifndef ENCODEUR_H
#define ENCODEUR_H

ESP32Encoder encoder_l;
ESP32Encoder encoder_r;

long print_time;

/**
 * @brief Initialisation de l'encodeur
 */
void encodeur_setup();

/**
 * @brief Remet le compteur de l'encodeur à zéro
 */
void encodeur_l_clear_count();

/**
 * @brief Remet le compteur de l'encodeur à zéro
 */
void encodeur_r_clear_count();

/**
 * @brief Boucle de l'encodeur, ne sert que pour tester l'encodeur
 */
void encodeur_loop();

/**
 * @brief Mesure vitesse roue gauche
 * @return le nombre de tics de roue de l'encodeur
 */
long encodeur_l_mesure();

/**
 * @brief Mesure vitesse roue droite
 * @return le nombre de tics de roue de l'encodeur
 */
long encodeur_r_mesure();

#endif
