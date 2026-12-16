# 🌱 Sistema de Monitoramento e Controle de Temperatura para Estufa (IoT / Arduino)

Este projeto consiste na simulação de um sistema automatizado para controle térmico de uma estufa de hortaliças, desenvolvido na plataforma **TinkerCad** utilizando **Arduino Uno R3** e programação em **C/C++**.

---

## 📋 Funcionalidades do Sistema

O circuito realiza o monitoramento contínuo da temperatura ambiente e atua automaticamente em três estágios:

1. **Leitura Contínua:** Captura a tensão analógica do sensor de temperatura e a converte para graus Celsius ($^\circ\text{C}$), exibindo os dados no Monitor Serial.
2. **Controle de Ventilação ($\ge 30\,^\circ\text{C}$):** Quando a temperatura atinge ou ultrapassa $30\,^\circ\text{C}$, um motor CC (simulando um exaustor/ventilador) é acionado automaticamente para resfriar o ambiente.
3. **Alerta de Emergência ($> 50\,^\circ\text{C}$):** Caso a temperatura ultrapasse $50\,^\circ\text{C}$, além de manter o ventilador ligado, o sistema aciona um **LED vermelho** e uma **buzina (Piezo)** para alertar sobre risco crítico às hortaliças.

---

## 🛠️ Componentes Utilizados

| Quantidade | Componente | Especificação / Função no Circuito |
| :---: | :--- | :--- |
| **1x** | Arduino Uno R3 | Microcontrolador principal responsável pela lógica em C. |
| **1x** | Placa de Ensaio (Protoboard) | Base para distribuição de energia e conexões. |
| **1x** | Sensor de Temperatura | Modelo **TMP36** (leitura analógica de $-40\,^\circ\text{C}$ a $125\,^\circ\text{C}$). |
| **1x** | Motor CC (DC) | Simula o sistema de ventilação/exaustão da estufa. |
| **1x** | Transistor NPN (BJT) | Atua como chave eletrônica para acionar o motor com segurança. |
| **1x** | Diodo Retificador | Modelo **1N4007** (proteção contra corrente reversa/indutiva do motor). |
| **1x** | Piezo (Buzzer) | Emissor sonoro para o alarme de emergência. |
| **1x** | LED Vermelho | Indicador visual de emergência. |
| **2x** | Resistores | 1x de **$220\,\Omega$** (proteção do LED) e 1x de **$1\,\text{k}\Omega$** (base do transistor). |

---

## 🔌 Esquema de Ligação (Pinagem)

### 1. Alimentação da Protoboard
* **5V (Arduino)** $\rightarrow$ Barramento positivo (`+`) da protoboard.
* **GND (Arduino)** $\rightarrow$ Barramento negativo (`-`) da protoboard.

### 2. Sensor de Temperatura (TMP36)
*(Com a face plana voltada para frente, da esquerda para a direita)*:
* **Pino 1 (Esquerda - VCC):** Ligado ao barramento positivo (`5V`).
* **Pino 2 (Meio - Vout):** Ligado à porta analógica **`A0`** do Arduino.
* **Pino 3 (Direita - GND):** Ligado ao barramento negativo (`GND`).

### 3. Sistema de Alarme (LED e Buzina)
* **LED Vermelho:**
  * **Ânodo (`+` / perna longa):** Ligado em série com o resistor de **$220\,\Omega$** até o **Pino Digital `8`**.
  * **Cátodo (`-` / perna curta):** Ligado ao `GND`.
* **Piezo (Buzina):**
  * **Terminal Positivo (`+`):** Ligado ao **Pino Digital `9`**.
  * **Terminal Negativo (`-`):** Ligado ao `GND`.

### 4. Sistema de Ventilação (Motor CC + Transistor NPN)
* **Transistor NPN:**
  * **Emissor (`E`):** Ligado diretamente ao `GND`.
  * **Base (`B`):** Ligado através do resistor de **$1\,\text{k}\Omega$** ao **Pino Digital `7`**.
  * **Coletor (`C`):** Ligado ao terminal negativo (`-`) do Motor CC.
* **Motor CC:**
  * **Terminal Positivo (`+`):** Ligado diretamente ao barramento `5V`.
* **Diodo (1N4007):**
  * Conectado em paralelo aos terminais do motor (faixa cinza/cátodo voltada para o lado do `5V`) para evitar picos de tensão reversa ao desligar o motor.

---

## 💻 Código-Fonte (C / Arduino)

```cpp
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
  
  // Inicia a comunicação serial para monitoramento
  Serial.begin(9600);
}

void loop() {
  // (a) Leitura da temperatura
  leituraSensor = analogRead(pinoSensor);
  
  // Converte a leitura analógica (0-1023) para tensão (0-5V)
  tensao = leituraSensor * (5.0 / 1023.0);
  
  // Converte a tensão para graus Celsius (fórmula do TMP36)
  temperaturaC = (tensao - 0.5) * 100.0;
  
  // Exibe a temperatura atual no Monitor Serial
  Serial.print("Temperatura atual: ");
  Serial.print(temperaturaC);
  Serial.println(" °C");

  // (b) Acionamento do ventilador se temperatura >= 30 °C
  if (temperaturaC >= 30.0) {
    digitalWrite(pinoMotor, HIGH); // Liga o motor
  } else {
    digitalWrite(pinoMotor, LOW);  // Desliga o motor
  }

  // (c) Alerta de emergência se temperatura > 50 °C
  if (temperaturaC > 50.0) {
    digitalWrite(pinoLed, HIGH);   // Acende o LED vermelho
    tone(pinoBuzina, 1000);        // Aciona a buzina (1000 Hz)
  } else {
    digitalWrite(pinoLed, LOW);    // Apaga o LED vermelho
    noTone(pinoBuzina);            // Desliga a buzina
  }

  // Pausa de 500ms para estabilidade da leitura
  delay(500);
}
```

---

## 🚀 Como Executar a Simulação

1. Acesse o [TinkerCad](https://www.tinkercad.com/) e crie um novo projeto de **Circuitos**.
2. Monte os componentes seguindo o esquema de ligação descrito acima.
3. Clique na aba **Código**, altere o modo de *Blocos* para **Texto** e cole o código-fonte.
4. Clique em **Iniciar Simulação**.
5. Clique sobre o sensor **TMP36** e arraste o controle deslizante virtual para testar as faixas de temperatura:
   * **$25\,^\circ\text{C}$:** Sistema em repouso (Motor `0 RPM`, LED apagado, buzina muda).
   * **$38\,^\circ\text{C}$:** Ventilação ativa (Motor girando, sem alertas).
   * **$55\,^\circ\text{C}$:** Estado de emergência (Motor girando, LED vermelho aceso e alarme sonoro ativo).
