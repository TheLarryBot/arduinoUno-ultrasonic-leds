#define TRIG 9
#define ECHO 10

int leds[] = {2,3,4,5,6,7,8,11,12,13}; // 10 LEDs
long duracion;
int distancia;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  for (int i = 0; i < 10; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void loop() {
  // Medir distancia
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duracion = pulseIn(ECHO, HIGH);
  distancia = duracion * 0.034 / 2;  // cm

  Serial.println(distancia);

  // Normal: encender LEDs como barra
  int nivel = map(distancia, 5, 60, 10, 0);
  nivel = constrain(nivel, 0, 10);

  for (int i = 0; i < 10; i++) {
    if (i < nivel) {
      digitalWrite(leds[i], HIGH);
    } else {
      digitalWrite(leds[i], LOW);
    }
  }

  // Zona de alerta: rojos parpadean
  if (distancia <= 15 && distancia > 8) {
    blinkReds();
  }

  // Zona crítica: todos parpadean
  if (distancia <= 8) {
    blinkAll();
  }

  delay(100);
}

// Función para parpadear rojos
void blinkReds() {
  digitalWrite(leds[8], HIGH);
  digitalWrite(leds[9], HIGH);
  delay(200);
  digitalWrite(leds[8], LOW);
  digitalWrite(leds[9], LOW);
  delay(200);
}

// Función para parpadear todos
void blinkAll() {
  for (int i = 0; i < 10; i++) digitalWrite(leds[i], HIGH);
  delay(150);
  for (int i = 0; i < 10; i++) digitalWrite(leds[i], LOW);
  delay(150);
}
