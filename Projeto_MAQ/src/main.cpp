//Declarações de lib's necessárias para o funcionamento do código
#include <Arduino.h>
#include <LiquidCrystal.h>
#include <SPI.h>
#include <Stepper.h>
#include <Onewire.h>
#include <DallasTemperature.h>


// =============================== CONFIGURAÇÃO DOS PINOS ========================
// - Configuração do LCD
const int rs = 8, en = 9, d4 = 4, d5 = 5, d6 = 6, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// - Configuração do MOTOR DE PASSO
const int stepsPerRevolution = 2048;
Stepper stepper(stepsPerRevolution, 14, 16, 15, 17); // Driver utilizado ULN2003

// - Pinos utilizados pelo motor DC
const int potPin = A7;    // Pino central do potenciômetro
const int pwmPin = 44;    // Pino PWM em EN1
const int motorDC_A = A12; // Entrada A do motor DC
const int motorDC_B = A13; // Entrada B do motor DC

int leitura = analogRead(potPin);             // Lê valor do potenciômetro (0-1023)
int velocidade = map(leitura, 0, 1023, 0, 255); // Mapeia para PWM (0-255)


// - Pinos do LED RGB
const int redPin = A9;   // LED vermelho
const int greenPin = A10; // LED verde
const int bluePin = A11;  // LED azul

// - Sensor de Temperatura DS18B20
#define ONE_WIRE_BUS 31 // Pino de dados do sensor DS18B20
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors_temp(&oneWire);
float temperaturaAgua = 0.0;

// - Sensor Ultrassonico HC-SR04
const int trigPin = 22;
const int echoPin = 23;
long duracao;
float distancia_cm;

// =========== FUNÇÕES UTILIZADAS NO CÓDIGO ========

// - Inicializa o LCD e exibe uma mensagem de boas-vindas
void inicializar_lcd() {
  lcd.begin(16, 2);
  lcd.print("LCD Inicializado");
  lcd.setCursor(0, 1);
  lcd.print("Bem Vindo!");
  delay(2000);
  Serial.begin(9600);
  lcd.clear();
  lcd.print("Iniciando motor");
  delay(3000);
  lcd.clear();
  lcd.print("Motor pronto");
  lcd.clear();
  delay(1000);
}
// - Função para ler a temperatura do sensor DS18B20 e exibir no LCD
void mostrarTemperatura() {
  sensors_temp.requestTemperatures();
  temperaturaAgua = sensors_temp.getTempCByIndex(0);

  lcd.setCursor(0, 1);
  if (temperaturaAgua == DEVICE_DISCONNECTED_C) {
    lcd.print("Erro leitura     ");
  } else {
    lcd.print("Temp: ");
    lcd.print(temperaturaAgua);
    lcd.print((char)223); // símbolo de grau
    lcd.print("C   ");
  }
}

// - Função para medir a distância usando o sensor ultrassônico
float medirNivel() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duracao = pulseIn(echoPin, HIGH, 30000);
  if (duracao == 0) return -1;
  distancia_cm = duracao * 0.034 / 2;
  return distancia_cm;
}


// - Função para parar o motor DC
void pararMotorDC() {
  digitalWrite(motorDC_A, LOW);
  digitalWrite(motorDC_B, LOW);
  digitalWrite(redPin, HIGH);   // LED vermelho ligado
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
}

// - Funções dos botões

void select() {
  lcd.clear();
  lcd.print("Motor Parado");
  delay(1000);
  pararMotorDC();

}

void left() {
  lcd.clear();
  lcd.print("Motor A. Horario");
  delay(1000);

  digitalWrite(motorDC_A, LOW);
  digitalWrite(motorDC_B, HIGH);

  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, HIGH); // LED Azul ligado

}

void right() {
  lcd.clear();
  lcd.print("Motor");
  lcd.setCursor(0, 1);
  lcd.print("Sentido Horario");
  delay(1000);
  digitalWrite(motorDC_A, HIGH);
  digitalWrite(motorDC_B, LOW);

  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, LOW); // LED Verde ligado

}

void up() {
  lcd.clear();
  lcd.print("Abrindo Comporta");
  stepper.setSpeed(10);
  stepper.step(stepsPerRevolution / 4); // +90 graus

}

void down() {
  lcd.clear();
  lcd.print("Fechando Comporta");
  stepper.setSpeed(10);
  stepper.step(-stepsPerRevolution / 4); // -90 graus

}



// =========================== SETUP - Código de configuração, executado uma vez ao iniciar o Arduino =====-===================================
void setup() {
  inicializar_lcd();
  
  sensors_temp.begin(); // Inicia o barramento 1-Wire
  
  pinMode(A7, INPUT);
  pinMode(A8, OUTPUT);
  pinMode(motorDC_A, OUTPUT);
  pinMode(motorDC_B, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  pararMotorDC(); // Inicializa tudo desligado

  lcd.clear();
  lcd.print("Sistema Pronto");
  delay(2000);

}


//  ========================== LOOP - Código principal, para rodar em loop =================================
void loop() {
  float nivel = medirNivel();
  
  if (nivel > 0 && nivel < 10.0) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Nivel Alto");
    delay(2000);
    up();
    delay(4000);
    down();
    delay(2000);
  }
  int leitura = analogRead(A0);
  Serial.println(leitura);
  delay(100);

  if (leitura < 80) {
    right();
  }
  else if (leitura < 200) {
    up();
    }
  else if (leitura < 400) {
    down();
  }
  else if (leitura < 600) {
    left();
  }
  else if (leitura < 800) {
    select();
    pararMotorDC();
    lcd.setCursor(0, 0);
    lcd.print("Sistema Pronto");
    lcd.setCursor(0, 1);
    lcd.print("Motor Parado");
    delay(3000);
    lcd.clear();
  }
  else {
    lcd.clear();
    lcd.print("Monitoramento");
    mostrarTemperatura();
    delay(2000);
  }
}