# 🏭 Monitoramento Inteligente com IoT
### ESP32 + MQTT + Node-RED + MySQL + OpenWeather API

---

## 📋 Descrição do Projeto

Sistema de monitoramento inteligente.

O sistema monitora **temperatura**, **umidade** e **distância** através de sensores conectados a um ESP32, transmite os dados via protocolo MQTT, processa e exibe em um dashboard no Node-RED, armazena em banco de dados MySQL e integra dados climáticos externos via API OpenWeather.

---

## 🏗️ Arquitetura da Solução

```
[ESP32 + Sensores]
       |
       | MQTT (broker.hivemq.com)
       |
  [Node-RED]
   /    |    \
  /     |     \
[Dashboard] [MySQL DB] [API OpenWeather]
```

### Fluxo de dados

1. O **ESP32** lê os sensores DHT22 (temperatura e umidade) e HC-SR04 (distância)
2. Os dados são publicados via **MQTT** no broker público HiveMQ
3. O **Node-RED** recebe os dados, processa alertas e exibe no dashboard
4. Os dados são persistidos no **banco de dados MySQL**
5. A **API OpenWeather** fornece dados climáticos externos a cada 10 minutos

---

## 🛠️ Tecnologias Utilizadas

| Tecnologia | Versão | Uso |
|---|---|---|
| ESP32 | - | Microcontrolador principal |
| Arduino IDE | 2.x | Desenvolvimento do firmware |
| DHT22 | - | Sensor de temperatura e umidade |
| HC-SR04 | - | Sensor ultrassônico de distância |
| MQTT | - | Protocolo de comunicação IoT |
| HiveMQ | Public Broker | Broker MQTT |
| Node-RED | Latest | Processamento e dashboard |
| MySQL | 8.x | Banco de dados |
| XAMPP | 3.3.0 | Servidor MySQL local |
| OpenWeather API | 2.5 | Dados climáticos externos |
| Wokwi | - | Simulador ESP32 online |

---

## 📡 Tópicos MQTT

| Tópico | Sensor | Unidade |
|---|---|---|
| `maquina1/temperatura` | DHT22 | °C |
| `maquina1/umidade` | DHT22 | % |
| `maquina1/distancia` | HC-SR04 | cm |

---

## 🗄️ Banco de Dados

**Database:** `iot_monitoramento`

| Tabela | Descrição |
|---|---|
| `sensor_data` | Dados de temperatura, umidade e distância |
| `weather_data` | Dados climáticos da API OpenWeather |
| `alert_logs` | Registro de alertas críticos (temperatura > 50°C) |

---

## 📊 Dashboard

O dashboard no Node-RED (`http://localhost:1880/ui`) contém:

- **Gauge de Temperatura** — exibe temperatura em tempo real (0-100°C)
- **Gauge de Umidade** — exibe umidade em tempo real (0-100%)
- **Gauge de Distância** — exibe distância em tempo real (0-400cm)
- **Gráfico Histórico** — histórico de monitoramento da última hora
- **Clima Externo** — dados climáticos de São Paulo via OpenWeather
- **Alerta Visual** — notificação automática quando temperatura > 50°C

---

## ⚙️ Instruções de Execução

### Pré-requisitos

- XAMPP instalado (MySQL)
- Node-RED instalado (`npm install -g node-red`)
- Arduino IDE 2.x instalado
- Conta na OpenWeather API (gratuita)

---

### 1. Banco de Dados

Inicie o MySQL pelo XAMPP e execute:

```bash
"C:\xampp\mysql\bin\mysql.exe" -u root -p < database_schema_v2.sql
```

Verifique se o banco foi criado:

```bash
"C:\xampp\mysql\bin\mysql.exe" -u root -e "SHOW DATABASES;"
```

Baixe o: database_schema_v2.sql
Entre na pasta Download e rode esse comando:
```bash
"C:\xampp\mysql\bin\mysql.exe" -u root -p < database_schema_v2.sql
```
Pressione "Enter"

---

### 2. Node-RED

Instale as dependências necessárias:

```bash
npm install -g node-red
npm install -g node-red-dashboard
npm install -g node-red-node-mysql
```

Inicie o Node-RED:

```bash
node-red
```

Importe o fluxo em `http://localhost:1880`:
- Menu ☰ → Import → selecione `node_red_flow_v3_pro.json`

Configure o nó `⚙️ CONFIG: API KEY` com sua chave da OpenWeather.

Configure o nó MySQL com:
- Host: `127.0.0.1`
- Port: `3306`
- User: `root`
- Database: `iot_monitoramento`

Clique em **Deploy**.

---

### 3. Simulação (Wokwi)

Acesse [wokwi.com](https://wokwi.com) e crie um novo projeto ESP32.

Cole o código e o `diagram.json` nas abas correspondentes.

Instale as bibliotecas:
- `PubSubClient`
- `DHT sensor library`

Clique em **Play** para iniciar a simulação.

---

### 4. Teste sem Hardware (HiveMQ Web Client)

Acesse [hivemq.com/demos/websocket-client](https://www.hivemq.com/demos/websocket-client/) e publique mensagens nos tópicos para testar o dashboard:

```
maquina1/temperatura → 27.5
maquina1/umidade     → 55.0
maquina1/distancia   → 120.0
```

---

## 🔌 Diagrama de Conexões (Hardware)

| Pino DHT22 | Pino ESP32 |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 15 |
| GND | GND |

| Pino HC-SR04 | Pino ESP32 |
|---|---|
| VCC | VIN (5V) |
| TRIG | GPIO 5 |
| ECHO | GPIO 18 |
| GND | GND |

---

## 🚨 Sistema de Alertas

O sistema dispara alertas automáticos quando:
- **Temperatura > 50°C** → alerta visual no dashboard + registro em `alert_logs`

---

## 📁 Estrutura do Repositório

```
├── esp32_sensor_simulator.ino   # Código do ESP32
├── node_red_flow_v3_pro.json    # Fluxo do Node-RED
├── database_schema_v2.sql       # Script do banco de dados
├── diagram.json                 # Circuito Wokwi
└── README.md                    # Documentação
```

---

## 👤 Autor

**Pietro Abrahamian - RM561469**
**Pedro Benitez - RM561792**  
Link Vídeo: https://youtu.be/hq9eOGl0-_4
