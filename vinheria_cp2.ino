#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <RTClib.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);


#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);


RTC_DS1307 rtc;


// PINOS

// botões
#define BTN_TELA 3
#define BTN_UNIDADE 4
#define BTN_IDIOMA 5

// LEDs
#define LED_VERDE 8
#define LED_AMARELO 9
#define LED_VERMELHO 10


#define BUZZER 11

// LDR
#define LDR A0


int tela = 0;

// 0 = PT
// 1 = EN
int idioma = 0;

// 0 = Celsius
// 1 = Fahrenheit
int unidade = 0;

// sensores
float temperatura = 0;
float umidade = 0;

int valorLDR = 0;
int luz = 0;

// calibração automática LDR
int menorLuz = 1023;
int maiorLuz = 0;

// médias
float somaTemp = 0;
float somaUmid = 0;
float somaLuz = 0;

float mediaTemp = 0;
float mediaUmid = 0;
float mediaLuz = 0;

int contador = 0;

unsigned long ultimoTempo = 0;


bool buzzerAtivado = false;


void setup() {

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  dht.begin();

  rtc.begin();

  pinMode(BTN_TELA, INPUT_PULLUP);
  pinMode(BTN_UNIDADE, INPUT_PULLUP);
  pinMode(BTN_IDIOMA, INPUT_PULLUP);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  idioma = EEPROM.read(0);
  unidade = EEPROM.read(1);

  if (idioma > 1) idioma = 0;
  if (unidade > 1) unidade = 0;

  if (!rtc.isrunning()) {

    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  }

  animacaoInicial();
}

// LOOP

void loop() {

  lerSensores();

  calcularMedia();

  verificarAlertas();

  atualizarLCD();

  lerBotoes();

}


// ANIMAÇÃO INICIAL

void animacaoInicial() {

  lcd.clear();

  lcd.setCursor(2,0);
  lcd.print("VINHERIA");

  lcd.setCursor(3,1);
  lcd.print("AGNELLO");

  delay(2500);

  lcd.clear();

  if(idioma == 0) {

    lcd.setCursor(0,0);
    lcd.print("Bem-vindo!");

    lcd.setCursor(0,1);
    lcd.print("Monitorando");

  }
  else {

    lcd.setCursor(0,0);
    lcd.print("Welcome!");

    lcd.setCursor(0,1);
    lcd.print("Monitoring");

  }

  delay(2500);

  lcd.clear();

}

// LEITURA DOS SENSORES

void lerSensores() {

  temperatura = dht.readTemperature();

  umidade = dht.readHumidity();

  valorLDR = analogRead(LDR);


  // CALIBRAÇÃO AUTOMÁTICA


  if(valorLDR < menorLuz) {

    menorLuz = valorLDR;

  }

  if(valorLDR > maiorLuz) {

    maiorLuz = valorLDR;

  }


  if(maiorLuz == menorLuz) {

    maiorLuz++;

  }


  // MAP()


  luz = map(valorLDR, menorLuz, maiorLuz, 0, 100);

  luz = constrain(luz, 0, 100);

}


// MÉDIAS DE 10 SEGUNDOS

void calcularMedia() {

  if(millis() - ultimoTempo >= 1000) {

    ultimoTempo = millis();

    somaTemp += temperatura;
    somaUmid += umidade;
    somaLuz += luz;

    contador++;

    if(contador >= 10) {

      mediaTemp = somaTemp / contador;
      mediaUmid = somaUmid / contador;
      mediaLuz = somaLuz / contador;

      // reset
      somaTemp = 0;
      somaUmid = 0;
      somaLuz = 0;

      contador = 0;

      // monitor serial
      Serial.println("========== MEDIAS ==========");

      Serial.print("Temperatura: ");
      Serial.println(mediaTemp);

      Serial.print("Umidade: ");
      Serial.println(mediaUmid);

      Serial.print("Luminosidade: ");
      Serial.println(mediaLuz);

    }

  }

}

// ALERTAS LEDs + BUZZER

