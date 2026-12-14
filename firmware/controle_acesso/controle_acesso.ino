/*
 * ============================================================================
 *  Sistema Automatizado de Controle de Acesso e Sinalização
 *  Automated Access Control and Signaling System
 * ============================================================================
 *  Faculdade Engenheiro Salvador Arena — Engenharia da Computação
 *  Disciplina / Course: Eletricidade Aplicada — 2º semestre — 2026
 *
 *  Integrantes / Team:
 *    Gustavo Ferreira Prudêncio Leal
 *    Eric Macedo Carvalho
 *    Wictor Carlos
 *    Rian
 *    João
 *    Eduardo
 *
 *  Hardware: Arduino UNO, HC-SR04, Servo SG90, LED RGB (cátodo comum /
 *            common cathode), buzzer passivo / passive buzzer, pushbutton,
 *            potenciômetro / potentiometer, 3x resistores 1 kΩ.
 *
 *  Pinagem / Pinout:
 *    D2  -> HC-SR04 TRIG        D9  -> LED RGB R
 *    D4  -> HC-SR04 ECHO        D10 -> LED RGB G
 *    D3  -> Servo SG90 (sinal)  D11 -> LED RGB B
 *    D7  -> Pushbutton          D8  -> Buzzer
 *    A0  -> Potenciômetro (terminal central / wiper)
 * ============================================================================
 */

#include <Servo.h>  // Biblioteca padrão de servo do Arduino | Standard Arduino servo library

Servo cancela;      // Objeto do servo, chamado "cancela" | Servo object, named "cancela" (gate)

// ---------------------------------------------------------------------------
// Definição dos pinos | Pin definitions
// ---------------------------------------------------------------------------
const int pinoTrig    = 2;   // Trigger do ultrassônico | Ultrasonic trigger
const int pinoEcho    = 4;   // Echo do ultrassônico | Ultrasonic echo
const int pinoPot     = A0;  // Potenciômetro | Potentiometer
const int pinoServo   = 3;   // Servomotor | Servo motor
const int vermelhoRGB = 9;   // LED RGB - vermelho | RGB LED - red
const int verdeRGB    = 10;  // LED RGB - verde | RGB LED - green
const int azulRGB     = 11;  // LED RGB - azul | RGB LED - blue
const int pinoBuzzer  = 8;   // Buzzer passivo | Passive buzzer
const int pinoBotao   = 7;   // Botão (push button) | Push button

// ---------------------------------------------------------------------------
// Variáveis globais | Global variables
// ---------------------------------------------------------------------------
float d       = 0;  // Distância medida pelo sensor (cm) | Distance measured by the sensor (cm)
int   limite  = 0;  // Distância de detecção definida pelo potenciômetro (cm) | Detection distance set by the pot (cm)
int   posicao = 0;  // Posição atual da cancela em graus | Current gate position in degrees

// ---------------------------------------------------------------------------
// Inicialização | Setup
// ---------------------------------------------------------------------------
void setup() {
  pinMode(pinoTrig, OUTPUT);         // Trigger como saída | Trigger as output
  pinMode(pinoEcho, INPUT);          // Echo como entrada | Echo as input
  pinMode(vermelhoRGB, OUTPUT);      // LED como saída | LED as output
  pinMode(verdeRGB, OUTPUT);
  pinMode(azulRGB, OUTPUT);
  pinMode(pinoBuzzer, OUTPUT);       // Buzzer como saída | Buzzer as output
  pinMode(pinoBotao, INPUT_PULLUP);  // Pull-up interno: solto = HIGH, pressionado = LOW
                                     // Internal pull-up: released = HIGH, pressed = LOW

  cancela.attach(pinoServo);         // Associa o servo ao pino | Attach servo to its pin
  cancela.write(0);                  // Cancela começa fechada (0°) | Gate starts closed (0°)

  Serial.begin(9600);                // Monitor Serial | Serial Monitor
  Serial.println("Sensor ultrassônico iniciado");
}

