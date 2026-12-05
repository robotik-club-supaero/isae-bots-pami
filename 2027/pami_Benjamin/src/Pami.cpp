#include "esp32-hal-gpio.h"
#include <Pami.h>
#include <define.h>

void ISR_update() {
    /* But du gain proportionnel : faire une correction proportionnelle à l'erreur.
    En gros :s
    erreur = ticksG - ticksD
    correction = Kp * erreur

    Puis on ajuste le pwm :
    pwmG = pwmBase - correction
    pwmD = pwmBase + correction
    */
    // Sinon, c'est qu'on vient de dépasser l'invervalle d'asservissement.
    // il faut donc asservir de nouveau
    int pwmR;
    int pwmL;
    if (consigne.type == ASSERV_ADVANCE) {
        // --- Erreurs ---
        float erreur = cmd_asserv.ticks_l - cmd_asserv.ticks_r;
        // l'erreur peut-être négative

        // --- Correction --
        // si on avance
        pwmR = SPEED + KP * erreur;
        pwmL = SPEED - KP * erreur;
        // si on recule, on remplace les valeurs
        if (consigne.consigne < 0)
        {
            pwmR = -SPEED + KP * erreur;
            pwmL = -SPEED - KP * erreur;
        }
    }
    else if (consigne.type==ASSERV_ROTATE) {
        float erreur = cmd_asserv.ticks_l + cmd_asserv.ticks_r;
        // l'erreur peut-être négative,
        // --- Correction --
        // les signes ont étés vérifiés par Florian et Jules à minuit 09 mais soyez confiant, ils sont correctes !
        // Faites un schéma !
        // sens trigo
        pwmR = SPEED - KP * erreur;
        pwmL = -SPEED - KP * erreur;
        // sens horaire
        if (consigne.consigne < 0)
        {
            pwmR = -SPEED - KP * erreur;
            pwmL = SPEED - KP * erreur;
        }
    }
    else {
        consigne.consigne--;
        pwmL = pwmR = 0;
    }
    pwmL = constrain(pwmL, -255, 255);
    pwmR = constrain(pwmR, -255, 255);
    cmd_asserv.l = pwmL;
    cmd_asserv.r = pwmR;
    cmd_asserv.update = true;
}



Pami::Pami(Moteur *p_moteur_r, Moteur *p_moteur_l, Encodeur *p_encodeur_r, Encodeur *p_encodeur_l, Serv *p_servo, Irsensor *p_ir_sensor, cs* consignes)
{
    moteur_r = p_moteur_r;
    moteur_l = p_moteur_l;
    encodeur_r = p_encodeur_r;
    encodeur_l = p_encodeur_l;
    servo = p_servo;
    ir_sensor = p_ir_sensor;
    cmd_asserv.update = false;
    consignes = consignes;
    timer_asrvsmt = timerBegin(0, 80, true);
    timerAttachInterrupt(timer_asrvsmt, &ISR_update, RISING);
    timerAlarmWrite(timer_asrvsmt, 1000*INTERVAL_ASSERV, true); // every t = INTERVAL_ASSERV ms : clock is 80MHz and scaler is 80 so t = INTERVAL_ASSERV * 1000 * 80 / 80_000_000
    timerAlarmEnable(timer_asrvsmt);
}

void Pami::loop() {
    if (cmd_asserv.update) {
        // --- Commande moteurs ---    
        cmd_asserv.update = false;
        moteur_l->set_speed(cmd_asserv.l);
        moteur_r->set_speed(cmd_asserv.r);
        // --- Mesures actuelles ---
        cmd_asserv.ticks_l = encodeur_l->mesure();
        cmd_asserv.ticks_r = encodeur_r->mesure();
        Serial.print("ticks_l : ");
        Serial.print(cmd_asserv.ticks_l);
        Serial.print("\t ticks_r : ");
        Serial.print(cmd_asserv.ticks_r);
        // Serial.print("\tErreur : ");
        // Serial.print(erreur);
        // Serial.print("\tpwmL : ");
        // Serial.print(pwmL);
        // Serial.print("\tpwmR : ");
        // Serial.println(pwmR);
    }

    // --- Condition d’arrêt en ticks ---   
    if ((consigne.type == ASSERV_ADVANCE && 
        abs(consigne.consigne * GAIN_CM_TO_TICKS - cmd_asserv.ticks_l) < MARGE_ERREUR_TICKS && 
        abs(consigne.consigne * GAIN_CM_TO_TICKS - cmd_asserv.ticks_r) < MARGE_ERREUR_TICKS)
        ||
        (consigne.type == ASSERV_ROTATE && 
        abs(consigne.consigne * GAIN_ANGLE_TO_TICKS + cmd_asserv.ticks_l) < MARGE_ERREUR_TICKS && 
        abs(consigne.consigne * GAIN_ANGLE_TO_TICKS - cmd_asserv.ticks_r) < MARGE_ERREUR_TICKS)
        ||
        (consigne.type==ASSERV_WAIT && consigne.consigne==0)
        )
    {
        // ON RENTRE !!
        moteur_l->set_speed(0);
        moteur_r->set_speed(0);
        encodeur_l->clear_count();
        encodeur_r->clear_count();
        etape_globale++;
        consigne.consigne = consignes[etape_globale].consigne;
        consigne.type = consignes[etape_globale].type;
        cmd_asserv.ticks_l = cmd_asserv.ticks_r = 0;
        ISR_update();
    } 
}



