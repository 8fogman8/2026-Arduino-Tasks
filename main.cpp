#include <Arduino.h>


int speaker_port = 5;
int RGB_led_port[3] = {9, 10, 11};
int mole_button_ports[4] = {6, 7, 8, 3};
int Mole_up_port[4] = {12, 2, 13, 4};
int potentiometer_port = A0;
int mole_up[4] = {0, 0, 0, 0};
int score = 0;
int computer_score = 0;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    pinMode(mole_button_ports[i], INPUT);
    pinMode(Mole_up_port[i], OUTPUT);
  } 
  for (int i = 0; i < 3; i++) {

    pinMode(RGB_led_port[i], OUTPUT);
  }
  pinMode(speaker_port, OUTPUT);
}
void play_good_tone() {
  tone(speaker_port, 1000, 200);
}
void play_med_tone() {  
  tone(speaker_port, 500, 200);
}
void play_bad_sound() {
  tone(speaker_port, 200, 500);
}

void play_start_sound() {
  tone(speaker_port, 500, 300);
  delay(300);
  tone(speaker_port, 700, 300);
  delay(300);
  tone(speaker_port, 900, 300);
}
void play_lose_sound() {
  tone(speaker_port, 392, 300); // G4 note
  delay(350);                   // Small pause between notes

  // Second "womp" (Lower)
  tone(speaker_port, 370, 300); // F#4 note
  delay(350);

  // Third "womp" (Lower still)
  tone(speaker_port, 349, 300); // F4 note
  delay(350);

  // Final sad, dragging "wompppp" (Lowest and longest)
  tone(speaker_port, 311, 700); // D#4 note
  delay(700);
}
void play_win_sound() {
tone(speaker_port, 523, 150); // C5
  delay(150);
  tone(speaker_port, 659, 150); // E5
  delay(150);
  tone(speaker_port, 784, 150); // G5
  delay(150);
  tone(speaker_port, 1047, 300); // C6 (High peak)
  delay(300);

  // Stepping down
  tone(speaker_port, 880, 200); // A5
  delay(200);
  tone(speaker_port, 784, 200); // G5
  delay(200);
  tone(speaker_port, 659, 200); // E5
  delay(200);
  tone(speaker_port, 523, 300); // C5
  delay(300);
  tone(speaker_port, 587, 200); // D5
  delay(200);
  tone(speaker_port, 784, 200); // G5
  delay(200);
  tone(speaker_port, 988, 200); // B5
  delay(200);
  tone(speaker_port, 1047, 600); // Final C6 flourish
  delay(600); 
}
void RGB_led(int r, int g, int b) {
  digitalWrite(RGB_led_port[0], r);
  digitalWrite(RGB_led_port[1], g);
  digitalWrite(RGB_led_port[2], b);
}
void Chose_mole() {
  int i = random(0, 4); 
    digitalWrite(Mole_up_port[i], HIGH);
    mole_up[i] = 1;
}
void player_choices() {
  unsigned long start_time = millis();
  unsigned long delay_time = analogRead(potentiometer_port);
  while (millis() - start_time < delay_time+100) {
    for (int i = 0; i < 4; i++) {
      if (digitalRead(mole_button_ports[i]) == HIGH && mole_up[i] == 1) {
        mole_up[i] = 0;
        RGB_led(0, 255, 0);
        play_good_tone();
        digitalWrite(Mole_up_port[i], LOW);
        score++;
        return;
      }
      else if (digitalRead(mole_button_ports[i]) == HIGH && mole_up[i] == 0) {
        play_bad_sound();
        RGB_led(255, 0, 0);
        computer_score++;
        return;
      }
      Serial.println("Player Score: " + String(score) + " | Computer Score: " + String(computer_score) + " | Button: " + String(i));
    }
  }
}

void loop() {
  play_start_sound();
  Chose_mole();
  player_choices();
  for (int j = 0; j < 4; j++) {
    if (mole_up[j] == 1) {
      play_bad_sound();
      RGB_led(255, 0, 0);
      digitalWrite(Mole_up_port[j], LOW);
      mole_up[j] = 0;
      computer_score++;
    }
  }
  delay(1000); // Short pause before next round
  if  (score == 5){
    play_win_sound();
    score = 0;
    computer_score = 0;
  }
  if (computer_score == 5){
    play_lose_sound();
    score = 0;
    computer _score = 0;

  }
}

