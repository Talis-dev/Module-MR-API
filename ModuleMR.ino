#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <WiFiManager.h> 
#include <ArduinoOTA.h>


#define LED_WIFI     D5  // GPIO14
#define LED_API      D6  // GPIO12
#define LED_RELAY    D7  // GPIO13

#define PCF1_ADDR 0x3F
#define PCF2_ADDR 0x3E
#define PCF3_ADDR 0x3D
#define PCF4_ADDR 0x3C

byte pcf1_outputs = 0x00;
byte pcf2_outputs = 0x00;
byte pcf3_outputs = 0x00;
byte pcf4_outputs = 0x00;

ESP8266WebServer server(80);

void setup() {
  Wire.begin(); // SDA = D2, SCL = D1
  updateAllPCFs();  // envia 0x00 antes de WiFi/OTA
delay(50);
 Serial.begin(115200);

pinMode(LED_WIFI, OUTPUT);
pinMode(LED_API, OUTPUT);
pinMode(LED_RELAY, OUTPUT);

digitalWrite(LED_WIFI, LOW);
digitalWrite(LED_API, LOW);
digitalWrite(LED_RELAY, LOW);

  // ---------- WiFiManager ----------
  WiFiManager wm;
  wm.setConfigPortalTimeout(180);
  wm.setConnectTimeout(20);
  wm.setTimeout(180);
  // Loop de conexão com feedback visual
wm.setConnectTimeout(30);
bool res;

unsigned long lastBlink = 0;
bool ledState = false;

while (WiFi.status() != WL_CONNECTED) {
  if (millis() - lastBlink > 200) { // Pisca rápido enquanto sem WiFi
    ledState = !ledState;
    digitalWrite(LED_WIFI, ledState);
    lastBlink = millis();
  }
  res = wm.autoConnect("Module MR API");
  if (res) break;
}

digitalWrite(LED_WIFI, HIGH); // Conectado = LED aceso
 
// OTA Setup
ArduinoOTA.setHostname("ModuleMR");
ArduinoOTA.setPassword("admin"); 
ArduinoOTA.onStart([]() {
  Serial.println("OTA Iniciada");
  digitalWrite(LED_WIFI, LOW); 
});
ArduinoOTA.onEnd([]() {
  Serial.println("\nOTA Finalizada");
  digitalWrite(LED_WIFI, HIGH);
});
ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
  Serial.printf("Progresso: %u%%\r", (progress / (total / 100)));
});
ArduinoOTA.onError([](ota_error_t error) {
  Serial.printf("Erro OTA [%u]: ", error);
  if (error == OTA_AUTH_ERROR) Serial.println("Falha de autenticação");
  else if (error == OTA_BEGIN_ERROR) Serial.println("Erro ao iniciar");
  else if (error == OTA_CONNECT_ERROR) Serial.println("Erro de conexão");
  else if (error == OTA_RECEIVE_ERROR) Serial.println("Erro ao receber");
  else if (error == OTA_END_ERROR) Serial.println("Erro ao finalizar");
});

ArduinoOTA.begin();
Serial.println("OTA pronta. Atualize pela IDE agora.");

  // ---------- Inicializa PCFs ----------
  updateAllPCFs();

  Serial.println("IP local: " + WiFi.localIP().toString());

  // ---------- Rotas ----------
  server.on("/", handleRoot);

  server.on("/toggle", []() {
    if (server.hasArg("bit")) {
      int bit = server.arg("bit").toInt();
      handleToggle(bit);
    } else {
      server.send(400, "text/plain", "Parâmetro 'bit' ausente");
    }
  });

  // Nova API REST - set individual
  server.on("/set", []() {
    if (server.hasArg("bit") && server.hasArg("state")) {
      int bit = server.arg("bit").toInt();
      String state = server.arg("state");
      bool value = (state == "on") ? 1 : 0; // LOW = desligado

      if (bit >= 0 && bit <= 31) {
        setBit(bit, value);
        digitalWrite(LED_API, HIGH);
        delay(50);
        digitalWrite(LED_API, LOW);

        server.send(200, "text/plain", "OK");
      } else {
        digitalWrite(LED_API, HIGH);
        delay(50);
        digitalWrite(LED_API, LOW);
        server.send(400, "text/plain", "Bit inválido (0–31)");
      }
    } else {
      digitalWrite(LED_API, HIGH);
        delay(50);
        digitalWrite(LED_API, LOW);
      server.send(400, "text/plain", "Parâmetros ausentes (bit & state)");
    }
  });

  // Nova API REST - status JSON
  server.on("/status", []() {
    String json = "{";
    for (int i = 0; i < 32; i++) {
      json += "\"P" + String(i) + "\":" + String(readBit(i));
      if (i < 31) json += ",";
    }
    json += "}";
    digitalWrite(LED_API, HIGH);
        delay(50);
        digitalWrite(LED_API, LOW);
    server.send(200, "application/json", json);
  });

  // Healthcheck
  server.on("/ping", []() {
    digitalWrite(LED_API, HIGH);
        delay(50);
        digitalWrite(LED_API, LOW);
    server.send(200, "text/plain", "pong");
  });

  server.begin();
  Serial.println("Servidor iniciado.");
}

void loop() {
  server.handleClient();
  ArduinoOTA.handle();

}

