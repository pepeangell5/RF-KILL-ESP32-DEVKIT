#include <Arduino.h>
#include <RF24.h>
#include <esp_system.h>

namespace {

constexpr uint8_t RADIO_A_CE = 5;
constexpr uint8_t RADIO_A_CSN = 17;
constexpr uint8_t RADIO_B_CE = 16;
constexpr uint8_t RADIO_B_CSN = 4;

// RF24 interpreta el numero de canal como un desplazamiento en MHz:
// frecuencia = 2400 MHz + canal. Por ello 2..80 cubre 2402..2480 MHz.
constexpr uint8_t MIN_RF_CHANNEL = 2;
constexpr uint8_t MAX_RF_CHANNEL = 80;
constexpr uint8_t RF_CHANNEL_COUNT =
    MAX_RF_CHANNEL - MIN_RF_CHANNEL + 1;

// Como 37 y 79 son coprimos, sumar 37 modulo 79 genera una permutacion:
// se visitan los 79 canales exactamente una vez antes de repetir el ciclo.
// El segundo radio conserva un desplazamiento no nulo de 39 posiciones, por
// lo que nunca coincide con el primero durante el barrido.
constexpr uint8_t SWEEP_STEP = 37;
constexpr uint8_t RADIO_OFFSET = 39;

// Tiempo de permanencia por pareja de canales. random() usa limite superior
// exclusivo, por eso improvedSweep() suma 1 al maximo. El promedio es 150 us
// y un ciclo ideal tarda 79 * 150 us = 11.85 ms, mas las operaciones SPI.
constexpr uint16_t MIN_DWELL_US = 130;
constexpr uint16_t MAX_DWELL_US = 170;

uint8_t sweepIndex = 0;
uint8_t radioAChannel = MIN_RF_CHANNEL;
uint8_t radioBChannel = MIN_RF_CHANNEL + RADIO_OFFSET;

constexpr uint32_t RADIO_SPI_SPEED = 16000000;
RF24 radioA(RADIO_A_CE, RADIO_A_CSN, RADIO_SPI_SPEED);
RF24 radioB(RADIO_B_CE, RADIO_B_CSN, RADIO_SPI_SPEED);

bool radioAReady = false;
bool radioBReady = false;

void improvedSweep() {
  sweepIndex = (sweepIndex + SWEEP_STEP) % RF_CHANNEL_COUNT;

  radioAChannel = MIN_RF_CHANNEL + sweepIndex;
  radioBChannel =
      MIN_RF_CHANNEL + ((sweepIndex + RADIO_OFFSET) % RF_CHANNEL_COUNT);

  radioA.setChannel(radioAChannel);
  radioB.setChannel(radioBChannel);

  delayMicroseconds(random(MIN_DWELL_US, MAX_DWELL_US + 1));
}

void prepareRadioPins() {
  pinMode(RADIO_A_CE, OUTPUT);
  pinMode(RADIO_A_CSN, OUTPUT);
  pinMode(RADIO_B_CE, OUTPUT);
  pinMode(RADIO_B_CSN, OUTPUT);

  digitalWrite(RADIO_A_CE, LOW);
  digitalWrite(RADIO_B_CE, LOW);
  digitalWrite(RADIO_A_CSN, HIGH);
  digitalWrite(RADIO_B_CSN, HIGH);
}

void printRadioStatus(const char* name, bool ready) {
  Serial.print(name);
  Serial.println(ready ? ": OK" : ": FALLO");
}

}  // namespace

void setup() {
  Serial.begin(115200);
  randomSeed(esp_random());
  delay(250);
  Serial.println("\nRF-KILL: inicio automatico");

  prepareRadioPins();
  delay(100);

  radioA.begin();
  radioB.begin();
  delay(500);

  radioA.begin();
  radioB.begin();

  radioA.setAutoAck(false);
  radioA.stopListening();
  radioA.setRetries(0, 0);
  radioA.setPayloadSize(32);
  radioA.setAddressWidth(5);
  radioA.setPALevel(RF24_PA_MAX, true);
  radioA.setDataRate(RF24_2MBPS);
  radioA.setCRCLength(RF24_CRC_DISABLED);

  radioB.setAutoAck(false);
  radioB.stopListening();
  radioB.setRetries(0, 0);
  radioB.setPayloadSize(32);
  radioB.setAddressWidth(5);
  radioB.setPALevel(RF24_PA_MAX, true);
  radioB.setDataRate(RF24_2MBPS);
  radioB.setCRCLength(RF24_CRC_DISABLED);

  radioAReady = radioA.isChipConnected();
  radioBReady = radioB.isChipConnected();

  printRadioStatus("nRF24 #1", radioAReady);
  printRadioStatus("nRF24 #2", radioBReady);

  radioA.startConstCarrier(RF24_PA_MAX, radioAChannel);
  radioB.startConstCarrier(RF24_PA_MAX, radioBChannel);
  delay(400);

  if (!radioAReady && !radioBReady) {
    Serial.println("Sin radios disponibles; revisa cableado y alimentacion.");
  } else {
    Serial.println("Barrido automatico activo.");
  }
}

void loop() {
  while (radioAReady || radioBReady) {
    improvedSweep();
  }

  delay(1000);
}
