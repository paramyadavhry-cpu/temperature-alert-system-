#include <DHT.h>

// Sensor and component pins
#define DHTPIN 2
#define DHTTYPE DHT11

#define BUZZER_PIN 8
#define LED_PIN 7

// Create DHT sensor object
DHT dht(DHTPIN, DHTTYPE);

void setup() {

  Serial.begin(9600);

  dht.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Serial.println("TEMPERATURE ALERT SYSTEM");
  Serial.println("------------------------");
}

void loop() {

  float temperature = dht.readTemperature();

  if (isnan(temperature)) {
    Serial.println("DHT11 Sensor Error! Check Wiring.");
    delay(2000);
    return;
  }

  Serial.print("Current Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  if (temperature >= 30) {

    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);

    Serial.println("HIGH TEMPERATURE ALERT!");

  } 
  else {

    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);

    Serial.println("Temperature is Normal.");

  }

  Serial.println("------------------------");

  delay(2000);
}
