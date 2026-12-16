// Definição dos pinos
const int pinoSensor = A0;   // Pino analógico para o TMP36
const int pinoMotor  = 7;    // Pino digital para o motor (via transistor)
const int pinoLed    = 8;    // Pino digital para o LED vermelho
const int pinoBuzina = 9;    // Pino digital para o Piezo (buzina)

// Variáveis para cálculo de temperatura
int leituraSensor = 0;
float tensao = 0.0;
float temperaturaC = 0.0;

void setup() {
  // Configura os pinos de saída
  pinMode(pinoMotor, OUTPUT);
  pinMode(pinoLed, OUTPUT);
  pinMode(pinoBuzina, OUTPUT);
  
  // Inicia a comunicação serial para monitoramento na tela
  Serial.begin(9600);
}

void loop() {
  // (a) Leitura da temperatura
  leituraSensor = analogRead(pinoSensor);
  
  // Converte a leitura analógica (0-1023) para tensão (0-5V)
  tensao = leituraSensor * (5.0 / 1023.0);
  
  // Converte a tensão para graus Celsius (fórmula específica do TMP36)
  temperaturaC = (tensao - 0.5) * 100.0;
  
  // Exibe a temperatura atual no Monitor Serial
  Serial.print("Temperatura atual: ");
  Serial.print(temperaturaC);
  Serial.println(" C");

  // (b) Acionamento do ventilador se temperatura >= 30 °C
  if (temperaturaC >= 30.0) {
    digitalWrite(pinoMotor, HIGH); // Liga o motor
  } else {
    digitalWrite(pinoMotor, LOW);  // Desliga o motor
  }

  // (c) Alerta de emergência se temperatura > 50 °C
  if (temperaturaC > 50.0) {
    digitalWrite(pinoLed, HIGH);   // Acende o LED vermelho
    tone(pinoBuzina, 1000);        // Aciona a buzina com frequência de 1000 Hz
  } else {
    digitalWrite(pinoLed, LOW);    // Apaga o LED vermelho
    noTone(pinoBuzina);            // Desliga a buzina
  }

  // Pequena pausa de 500ms para estabilidade da leitura
  delay(500);
}
