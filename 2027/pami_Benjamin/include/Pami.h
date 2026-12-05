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

volatile cmd cmd_asserv; // values to give motors
volatile cs consigne; // desired operation (distance, angle or delay)


void ISR_update();

class Pami
{
private:
    hw_timer_t* timer_asrvsmt;
public:
    Moteur *moteur_r;
    Moteur *moteur_l;
    Encodeur *encodeur_r;
    Encodeur *encodeur_l;
    Serv *servo;
    Irsensor *ir_sensor;

    int tirette = 1; // Etat par défaut de la tirette
    int equipe = 1;  // Equipe par défaut (1 = gauche = jaune)

    float pos_x;
    float pos_y;
    float angle;

    float pos_init_x;
    float pos_init_y;

    int etape_globale;
    cs* consignes;
    Pami::Pami(Moteur *p_moteur_r, Moteur *p_moteur_l, Encodeur *p_encodeur_r, Encodeur *p_encodeur_l, Serv *p_servo, Irsensor *p_ir_sensor, cs* consignes);
    
    void Pami::loop();
    void print_encodeur(unsigned long oldtime);

    void blink_servo(long temps_blink, int angle1, int angle2);
    double get_IR_distance(unsigned long oldtime);
    unsigned long allumer_pompe(int etape_d_appel, unsigned long oldtime);
    unsigned long eteindre_pompe(int etape_d_appel, unsigned long oldtime);
    unsigned long bouger_servo_non_bloquant(int etape_d_appel, float angle, unsigned long oldtime);
};

#endif
