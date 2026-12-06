#ifndef DOUVE_H
#define DOUVE_H

#include <Arduino.h>
#include <Moteur.h>
#include <Irsensor.h>
#include <Serv.h>
#include <Encodeur.h>
#include <define.h>

struct command {
    bool update;
    float ticks_l;
    float ticks_r;
    int l;
    int r;
} typedef cmd;

struct consigne {
    float consigne;
    int type;
} typedef cs;

struct pami {
    int tirette = 1; // Etat par défaut de la tirette
    int equipe = 1;  // Equipe par défaut (1 = gauche = jaune)
    float pos_x;
    float pos_y;
    float angle;
    float pos_init_x;
    float pos_init_y;
} typedef pami;


volatile cmd cmd_asserv; // values to give motors
volatile cs consigne; // desired operation (distance, angle or delay)
hw_timer_t* timer_asrvsmt;

void ISR_update();

void asserv_setup();

void commande_asservie(cs consigne, Moteur* moteur_l, Moteur* moteur_r, pami* pami);

#endif