unsigned long Pami::bouger_servo_non_bloquant(int etape_d_appel, float angle, unsigned long oldtime)
{
    if (etape_d_appel != etape_globale)
    {
        return oldtime;
    }

    // Le gardien de temps statique interne
    static unsigned long servo_time = 0;

    // Premier passage dans cette étape : on donne l'ordre mécanique immédiat au servo
    if (servo_time == 0)
    {
        servo->set_position(angle);
        servo_time = millis(); // On arme le chrono à ce moment précis
        Serial.println("Servo cible angle " + String(angle) + " (Etape: " + String(etape_globale) + ")");
    }

    // Tant que le délai requis pour que le servo finisse sa course n'est pas écoulé
    if ((millis() - servo_time) < DELAY_TIME_SERVO)
    {
        return oldtime; // On reste à cette étape et on ne met pas à jour le fil conducteur de temps
    }
    else
    {
        // Le temps est écoulé ! Le mouvement est fini.
        etape_globale++; // On débloque l'étape suivante
        servo_time = 0;  // Crucial : On reset à 0 pour que l'étape suivante puisse réarmer le chrono !

        return millis(); // On renvoie le temps frais pour initialiser le cycle de l'étape d'après
    }
}

unsigned long Pami::allumer_pompe(int etape_d_appel, unsigned long oldtime)
{
    if (etape_d_appel != etape_globale)
    {
        return oldtime;
    }

    static unsigned long pompe_time = 0;

    if (pompe_time == 0)
    {
        pompe_time = millis();
        digitalWrite(PIN_POMPE, HIGH);
    }

    if (millis() - pompe_time < DELAY_POMPE)
    {
        return oldtime;
    }
    else
    {
        etape_globale++;
        pompe_time = 0;

        return millis();
    }
}

unsigned long Pami::eteindre_pompe(int etape_d_appel, unsigned long oldtime)
{
    if (etape_d_appel != etape_globale)
    {
        return oldtime;
    }

    static unsigned long pompe_time = 0;

    if (pompe_time == 0)
    {
        pompe_time = millis();
        digitalWrite(PIN_POMPE, LOW);
    }

    if (millis() - pompe_time < DELAY_POMPE)
    {
        return oldtime;
    }
    else
    {
        etape_globale++;
        pompe_time = 0;

        return millis();
    }
}


/*
Fonction de diagnostic général du robot
Modes :
1 = Interrupteurs & Tirette
2 = Capteur IR (ToF)
3 = Servomoteur
4 = Moteurs (Puissance brute)
5 = Encodeurs & Odométrie (À pousser à la main)
6 = Moteurs Individuels (Puissance brute)
7 = Homologation : Avance et s'arrête en fonction du capteur IR
8 = Avancer, reculer, tourner (Sans asservissement, juste pour voir si les fonctions de base marchent &  régler les gains)
*/
// void Pami::test(int mode)
// {
//     Serial.print("\n========== LANCEMENT DU TEST MODE : ");
//     Serial.print(mode);
//     Serial.println(" ==========");

//     switch (mode)
//     {
//     case 1: // --- TEST 1 : TIRETTE & INTERRUPTEURS ---
//     {
//         Serial.println("Test Interrupteurs... Modifiez leurs etats ! (Boucle infinie)");
//         while (true)
//         {
//             Serial.println("-------------------------");
//             delay(1000); // On attend 1s pour ne pas spammer le terminal
//         }
//         break;
//     }

//     case 2: // --- TEST 2 : CAPTEUR IR ---
//     {
//         Serial.println("Test Capteur IR... Passez votre main devant ! (Boucle infinie)");
//         while (true)
//         {
//             float dist = this->get_IR_distance();
//             Serial.print("Distance mesuree : ");
//             Serial.print(dist / 10.0);
//             Serial.println(" cm");
//             delay(200);
//         }
//         break;
//     }

//     case 3: // --- TEST 3 : SERVOMOTEUR ---
//     {
//         Serial.println("Test Servomoteur : Va-et-vient de 3 secondes");
//         while (true)
//         {
//             // Utilise les constantes ANGLE1 et ANGLE2 de ton define.h
//             this->blink_servo(1000, ANGLE1, ANGLE2);
//         }
//         Serial.println("Fin du test Servomoteur.");
//         break;
//     }

