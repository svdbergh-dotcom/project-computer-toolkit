// afstandssensor
const int trig = 2;
const int echo = 3;
int afstandValue = 0;
int afstandDrempel = 50;
// knoppen
const int pauzeKnop = 5;
const int resetKnop = 6;
int pauzeDuur = 600;
bool pauzeActief = false;
int vorigePauzeStatus = HIGH;
int vorigeResetStatus = HIGH;
int resterendeTijd = 0;
unsigned long vorigeSeconde = 0;
// joystick
const int joystickLR = A0;
const int joystickKnop = 7;
int joystickValue = 0;
int vorigeJoystickValue = 0;
// RGB-led
const int rood = 9;
const int groen = 10;
const int blauw = 11;
// buzzer
const int buzzer = 12;
// lichtsensor
const int licht = A3;
int lichtValue = 0;
int lichtDrempel = 500;


void setup() {
  Serial.begin(9600);

  // afstandssensor
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  // knoppen
  pinMode(pauzeKnop, INPUT_PULLUP);
  pinMode(resetKnop, INPUT_PULLUP);
  pinMode(joystickKnop, INPUT_PULLUP);

  // RGB-led
  pinMode(rood, OUTPUT);
  pinMode(groen, OUTPUT);
  pinMode(blauw, OUTPUT);

  // buzzer
  pinMode(buzzer, OUTPUT);
}


void loop() {
  // afstandssensor
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duur = pulseIn(echo, HIGH, 50000);
  if (duur == 0) {
  afstandValue = -1;
  }
else {
  afstandValue = duur * 0.034 / 2;
  }

// opdrachten Node-RED
if (Serial.available() > 0) {
  char opdracht = Serial.read();

  if (opdracht == 'P') {
    if (pauzeActief == true) {
      pauzeActief = false;
    }
    else {
      if (resterendeTijd <= 0) {
        resterendeTijd = pauzeDuur;
      }
      noTone(buzzer);
      pauzeActief = true;
      vorigeSeconde = millis();
    }
  }

  if (opdracht == 'A' || opdracht == 'L') {
    int waarde = Serial.parseInt();

    if (opdracht == 'A') {
      afstandDrempel = waarde;
    }
    if (opdracht == 'L') {
      lichtDrempel = waarde;
    }
  }
}
  // knoppen
  int pauzeStatus = digitalRead(pauzeKnop);
  if (pauzeStatus == LOW && vorigePauzeStatus == HIGH) {
    if (pauzeActief == true) {
      pauzeActief = false;
    }
    else {
      if (resterendeTijd <= 0) {
        resterendeTijd = pauzeDuur;
      }
      noTone(buzzer);
      pauzeActief = true;
      vorigeSeconde = millis();
    }
  }
  vorigePauzeStatus = pauzeStatus;

  int resetStatus = digitalRead(resetKnop);
  if (resetStatus == LOW && vorigeResetStatus == HIGH) {
    pauzeActief = false;
    pauzeDuur = 600;
    resterendeTijd = 0;
    noTone(buzzer);
  }
  vorigeResetStatus = resetStatus;

  // joystick
  joystickValue = analogRead(joystickLR);

  // pauze verkorten (naar links)
  if (joystickValue < 200 && vorigeJoystickValue >= 200) {
    pauzeDuur = pauzeDuur - 60;
  }
  // pauze verlengen (naar rechts)
  if (joystickValue > 800 && vorigeJoystickValue <= 800) {
    pauzeDuur = pauzeDuur + 60;
  }

  vorigeJoystickValue = joystickValue;

  // joystick indrukken
  if (pauzeActief == true) {
    if (millis() - vorigeSeconde >= 1000) {
      resterendeTijd--;
      vorigeSeconde = millis();
    }
    if (resterendeTijd <= 0) {
      pauzeActief = false;
      tone(buzzer, 1000);
    }
  }
  // RGBled 
  if (afstandValue == -1) {
  digitalWrite(rood, LOW);
  digitalWrite(groen, LOW);
  digitalWrite(blauw, HIGH);
  }
  else if (afstandValue < afstandDrempel) {
  digitalWrite(rood, HIGH);
  digitalWrite(groen, LOW);
  digitalWrite(blauw, LOW);
  }
  else {
  digitalWrite(rood, LOW);
  digitalWrite(groen, HIGH);
  digitalWrite(blauw, LOW);
  }
 // lichtsensor
lichtValue = analogRead(licht);

// data voor Node-RED
Serial.print(afstandValue);
Serial.print(",");
Serial.print(lichtValue);
Serial.print(",");
Serial.print(resterendeTijd);
Serial.print(",");
Serial.print(pauzeDuur);
Serial.print(",");
Serial.print(pauzeActief);
Serial.print(",");

// lichtwaarschuwing
if (lichtValue < lichtDrempel) {
  Serial.println("Te weinig licht");
}
else {
  Serial.println("Voldoende licht");
}

delay(100);
}