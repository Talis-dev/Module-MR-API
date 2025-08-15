<<<<<<< HEAD
# 📦 Module-MR (Multi Relay)
> ESP8266-based Web-Controlled 32-Channel Relay Module

## ⚙️ Descrição

Este projeto transforma um **ESP8266** em um **servidor web local** para controle de **até 32 saídas digitais** usando 4 expansores **PCF8574**, permitindo acionar **relés ou cargas** remotamente por uma interface web simples, responsiva e funcional.

✅ Indicação visual por LED  
✅ Controle por botão físico, API REST ou interface web  
✅ Atualização de firmware **via OTA (Over-The-Air)**  
✅ Configuração Wi-Fi fácil via **WiFiManager**

---

## 🚀 Funcionalidades

- Webserver embutido com controle de P0 a P31
- Interface intuitiva com estado real das saídas
- API REST:
  - `GET /toggle?bit=0` → inverte o estado
  - `GET /set?bit=0&state=on|off` → força o estado
  - `GET /status` → retorna JSON com status de todos os bits
  - `GET /ping` → healthcheck
- LED indicadores:
  - Wi-Fi (conexão)
  - API (atividade)
  - Relé (comutação)
- **OTA (Over-the-Air)** para upload remoto via Arduino IDE
- Autoconfiguração de Wi-Fi via **WiFiManager** com portal local

---

## 🧰 Requisitos

- ESP8266 (NodeMCU, Wemos D1 Mini, etc.)
- 4x PCF8574 (endereços diferentes)
- 1x ULN2803 (para acionar relés)
- Relés de 12V (ou outro atuador)
- Fonte de alimentação externa (recom. com LM2596)
- Bibliotecas Arduino:
  - `ESP8266WiFi`
  - `ESP8266WebServer`
  - `Wire`
  - `WiFiManager` *(tzapu version)*
  - `ArduinoOTA`

---

## 🌐 Interface Web

![Preview da Interface](img/preview.png)

- Cada botão representa uma saída P0–P31
- Estado das saídas mantido mesmo após recarregar
- Visual intuitivo: Verde = Ligado (HIGH)

---

## 🧪 Como usar

### 1. Instale as bibliotecas necessárias

```bash
WiFiManager by tzapu  
ArduinoOTA  
ESP8266WebServer  
Wire  
```

### 2. Conecte o hardware conforme abaixo:

| ESP8266 | Função     | PCF/Relé         |
|---------|------------|------------------|
| D1 (GPIO5)  | SCL        | PCF8574s         |
| D2 (GPIO4)  | SDA        | PCF8574s         |
| D5 (GPIO14) | LED_WIFI   | Indicador Wi-Fi  |
| D6 (GPIO12) | LED_API    | Indicador API    |
| D7 (GPIO13) | LED_RELAY  | Indicador Rele   |

### 3. Compile e envie o código pela USB (primeira vez)

O módulo criará uma rede Wi-Fi chamada:

```
Module MR API
```

Acesse e configure sua rede local.

### 4. Atualizações futuras via OTA

Na IDE Arduino:
- Selecione a porta OTA (`module-mult-relay`)
- Envie normalmente (Sketch > Upload via rede)

---

## 📡 Endpoints da API

| Método | Endpoint         | Descrição                        |
|--------|------------------|----------------------------------|
| GET    | `/toggle?bit=5`  | Alterna o bit 5                  |
| GET    | `/set?bit=10&state=on` | Liga bit 10               |
| GET    | `/status`        | Retorna status JSON dos bits    |
| GET    | `/ping`          | Healthcheck simples              |

---

## 📁 Estrutura dos arquivos

```
📦 Module-MR
 ┣ 📄 ModuleMR.ino
 ┣ 📄 README.md
 ┗ 📁 img/
     ┗ preview.png (print da interface web)
```

---

## 🛡️ Licença

Este projeto está licenciado sob a **MIT License**.

---

## 🔖 Tags 

`esp8266`, `pcf8574`, `relay`, `iot`, `webserver`, `home-automation`, `wifi`, `ota`, `wifimanager`, `uln2803`
=======
# Module-MR-API
Este projeto transforma um ESP8266 em um servidor web local para controle de até 32 saídas digitais usando 4 expansores PCF8574, permitindo acionar relés ou cargas remotamente por uma interface web simples, responsiva e funcional.
>>>>>>> 41fb56d4edc87c4b1519d88954ed5eb6b254267f
