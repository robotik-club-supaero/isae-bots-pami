#include <Encodeur.h>

void encodeur_setup()
{
    print_time = millis();
    encoder_l.attachHalfQuad(DT_L, CLK_L);
    encoder_l.setCount(0); 
    encoder_r.attachHalfQuad(DT_R, CLK_R);
    encoder_r.setCount(0);
}

long encodeur_l_mesure()
{
    return (INV_ENC_L == true) ? -encoder_l.getCount() : encoder_l.getCount();
}

long encodeur_r_mesure()
{
    return (INV_ENC_R == true) ? -encoder_r.getCount() : encoder_r.getCount();
}

void encodeur_l_clear_count() {
    encoder_l.setCount(0);
}
void encodeur_r_clear_count() {
    encoder_r.setCount(0);
}

void encodeur_loop()
{
    if (millis() - print_time > 100)
    {
        Serial.print("Encodeur left : ");
        Serial.println(encodeur_l_mesure()); // affiche la valeur du compteur de l'encodeur
        Serial.print("Encodeur right : ");
        Serial.println(encodeur_r_mesure()); // affiche la valeur du compteur de l'encodeur
        print_time = millis();
    }
}