// Função para alternar bit (toggle)
void handleToggle(int bit) {
  if (bit >= 0 && bit <= 31) {
    int bitIndex = bit % 8;
    bool newState;

digitalWrite(LED_RELAY, HIGH);
delay(30);
digitalWrite(LED_RELAY, LOW);


    if (bit < 8) {
      bitWrite(pcf1_outputs, bitIndex, !bitRead(pcf1_outputs, bitIndex));
      updatePCF(PCF1_ADDR, pcf1_outputs);
      newState = bitRead(pcf1_outputs, bitIndex);
    } else if (bit < 16) {
      bitWrite(pcf2_outputs, bitIndex, !bitRead(pcf2_outputs, bitIndex));
      updatePCF(PCF2_ADDR, pcf2_outputs);
      newState = bitRead(pcf2_outputs, bitIndex);
    } else if (bit < 24) {
      bitWrite(pcf3_outputs, bitIndex, !bitRead(pcf3_outputs, bitIndex));
      updatePCF(PCF3_ADDR, pcf3_outputs);
      newState = bitRead(pcf3_outputs, bitIndex);
    } else {
      bitWrite(pcf4_outputs, bitIndex, !bitRead(pcf4_outputs, bitIndex));
      updatePCF(PCF4_ADDR, pcf4_outputs);
      newState = bitRead(pcf4_outputs, bitIndex);
    }

    Serial.printf("Novo estado P%d = %s\n", bit, newState ? "ON (HIGH)" : "OFF (LOW)");
    digitalWrite(LED_API, HIGH);
        delay(50);
        digitalWrite(LED_API, LOW);
    server.send(200, "text/plain", "OK");
  } else {
    digitalWrite(LED_API, HIGH);
        delay(50);
        digitalWrite(LED_API, LOW);
    server.send(400, "text/plain", "Bit inválido (0–31)");
  }
}

// Função para setar bit com valor direto
void setBit(int bit, bool state) {
  int bitIndex = bit % 8;

digitalWrite(LED_RELAY, HIGH);
delay(30);
digitalWrite(LED_RELAY, LOW);

  if (bit < 8) {
    bitWrite(pcf1_outputs, bitIndex, state);
    updatePCF(PCF1_ADDR, pcf1_outputs);
  } else if (bit < 16) {
    bitWrite(pcf2_outputs, bitIndex, state);
    updatePCF(PCF2_ADDR, pcf2_outputs);
  } else if (bit < 24) {
    bitWrite(pcf3_outputs, bitIndex, state);
    updatePCF(PCF3_ADDR, pcf3_outputs);
  } else {
    bitWrite(pcf4_outputs, bitIndex, state);
    updatePCF(PCF4_ADDR, pcf4_outputs);
  }
}

// Função para ler o estado atual do bit
bool readBit(int bit) {
  int bitIndex = bit % 8;
  if (bit < 8) return bitRead(pcf1_outputs, bitIndex) ? 1 : 0;
  if (bit < 16) return bitRead(pcf2_outputs, bitIndex) ? 1 : 0;
  if (bit < 24) return bitRead(pcf3_outputs, bitIndex) ? 1 : 0;
  return bitRead(pcf4_outputs, bitIndex) ? 1 : 0;
}

// Atualiza PCFs
void updateAllPCFs() {
  updatePCF(PCF1_ADDR, pcf1_outputs);
  updatePCF(PCF2_ADDR, pcf2_outputs);
  updatePCF(PCF3_ADDR, pcf3_outputs);
  updatePCF(PCF4_ADDR, pcf4_outputs);
}

void updatePCF(byte address, byte data) {
  Wire.beginTransmission(address);
  Wire.write(data);
  Wire.endTransmission();
}

void handleRoot() {
  String html = R"rawliteral(
    <!DOCTYPE html>
    <html>
    <head>
      <meta charset="UTF-8">
      <title>Module Mult Relay (0–31)</title>
      <style>
        body {
          background: #111;
          color: #fff;
          font-family: sans-serif;
          text-align: center;
          padding: 20px;
        }
        .btn {
          margin: 8px;
          padding: 15px 25px;
          font-size: 18px;
          border: none;
          border-radius: 8px;
          background-color: #444;
          color: white;
          cursor: pointer;
          transition: 0.3s;
        }
        .btn:hover {
          background-color: #666;
        }
        .btn.on {
          background-color: #0f0;
          color: black;
        }
      </style>
    </head>
    <body>
      <h1>Controle de Saídas PCF8574 (P0–P31)</h1>
      <div id="buttons">%BUTTONS%</div>

 <script>
  function toggle(bit) {
    fetch("/toggle?bit=" + bit)
      .then(() => {
        const btn = document.getElementById("btn" + bit);
        btn.classList.toggle("on");
      });
  }

  // Ao carregar a página, busca os estados reais e atualiza visualmente
  window.onload = function() {
    fetch("/status")
      .then(response => response.json())
      .then(states => {
        for (let i = 0; i < 32; i++) {
          const btn = document.getElementById("btn" + i);
          if (states["P" + i] === 1) {
            btn.classList.add("on");
          } else {
            btn.classList.remove("on");
          }
        }
      });
  }
</script>

    </body>
    </html>
  )rawliteral";

  String buttons = "";
  for (int i = 0; i < 32; i++) {
    buttons += "<button id='btn" + String(i) + "' class='btn' onclick='toggle(" + String(i) + ")'>P" + String(i) + "</button>";
  }

  html.replace("%BUTTONS%", buttons);
  server.send(200, "text/html", html);
}