// ---------------------------------------------------------------------------
// Laço principal | Main loop
// ---------------------------------------------------------------------------
void loop() {
  setColor(0, 0, 255);  // Azul: em espera, sem veículo | Blue: idle, no vehicle

  // ===== MODO MANUAL | MANUAL MODE =========================================
  if (digitalRead(pinoBotao) == LOW) {
    Serial.println("ACIONAMENTO MANUAL DETECTADO! ABRINDO CANCELA");  // Imprime uma vez | Printed once
    moveCancela(90);       // Abre devagar | Opens slowly
    setColor(0, 255, 0);   // Verde: cancela aberta | Green: gate open

    // Espera o botão ser solto -> evita acionamentos repetidos (debounce lógico)
    // Wait for the button release -> prevents repeated triggering (logical debounce)
    while (digitalRead(pinoBotao) == LOW) {
    }

    // Ao soltar, só fecha se não houver veículo à frente
    // On release, close only if there is no vehicle in front
    if (!temVeiculo()) {
      moveCancela(0);
      setColor(0, 0, 255);
    }
  }

  // ===== MODO AUTOMÁTICO | AUTOMATIC MODE ==================================
  if (!temVeiculo()) {
    // Nenhum veículo dentro do limite | No vehicle within the limit
    Serial.print("Nenhum veículo detectado no limite definido de ");
    Serial.print(limite);
    Serial.println(" cm");
  } else {
    // Veículo detectado | Vehicle detected
    Serial.println("Veículo detectado! Abrindo cancela...");
    Serial.print("Distância medida: ");
    Serial.print(d);
    Serial.println(" cm");

    setColor(0, 255, 0);  // Verde | Green
    moveCancela(90);      // Abre devagar (se já aberta, não faz nada) | Opens slowly (no-op if already open)

    int  s = 0;                 // Segundos com a cancela aberta | Seconds with the gate open
    bool cancelaAberta = true;  // Mantém o laço enquanto deve ficar aberta | Keeps loop while gate must stay open

    while (cancelaAberta) {
      // Bipes acelerando: 1, 2, 3 ... até 7 por segundo
      // Accelerating beeps: 1, 2, 3 ... up to 7 per second
      int bipes = s + 1;
      if (bipes > 7) bipes = 7;
      int duracaoBipe = 1000 / (bipes * 2);  // Metade do período ligado, metade desligado | Half on, half off

      bool veiculoNoSegundo = false;  // Algum veículo visto neste segundo? | Any vehicle seen this second?

      // Toca o buzzer e confere o sensor a cada bipe
      // Plays the buzzer and checks the sensor on every beep
      for (int b = 0; b < bipes; b++) {
        tone(pinoBuzzer, 262);  // Nota C4 (262 Hz) | C4 note (262 Hz)
        delay(duracaoBipe);
        noTone(pinoBuzzer);
        delay(duracaoBipe);
        if (temVeiculo()) veiculoNoSegundo = true;  // Veículo ainda à frente | Vehicle still in front
      }
      s++;

      // Só encerra após 7 s, com o último segundo livre e o botão solto
      // Ends only after 7 s, with the last second clear and the button released
      if (s >= 7 && !veiculoNoSegundo && digitalRead(pinoBotao) == HIGH) {
        cancelaAberta = false;
      }
    }

    setColor(255, 0, 0);  // Vermelho: cancela fechada | Red: gate closed
    moveCancela(0);       // Fecha devagar | Closes slowly
    delay(1000);          // Mantém o vermelho visível por 1 s | Keeps red visible for 1 s
  }

  delay(100);  // Intervalo entre leituras | Delay between readings
}

// ---------------------------------------------------------------------------
// Move a cancela grau a grau até o destino (movimento suave)
// Moves the gate one degree at a time to the target (smooth motion)
// ---------------------------------------------------------------------------
void moveCancela(int destino) {
  while (posicao < destino) {  // Subindo | Going up
    posicao++;
    cancela.write(posicao);
    delay(25);
  }
  while (posicao > destino) {  // Descendo | Going down
    posicao--;
    cancela.write(posicao);
    delay(25);
  }
}

// ---------------------------------------------------------------------------
// Mede a distância em cm (retorna -1 se não houver eco)
// Measures distance in cm (returns -1 if no echo)
// ---------------------------------------------------------------------------
float medeDistancia() {
  digitalWrite(pinoTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(pinoTrig, HIGH);   // Pulso de 10 µs dispara a medição | 10 µs pulse triggers measurement
  delayMicroseconds(10);
  digitalWrite(pinoTrig, LOW);

  long tempo = pulseIn(pinoEcho, HIGH, 30000);  // Duração do eco, timeout 30 ms | Echo duration, 30 ms timeout
  if (tempo == 0) return -1;                    // Sem eco | No echo
  return tempo / 58.2;                          // µs -> cm (ida e volta | round trip)
}

// ---------------------------------------------------------------------------
// Indica se há veículo dentro do limite do potenciômetro
// Returns whether a vehicle is within the potentiometer limit
// ---------------------------------------------------------------------------
bool temVeiculo() {
  // Lê o potenciômetro a cada chamada: o limite pode mudar a qualquer momento
  // Reads the pot on every call: the limit can change at any time
  limite = map(analogRead(pinoPot), 0, 1023, 10, 50);
  d = medeDistancia();
  return (d >= 2 && d <= limite);  // Ignora leituras inválidas (< 2 cm) | Ignores invalid readings (< 2 cm)
}

// ---------------------------------------------------------------------------
// Define a cor do LED RGB (cátodo comum: 255 = aceso)
// Sets the RGB LED color (common cathode: 255 = on)
// ---------------------------------------------------------------------------
void setColor(int redValue, int greenValue, int blueValue) {
  analogWrite(vermelhoRGB, redValue);
  analogWrite(verdeRGB, greenValue);
  analogWrite(azulRGB, blueValue);
}