//     case 4: // --- TEST 4 : MOTEURS BRUTS ---
//     {
//         Serial.println("Test Moteurs : Attention, le robot va avancer puis reculer !");
//         delay(2000); // Laisse le temps de poser le robot ou de le lever

//         Serial.println("-> Marche Avant (Vitesse SPEED)");
//         this->tout_droit(SPEED);
//         delay(1500);

//         Serial.println("-> Arret");
//         this->tout_droit(0);
//         delay(1000);

//         Serial.println("-> Marche Arriere (Vitesse -SPEED)");
//         this->tout_droit(-SPEED);
//         delay(1500);

//         Serial.println("-> Arret Definitif");
//         this->tout_droit(0);
//         Serial.println("Fin du test Moteurs.");
//         break;
//     }

//     case 5: // --- TEST 5 : ODOMETRIE ---
//     {
//         Serial.println("Test Encodeurs... Poussez le robot a la main ! (Boucle infinie)");
//         m_p_mesure_pos->reinitialise();
//         while (true)
//         {
//             m_p_mesure_pos->loop(); // Met a jour les calculs
//             this->print_encodeur();
//             this->print_position();
//             this->print_speed();
//             Serial.println("-------------------------");
//             delay(250);
//         }
//         break;
//     }
//     case 6: // Essais roue droite & gauche indépendament
//     {
//         Serial.println("Test Moteurs Individuels : Attention, le robot va tester chaque roue indépendamment !");

//         while (true)
//         {
//             Serial.println("\n-> Test Roue Droite (Vitesse 200)");
//             m_p_moteur_d->set_speed(SPEED);
//             m_p_moteur_g->set_speed(0);
//             this->print_speed();
//             this->print_encodeur();
//             delay(1500);

//             Serial.println("\n-> Arret");
//             m_p_moteur_d->set_speed(0);
//             delay(1500);

//             Serial.println("\n-> Test Roue Gauche (Vitesse 200)");
//             m_p_moteur_d->set_speed(0);
//             m_p_moteur_g->set_speed(SPEED);
//             this->print_speed();
//             this->print_encodeur();
//             delay(1500);

//             Serial.println("\n-> Arret Definitif");
//             m_p_moteur_d->set_speed(0);
//             m_p_moteur_g->set_speed(0);
//             delay(1500);
//             Serial.println("Fin du test Moteurs Individuels.");
//         }
//         break;
//     }
//     case 7: // Homologation
//     {
//         Serial.println("Homologation : Le robot avance et s'arrête lorsque le capteur IR détecte un obstacle à moins de 5 cm (Boucle infinie)");

//         while (true)
//         {
//             float dist = this->get_IR_distance(); // en mm
//             Serial.print("Distance mesuree : ");
//             Serial.print(dist / 10.0);
//             Serial.println(" cm");

//             if (dist < 120 && dist > 0.5) // Si un obstacle est détecté à moins de 8 cm
//             {
//                 Serial.println("Obstacle détecté ! Arrêt du robot.");
//                 this->tout_droit(0);
//             }
//             else
//             {
//                 this->tout_droit(SPEED);
//             }
//             delay(200);
//         }
//         break;
//     }
//     case 8:
//     {
//         Serial.println("Test Avancer/Reculer/Tourner... Attention, le robot va avancer, reculer puis tourner !");

//         this->avancer(100);
//         delay(2000);
//         // this->reculer(100);
//         delay(2000);
//         this->tourner(180);
//     }

//     default:
//     {
//         Serial.println("Erreur : Mode de test inconnu ! (Choisissez entre 1 et 6)");
//         break;
//     }
//     }
// }

/*
Fonction pour bouger le servo entre deux angles en un temps donné
*/
void Pami::blink_servo(long temps_blink, int angle1, int angle2)
{
    servo->blink(temps_blink, angle1, angle2);
    delay(100);
}

/*
En mm
Fonction qui retourne la distance minimal au prochain obstacle détectée par le capteur infrarouge (ToF)
*/
double Pami::get_IR_distance(unsigned long oldtime)
{
    if (ir_sensor == nullptr)
    {
        Serial.println("Pas de capteur infrarouge");
        return -1;
    }
    else
    {
        ir_sensor->loop(oldtime);
        return ir_sensor->ir_minimum_distance;
    }
}

void Pami::print_encodeur(unsigned long oldtime)
{
    if (millis() - oldtime > 250)
    {
        Serial.print("Encodeur gauche : " + String(encodeur_l->mesure()));
        Serial.println(" | Encodeur droit : " + String(encodeur_r->mesure()));
    }
}