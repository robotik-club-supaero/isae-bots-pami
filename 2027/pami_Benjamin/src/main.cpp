/**
 * @file main.cpp
 * @brief Programme principal , a implementer dans la pami
 */

#include <Asserv.h>
#include <Arduino.h>
#include <ESP32Encoder.h>

// Initialise les différents objets
Serv servo = Serv(SERVPIN);
Moteur moteur_r = Moteur(EN_R, IN1_R, IN2_R, INV_MOT_R);
Moteur moteur_l = Moteur(EN_L, IN1_L, IN2_L, INV_MOT_L);

// parametres de départ pr le pami à mettre ici
pami Pami = {
    .tirette = 1, // Etat par défaut de la tirette
    .equipe = 1,  // Equipe par défaut (1 = gauche = jaune)
    .pos_x = 0,
    .pos_y = 0,
    .angle = 0,
    .pos_init_x = 0,
    .pos_init_y = 0
};
int equipe;
float start_time;

void setup()
{
    Serial.begin(115200); // Initialisation de la communication série
    delay(6000);
    Serial.println("---------- Setup starting ----------");

    // Setup capteur IR
    ir_sensor_setup();
    Serial.println("Setup Done : IR Sensor");

    // Setup servo
    servo.setup();
    Serial.println("Setup Done : Servo");

    // Setup moteur droit & gauche
    moteur_l.setup();
    moteur_r.setup();
    Serial.println("Setup Done : Moteurs");

    // Setup encodeur droit & gauche
    encodeur_setup();
    Serial.println("Setup Done : Encodeurs");

    // LED intégrée à l'ESP32 pour blink quand la pompe est activée
    pinMode(PIN_LED, OUTPUT);

    // Pompe
    pinMode(PIN_POMPE, OUTPUT);

    // TIRETTE :
    pinMode(PIN_TIRETTE, INPUT);
    bool etat_tirette = digitalRead(PIN_TIRETTE);
    Serial.print(etat_tirette == 1 ? "Tirette en place \t" : "Tirette enlevée \t");

    // Interrupteur choix équipe
    pinMode(PIN_READEQUIPE, INPUT);
    equipe = digitalRead(PIN_READEQUIPE);
    String color_equipe = (equipe == 1) ? "JAUNE" : "BLEUE";
    Serial.print("Equipe : ");
    Serial.println(color_equipe);

    Serial.println("---------- Setup over ----------\n\n");

    // On attends le début du match, on mettra ensuite toute la stratégie dans la loop qui tourne en continu
    bool tirette_en_place = digitalRead(PIN_TIRETTE);
    while (tirette_en_place)
    {
        delay(10);
        tirette_en_place = digitalRead(PIN_TIRETTE);
    }
    Serial.println("Tirette enlevée, début du match");

    // On remet a 0 les positions car la roue tourne pendant l'upload
    // (car l'esp32 utilise le pin du moteur pendant l'upload)
    encodeur_l_clear_count();
    encodeur_r_clear_count();

    
}

void loop()
{
    // Si on veut de l'IR :
    // oldtime_ir = newtime_ir;
    // newtime_ir = ir_sensor.loop(oldtime_ir);
    // if (ir_sensor.ir_minimum_distance<DISTANCE_MIN && ir_sensor.ir_minimum_distance>5){
    //     moteur_l.set_speed(0);
    //     moteur_r.set_speed(0);
    // }
    // else { // mettre ici la strat }

    float angle = (equipe == 1) ? 90 : -90;
    float angleFinal = 25;
    float angleLourd = (equipe == 1) ? 100 : -100;

    if (equipe == 0)
    {
        // commandes à mettre pr l'équipe 0 ici
    }
    else
    {
        // commandes à mettre pr l'équipe 1 ici
    }
}