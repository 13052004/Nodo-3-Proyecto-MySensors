#define MY_NODE_ID 114
#define MY_RADIO_RF24
#define MY_DEBUG

#define MY_RF24_CHANNEL 115
#define MY_RF24_CS_PIN 9   // Arduino Nano RF integrado
#define MY_RF24_CE_PIN 10  // Arduino Nano RF integrado

#include <MySensors.h>

// ---------------------------
// CONFIGURACIÓN DEL SENSOR
// ---------------------------
#define PIN_LDR A0          // LDR conectado a A0
#define PIN_LED A1
#define PIN_LED2 A2
#define PIN_LED3 A3
#define ID_LUZ 1            // ID del sensor de luz

MyMessage msgLuz(ID_LUZ, V_LIGHT_LEVEL);

int ultimoValorEnviado = -1;

// ---------------------------
// PRESENTACIÓN DEL NODO
// ---------------------------
void presentation() {
  sendSketchInfo("Nodo Sensor Luz", "1.0");

  // Tipo S_LIGHT_LEVEL → % de luz
  present(ID_LUZ, S_LIGHT_LEVEL);
}

// ---------------------------
// SETUP
// ---------------------------
void setup() {
  pinMode(PIN_LDR, INPUT);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  pinMode(PIN_LED2, OUTPUT);
  digitalWrite(PIN_LED2, LOW);

  pinMode(PIN_LED3, OUTPUT);
  digitalWrite(PIN_LED3, LOW);
}

// ---------------------------
// LOOP PRINCIPAL
// ---------------------------
void loop() {

  // Leer valor analógico de 0 a 1023
  int lectura = analogRead(PIN_LDR);

  // Convertir a porcentaje 0–100
  int luzPorcentaje = map(lectura, 0, 1023, 0, 100);
  if(luzPorcentaje >= 60){
    digitalWrite(PIN_LED, HIGH);
    
  }else{
    digitalWrite(PIN_LED, LOW);
    
  }
  if(luzPorcentaje > 20 && luzPorcentaje < 60){
    digitalWrite(PIN_LED3, HIGH);
  }
  else{
    digitalWrite(PIN_LED3, LOW);
  }
  if (luzPorcentaje <= 20){
    digitalWrite(PIN_LED2, HIGH);
    
  }
  else{
    digitalWrite(PIN_LED2, LOW);

  }

  // Enviar solo si cambia (evita saturar MySensors)
  if (luzPorcentaje != ultimoValorEnviado) {
    send(msgLuz.set(luzPorcentaje));
    ultimoValorEnviado = luzPorcentaje;

    Serial.print("Luz (%): ");
    Serial.println(luzPorcentaje);
  }


  wait(1000);  // 1 segundo entre lecturas
}

void receive(const MyMessage &message) {
  // Este nodo solo envía, no recibe nada.
}
