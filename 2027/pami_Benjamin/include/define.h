/**
 * @file define.h
 * @brief fichier de configuration des pins pour le ninja )
 */

// TODO REGLER LES PINS AVANT LA COUPE AVEC L'ELEC
#ifndef DEFINE_H
#define DEFINE_H


/*POMPE*/
#define PIN_POMPE 17


// Le coté est défini quand on est face à la scène.
//  equipe = 1 : on est du coté gauche (jaune).
//  equipe = 0 : on est du coté droit (bleue).

#define PIN_LED 2         // PIN PIN_LED pour le setup
#define PIN_READEQUIPE 19 // PIN pour lire l'interrupteur qui defini l'équipe
#define PIN_TIRETTE 23    // PIN de la tirette pour lancer le match

/*
Paramètres globaux
*/

#define SPEED 200       // Vitesse (en cm/s ?) (255 est la vitesse max des moteurs)
#define DISTANCE_MIN 50 // Distance minimale pour éviter un obstacle en mm
// #define EPSP 100         // Incertitude position, cm
// #define EPSA 0.1         // Incertitude position, radian

/*
Gains naifs pour réellement avancer de 10cm avec un delay
*/
#define K_NAIF 1.402
#define K_ANGLE_NAIF 2.753

/*
Paramètres de l'asservissement
    A régler pour que le robot suive bien sa trajectoire
    Kp : gain proportionnel, plus il est grand plus le robot réagit vite à une erreur de position, mais peut causer des oscillations si trop élevé.
*/
#define KP 1
#define INTERVAL_ASSERV 50 // en ms
#define MARGE_ERREUR_TICKS 50
#define GAIN_CM_TO_TICKS 100.04326 // c'est 20809/208
#define GAIN_ANGLE_TO_TICKS 13.1   // à régler à la main avec un 3-6 no scope.
#define DELAY_TIME 500             // pour le delay entre 2 actions de déplacement
#define ASSERV_ADVANCE 0
#define ASSERV_ROTATE 1
#define ASSERV_WAIT 2

#define ENDTIME 99000
#define DELAY_POMPE 2000
#define DELAY_TIME_SERVO 1000

// Permet de numéroter les fonctions non-bloquantes pour les appeler dans l'ordre
// C'est un extern pour pouvoir le partager à la classe ninja et au main.cpp
// Il est remis à 0 dans le setup du main.

#endif