void verificarAlertas() {

  // LUZ OK

  if(mediaLuz <= 40) {

    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, LOW);

    noTone(BUZZER);

    buzzerAtivado = false;

  }


  // ALERTA

  else if(mediaLuz > 40 && mediaLuz <= 70) {

    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, HIGH);
    digitalWrite(LED_VERMELHO, LOW);

    if(!buzzerAtivado) {

      tone(BUZZER, 1000);

      delay(3000);

      noTone(BUZZER);

      buzzerAtivado = true;

    }

  }


  // CRÍTICO

  else {

    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, HIGH);

    tone(BUZZER, 1500);

    buzzerAtivado = false;

  }

}


// LCD
void atualizarLCD() {

  static unsigned long tempoLCD = 0;

  if(millis() - tempoLCD < 500) {

    return;

  }

  tempoLCD = millis();

  lcd.clear();


  // TELA 0

  if(tela == 0) {

    lcd.setCursor(0,0);

    if(idioma == 0) {

      lcd.print("Temp:");

    }
    else {

      lcd.print("Temp:");

    }

    float mostrarTemp = mediaTemp;

    // Fahrenheit
    if(unidade == 1) {

      mostrarTemp = (mediaTemp * 9.0 / 5.0) + 32.0;

    }

    lcd.print(mostrarTemp,1);

    if(unidade == 0) {

      lcd.print("C");

    }
    else {

      lcd.print("F");

    }

    lcd.setCursor(0,1);

    if(idioma == 0) {

      lcd.print("Umid:");

    }
    else {

      lcd.print("Hum:");

    }

    lcd.print(mediaUmid,0);
    lcd.print("%");

  }


  // TELA 1

  else if(tela == 1) {

    lcd.setCursor(0,0);

    if(idioma == 0) {

      lcd.print("Luz:");

    }
    else {

      lcd.print("Light:");

    }

    lcd.print(mediaLuz,0);
    lcd.print("%");

    // Estado da luminosidade
    lcd.setCursor(10,0);

    if(mediaLuz <= 40) {

      lcd.print("OK");

    }
    else if(mediaLuz <= 70) {

      lcd.print("AL");

    }
    else {

      lcd.print("CRT");

    }

    // RTC
    DateTime now = rtc.now();

    lcd.setCursor(0,1);

    if(now.hour() < 10) lcd.print("0");
    lcd.print(now.hour());

    lcd.print(":");

    if(now.minute() < 10) lcd.print("0");
    lcd.print(now.minute());

    lcd.print(":");

    if(now.second() < 10) lcd.print("0");
    lcd.print(now.second());

  }


  // TELA 2
  else if(tela == 2) {

    lcd.setCursor(0,0);

    if(idioma == 0) {

      lcd.print("Idioma:");

    }
    else {

      lcd.print("Language:");

    }

    if(idioma == 0) {

      lcd.print("PT");

    }
    else {

      lcd.print("EN");

    }

    lcd.setCursor(0,1);

    if(idioma == 0) {

      lcd.print("Unidade:");

    }
    else {

      lcd.print("Unit:");

    }

    if(unidade == 0) {

      lcd.print("C");

    }
    else {

      lcd.print("F");

    }

  }

}


// BOTÕES

void lerBotoes() {


  // BOTÃO TELA
  if(digitalRead(BTN_TELA) == LOW) {

    tela++;

    if(tela > 2) {

      tela = 0;

    }

    delay(300);

  }

  // BOTÃO UNIDADE
  if(digitalRead(BTN_UNIDADE) == LOW) {

    unidade++;

    if(unidade > 1) {

      unidade = 0;

    }

    EEPROM.write(1, unidade);

    delay(300);

  }

  // ===============================================
  // BOTÃO IDIOMA
  // ===============================================
  if(digitalRead(BTN_IDIOMA) == LOW) {

    idioma++;

    if(idioma > 1) {

      idioma = 0;

    }

    EEPROM.write(0, idioma);

    delay(300);

  }

}