#include <Arduino.h>

int speaker_port = 5;
int Time_led_port[3] = {9, 10, 11};
int rock_button_port = 6;
int paper_button_port = 7;
int scissors_button_port = 8;
int Comp_rock_led_port = 12;
int Comp_paper_led_port = 2;
int Comp_scissors_led_port = 13;
int RPS_port[3] = {Comp_rock_led_port, Comp_paper_led_port, Comp_scissors_led_port};

// put function declarations here:
int comp_choice = 0;
int player_choice = 0;
int score = 0;
int computer_score = 0;
void setup() {
  // put your setup code here, to run once:
  pinMode(speaker_port, OUTPUT);
  for (int i = 0; i < 3; i++) {
    pinMode(Time_led_port[i], OUTPUT);
  }
  pinMode(rock_button_port, INPUT);
  pinMode(paper_button_port, INPUT);
  pinMode(scissors_button_port, INPUT);
  pinMode(Comp_rock_led_port, OUTPUT);
  pinMode(Comp_paper_led_port, OUTPUT);
  pinMode(Comp_scissors_led_port, OUTPUT);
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
void time_led_state(int state) {
  if (state == 0) {
    analogWrite(Time_led_port[0], 0);
    analogWrite(Time_led_port[1], 255);
    analogWrite(Time_led_port[2], 0);
  } else if (state == 1) {
    analogWrite(Time_led_port[0], 255);
    analogWrite(Time_led_port[1], 255);
    analogWrite(Time_led_port[2], 0);
  } else if (state == 2) {
    analogWrite(Time_led_port[0], 255);
    analogWrite(Time_led_port[1], 0);
    analogWrite(Time_led_port[2], 0);
  }
}
void Comp_choices() {
  comp_choice = random(0, 3);
  if (comp_choice == 0) {
    digitalWrite(Comp_rock_led_port, HIGH);
    digitalWrite(Comp_paper_led_port, LOW);
    digitalWrite(Comp_scissors_led_port, LOW);
  } else if (comp_choice == 1) {
    digitalWrite(Comp_rock_led_port, LOW);
    digitalWrite(Comp_paper_led_port, HIGH);
    digitalWrite(Comp_scissors_led_port, LOW);
  } else {
    digitalWrite(Comp_rock_led_port, LOW);
    digitalWrite(Comp_paper_led_port, LOW);
    digitalWrite(Comp_scissors_led_port, HIGH);
  }
}

void player_choices() {
  bool pressed = false;
  int i = 0;
  tone(speaker_port, 700, 100);
  while (pressed == false) {
    i++;
    if (i == 12) {
      tone(speaker_port, 700, 100);
      digitalWrite(RPS_port[i/4 - 1], HIGH);
      i = 0;
    } 
    if (i == 4|| i == 8) {
      digitalWrite(RPS_port[i/4 - 1], HIGH);
    }
    delay(100);
  if (digitalRead(rock_button_port) == HIGH) {
    player_choice = 0;
    pressed = true;
  } else if (digitalRead(paper_button_port) == HIGH) {
    player_choice = 1;
    pressed = true;
  } else if (digitalRead(scissors_button_port) == HIGH) {
    player_choice = 2;
    pressed = true;
  }
  digitalWrite(RPS_port[i/4 - 1], LOW);
  digitalWrite(RPS_port[2], LOW);
  }
  for (int j = 0; j < 3; j++) {
    digitalWrite(RPS_port[j], LOW);
  }
}


void check_winner() {
  if (player_choice == comp_choice) {
    play_med_tone();
    time_led_state(1);
  } else if ((player_choice == 0 && comp_choice == 2) || (player_choice == 1 && comp_choice == 0) || (player_choice == 2 && comp_choice == 1)) {
    play_good_tone();
    score++;
    time_led_state(0);
  } else {
    play_bad_sound();
    computer_score++;
    time_led_state(2);
  }
}

void loop() {    
play_start_sound();
player_choices();
digitalWrite(RPS_port[player_choice], HIGH);
Comp_choices();
check_winner();
delay(2000);
if (score == 3){
  play_win_sound();
  score = 0;
  computer_score = 0;
}
if (computer_score == 3){
  play_lose_sound();
  score = 0;
  computer_score = 0;
}
}