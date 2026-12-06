#include <ESP32Encoder.h>
#include <Arduino.h>
#include "define.h"

#ifndef ENCODEUR_H
#define ENCODEUR_H

/*
ENCODEURS
*/
#define CLK_L 36 // C1 LEFT ENCODER
#define DT_L 39  // C2 LEFT ENCODER

#define CLK_R 34 // C1 RIGHT ENCODER
#define DT_R 35  // C2 RIGHT ENCODER

/*
A tester avec print_vitesse ou print_encodeur pour que les vitesses soient positives et que le robot avance
    Mais modifier le sens moteur change le sens encodeur
    Mais modifier le sens encodeur ne change pas le sens moteur
# Mention abominable
*/
#define INV_ENC_R 1 // Inversion du sens de rotation de l'encodeur gauche
#define INV_MOT_R 0 // Inversion du sens de rotation du moteur gauche

#define INV_ENC_L 0 // Inversion du sens de rotation de l'encodeur droit
#define INV_MOT_L 1 // Inversion du sens de rotation du moteur gauche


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
