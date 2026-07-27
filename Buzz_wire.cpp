#include <Arduino.h>
#include <Servo.h>
int life_led[3] = {6, 3, 2};
int wire_detector = 12;
int buzzer = 10;
int coin_detector = 13;
int servo_pin = 11;
int photoresistor[2] = {A2, A1};
int potentiometer = A0;

bool coinInserted = false;
bool old_wire_state = 0;
bool gamestarted = false;

int lives = 3;
int endside = 0;
unsigned long timer = 20000;
unsigned long startTime = 0;
unsigned long oldbuzz = 0;
int Mod = 4;
int buzzer_delay = 0;
Servo coinServo;
void setup() {
  for (int i = 0; i < 3; i++) {
    pinMode(life_led[i], OUTPUT);
  }
  pinMode(wire_detector, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(coin_detector, INPUT);
  analogWrite(servo_pin, 0);
  Serial.begin(9600); // Initialize serial communication
  coinServo.attach(servo_pin);
  coinServo.write(80);
  // put your setup code here, to run once}:
}
void servo(int up) {
  if (up == 1) {
    coinServo.write(80);
    delay(1000); // Keep the servo in the position for a moment
  }
  else {
    coinServo.write(180); // Move servo back to original position  
    delay(1000); // Wait before checking for the next coin

  }
}
void startsound2(){
  tone(buzzer, 784, 250);  // G5
delay(300);
tone(buzzer, 784, 250);  // G5
delay(300);
tone(buzzer, 880, 250);  // A5
delay(300);
tone(buzzer, 880, 250);  // A5
delay(300);
tone(buzzer, 784, 500);  // G5 (Longer note)
delay(550);

// How I won-der what you are
tone(buzzer, 659, 250);  // E5
delay(300);
tone(buzzer, 659, 250);  // E5
delay(300);
tone(buzzer, 587, 250);  // D5
delay(300);
tone(buzzer, 587, 250);  // D5
delay(300);
tone(buzzer, 523, 500);  // C5 (Longer note)
delay(550);
}
void startsound(){
  tone(buzzer, 523, 62);  // C5 (ba)
  delay(80);              // Short pause

  tone(buzzer, 587, 62);  // D5 (da)
  delay(80);              // Short pause

  tone(buzzer, 659, 62);  // E5 (ba)
  delay(80);              // Short pause

  tone(buzzer, 784, 125); // G5 (ba)
  delay(160);             // Slightly longer pause

  tone(buzzer, 659, 250); // E5 (baaa)
  delay(300);
}
void merry_jingle(){

  tone(buzzer, 523, 150); // C5
  delay(150);
  tone(buzzer, 659, 150); // E5
  delay(150);
  tone(buzzer, 784, 150); // G5
  delay(150);
  tone(buzzer, 1047, 300); // C6 (High peak)
  delay(300);

  // Stepping down
  tone(buzzer, 880, 200); // A5
  delay(200);
  tone(buzzer, 784, 200); // G5
  delay(200);
  tone(buzzer, 659, 200); // E5
  delay(200);
  tone(buzzer, 523, 300); // C5
  delay(300);
  tone(buzzer, 587, 200); // D5
  delay(200);
  tone(buzzer, 784, 200); // G5
  delay(200);
  tone(buzzer, 988, 200); // B5
  delay(200);
  tone(buzzer, 1047, 600); // Final C6 flourish
  delay(600); 

}
void play_lose_sound() {
  tone(buzzer, 392, 300); // G4 note
  delay(350);                   // Small pause between notes

  // Second "womp" (Lower)
  tone(buzzer, 370, 300); // F#4 note
  delay(350);

  // Third "womp" (Lower still)
  tone(buzzer, 349, 300); // F4 note
  delay(350);

  // Final sad, dragging "wompppp" (Lowest and longest)
  tone(buzzer, 311, 700); // D#4 note
  delay(700);
}
void play_bad_sound() {
  tone(buzzer, 200, 500);
}
void timer_setup(){
  int rawInput = analogRead(A0);
  Mod = (rawInput * 5) / 1024 + 1;
  timer = Mod * (20 * 1000UL); // Convert to milliseconds
  if (Mod == 5){
    timer = 600 * 1000UL;
  }
}
void coin_detect() {
  if (digitalRead(coin_detector) == HIGH) {
    coinInserted = true;
    startsound();
  }
  else {
    coinInserted = false;
  }
}

int stick_check(){
  int light1 = analogRead(photoresistor[0]);
  int light2 = analogRead(photoresistor[1]);
  if (light1 > 700 && light2 < 300) {
    return 1;
  } 

  else if (light1 < 300 && light2 > 700) {
    return 2;
  }

  else {
    return 0;
  }

}

void life_leds(int lives = 3) {
  for (int i = 0; i < 3; i++) {
    digitalWrite(life_led[i], LOW);
  }
  for (int i = 0; i < lives; i++) {
    digitalWrite(life_led[i], HIGH);
  }
}

void wire_check(){
  if (digitalRead(wire_detector) == HIGH && old_wire_state == 0) {
    play_bad_sound();
    lives -= 1;
    old_wire_state = 1;
    delay(1000); // Debounce delay to avoid multiple detections
  }
  else if (digitalRead(wire_detector) == LOW && old_wire_state == 1) {
    old_wire_state = 0;
  }
}
void buzzer_timer(){
    if (millis()-startTime < timer*1/4) {
    buzzer_delay = 4000;
  }
  else if (millis()-startTime < timer*2/4) {
    buzzer_delay = 3000;
  }
  else if (millis()-startTime < timer*3/4) {
    buzzer_delay = 2000;
  }
  else {
    buzzer_delay = 1000;
  }

  if ((millis()-oldbuzz > buzzer_delay)) {
    tone(buzzer, 1000, 200);
    oldbuzz = millis();
  }
}
void Checkvalue(){
  Serial.print("Lives: ");
  Serial.print(lives);
  Serial.print(" | delay: ");
  Serial.print(buzzer_delay);
  Serial.print(" |  Time: ");
  Serial.print(millis()-startTime);
  Serial.print(" | old: ");
  Serial.print(oldbuzz);
  Serial.print(" | time int: ");
  Serial.print(millis()-oldbuzz);
  Serial.print(" | timeinter: ");
  Serial.print(millis()-startTime);
  Serial.print(" | wire state: ");
  Serial.print(digitalRead(wire_detector));
  Serial.print(" | pot: ");
  Serial.print(analogRead(potentiometer));
  Serial.print(" | Light1: ");
  Serial.print(analogRead(photoresistor[0]));
  Serial.print(" | Light2: ");
  Serial.print(analogRead(photoresistor[1]));
  Serial.print(" | mode: ");
  Serial.println(Mod);

}
void loop() {
  coin_detect();
  timer_setup();
  Checkvalue();
  while (coinInserted){
    Checkvalue();
    life_leds(lives);
    if (stick_check() == 0) {
      delay(1500);
    }
    else if (stick_check() == 1) {
      endside = 2;
      gamestarted = true;
      startTime = millis(); 
      startsound2();
    }
    else if (stick_check() == 2) {
      endside = 1;
      gamestarted = true;
      startTime = millis(); 
      startsound2();
    }
    while (gamestarted) {
      Checkvalue(); 
      if (millis()-startTime > timer) {
        lives = 0;
      }
      buzzer_timer();
      wire_check();
      life_leds(lives);
      if (lives <= 0) {
        play_lose_sound();
        servo(0);
        lives = 3;
        coinInserted = false;
        gamestarted = false;
        delay(1000);
        servo(1);
        break;
      }
      if (stick_check() == endside) {
        merry_jingle();
        lives = 3;
        servo(0);
        coinInserted = false;
        gamestarted = false;
        delay(1000);
        servo(1);
        break;
      }
    }
  }
}
