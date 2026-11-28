#include <Arduino.h>
#include <DMD32.h>
#include "fonts/SystemFont5x7.h"
#include <ModbusMaster.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID     = "JENY";
const char* WIFI_PASSWORD = "12345678";
const char* THINGSBOARD_SERVER = "10.2.4.78";
const char* THINGSBOARD_TOKEN  = "sj7nq9ekeysvqt3x0wkz";
const char* MQTT_TELEMETRY_TOPIC = "v1/devices/me/telemetry";

#define THINGSBOARD_PORT 1884
#define DISPLAYS_ACROSS 2
#define DISPLAYS_DOWN   1
#define RS485_RX     16
#define RS485_TX     17
#define RS485_DE_RE   4

WiFiClient espClient;
PubSubClient mqttClient(espClient);
DMD dmd(DISPLAYS_ACROSS, DISPLAYS_DOWN);
ModbusMaster sensor;
hw_timer_t *timer = NULL;


// P10 REFRESH
void IRAM_ATTR triggerScan()
{
  dmd.scanDisplayBySPI();
}

void stopP10Timer()
{
  if (timer != NULL)
  {
    timerStop(timer);
  }
}

void startP10Timer()
{
  if (timer == NULL)
  {
    timer = timerBegin(40000);

    if (timer != NULL)
    {
      timerAttachInterrupt(timer, &triggerScan);
      timerAlarm(timer, 12, true, 0);

      Serial.println("P10 timer started");
    }
    else
    {
      Serial.println("P10 timer failed!");
    }
  }
  else
  {
    timerStart(timer);
  }
}

// Characters required:
// P M A Q I E R O
// 0 1 2 3 4 5 6 7 8 9


const char* getFontPattern(char c)
{
  switch (c)
  {
    case 'P':
      return
      "11110"
      "10001"
      "10001"
      "11110"
      "10000"
      "10000"
      "10000";

    case 'M':
      return
      "10001"
      "11011"
      "10101"
      "10101"
      "10001"
      "10001"
      "10001";

    case 'A':
      return
      "01110"
      "10001"
      "10001"
      "11111"
      "10001"
      "10001"
      "10001";

    case 'Q':
      return
      "01110"
      "10001"
      "10001"
      "10001"
      "10101"
      "10010"
      "01101";

    case 'I':
      return
      "11111"
      "00100"
      "00100"
      "00100"
      "00100"
      "00100"
      "11111";

    case 'E':
      return
      "11111"
      "10000"
      "10000"
      "11110"
      "10000"
      "10000"
      "11111";

    case 'R':
      return
      "11110"
      "10001"
      "10001"
      "11110"
      "10100"
      "10010"
      "10001";

    case 'O':
      return
      "01110"
      "10001"
      "10001"
      "10001"
      "10001"
      "10001"
      "01110";

    case '0':
      return
      "01110"
      "10001"
      "10011"
      "10101"
      "11001"
      "10001"
      "01110";

    case '1':
      return
      "00100"
      "01100"
      "00100"
      "00100"
      "00100"
      "00100"
      "01110";

    case '2':
      return
      "01110"
      "10001"
      "00001"
      "00010"
      "00100"
      "01000"
      "11111";

    case '3':
      return
      "11110"
      "00001"
      "00001"
      "01110"
      "00001"
      "00001"
      "11110";

    case '4':
      return
      "00010"
      "00110"
      "01010"
      "10010"
      "11111"
      "00010"
      "00010";

    case '5':
      return
      "11111"
      "10000"
      "10000"
      "11110"
      "00001"
      "00001"
      "11110";

    case '6':
      return
      "01110"
      "10000"
      "10000"
      "11110"
      "10001"
      "10001"
      "01110";

    case '7':
      return
      "11111"
      "00001"
      "00010"
      "00100"
      "01000"
      "01000"
      "01000";

    case '8':
      return
      "01110"
      "10001"
      "10001"
      "01110"
      "10001"
      "10001"
      "01110";

    case '9':
      return
      "01110"
      "10001"
      "10001"
      "01111"
      "00001"
      "00001"
      "01110";
    case 'U':
  return
  "10001"
  "10001"
  "10001"
  "10001"
  "10001"
  "10001"
  "01110";

case 'L':
  return
  "10000"
  "10000"
  "10000"
  "10000"
  "10000"
  "10000"
  "11111";

case 'T':
  return
  "11111"
  "00100"
  "00100"
  "00100"
  "00100"
  "00100"
  "00100";

case 'Y':
  return
  "10001"
  "10001"
  "01010"
  "00100"
  "00100"
  "00100"
  "00100";
  case 'S':
  return
  "01111"
  "10000"
  "10000"
  "01110"
  "00001"
  "00001"
  "11110";

case 'G':
  return
  "01110"
  "10001"
  "10000"
  "10111"
  "10001"
  "10001"
  "01110";

case 'D':
  return
  "11110"
  "10001"
  "10001"
  "10001"
  "10001"
  "10001"
  "11110";

case 'F':
  return
  "11111"
  "10000"
  "10000"
  "11110"
  "10000"
  "10000"
  "10000";

case 'V':
  return
  "10001"
  "10001"
  "10001"
  "10001"
  "10001"
  "01010"
  "00100";

case 'C':
  return
  "01111"
  "10000"
  "10000"
  "10000"
  "10000"
  "10000"
  "01111";
  case 'N':
  return
  "10001"
  "11001"
  "10101"
  "10011"
  "10001"
  "10001"
  "10001";
    default:
      return NULL;
  }
}

// DRAW ONE LARGE CHARACTER
int drawLargeChar(int x, int y, char c)
{
  // Decimal point
  if (c == '.')
  {
    dmd.writePixel(x + 1, y + 12, GRAPHICS_NORMAL, true);
    dmd.writePixel(x + 1, y + 13, GRAPHICS_NORMAL, true);

    return 3;
  }

  // Space
  if (c == ' ')
  {
    return 3;
  }

  const char* pattern = getFontPattern(c);

  if (pattern == NULL)
  {
    return 5;
  }

  // Original font is 5 x 7.
  // Each row is repeated twice vertically.
  for (int row = 0; row < 7; row++)
  {
    for (int col = 0; col < 5; col++)
    {
      if (pattern[row * 5 + col] == '1')
      {
        dmd.writePixel(
          x + col,
          y + row * 2,
          GRAPHICS_NORMAL,
          true
        );

        dmd.writePixel(
          x + col,
          y + row * 2 + 1,
          GRAPHICS_NORMAL,
          true
        );
      }
    }
  }

  return 5;
}


// DRAW LARGE TEXT
void drawLargeText(int x, int y, const char* text)
{
  while (*text)
  {
    x += drawLargeChar(x, y, *text);
    x += 1;       // character spacing
    text++;
  }
}



// WIFI CONNECTION
void connectWiFi()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    return;
  }

  Serial.println();
  Serial.println("Connecting to WiFi...");

  stopP10Timer();

  WiFi.mode(WIFI_STA);

  WiFi.disconnect(true);

  delay(1000);

  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );

  int attempts = 0;

  while (
    WiFi.status() != WL_CONNECTED &&
    attempts < 20
  )
  {
    delay(500);

    Serial.print(".");

    attempts++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println("WiFi connected!");

    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  }
  else
  {
    Serial.println("WiFi connection failed!");

    Serial.print("WiFi status = ");
    Serial.println(WiFi.status());
  }

  startP10Timer();
}


// THINGSBOARD CONNECTION
void connectThingsBoard()
{
  if (mqttClient.connected())
  {
    return;
  }

  if (WiFi.status() != WL_CONNECTED)
  {
    return;
  }

  Serial.println();
  Serial.println("Connecting to ThingsBoard...");

  String clientId = "ESP32_AIR_QUALITY";

  if (
    mqttClient.connect(
      clientId.c_str(),
      THINGSBOARD_TOKEN,
      ""
    )
  )
  {
    Serial.println("ThingsBoard connected!");
  }
  else
  {
    Serial.print(
      "ThingsBoard MQTT failed, state = "
    );

    Serial.println(
      mqttClient.state()
    );
  }
}


// SEND DATA TO THINGSBOARD
void sendTelemetry(
  uint16_t pm25,
  uint16_t pm10,
  uint16_t pm1,
  int aqi
)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println(
      "WiFi not connected - telemetry not sent"
    );

    return;
  }

  if (!mqttClient.connected())
  {
    connectThingsBoard();
  }

  if (!mqttClient.connected())
  {
    Serial.println(
      "ThingsBoard not connected - telemetry not sent"
    );

    return;
  }

  char payload[200];

  snprintf(
    payload,
    sizeof(payload),
    "{\"PM2_5\":%u,\"PM10\":%u,\"PM1_0\":%u,\"AQI\":%d}",
    pm25,
    pm10,
    pm1,
    aqi
  );

  Serial.println();
  Serial.println(
    "Sending telemetry to ThingsBoard:"
  );

  Serial.println(payload);

  bool success =
    mqttClient.publish(
      MQTT_TELEMETRY_TOPIC,
      payload
    );

  if (success)
  {
    Serial.println(
      "Telemetry sent successfully!"
    );
  }
  else
  {
    Serial.println(
      "Telemetry sending failed!"
    );
  }

  mqttClient.loop();
}


// RS485 TRANSMISSION
void preTransmission()
{
  digitalWrite(
    RS485_DE_RE,
    HIGH
  );

  delayMicroseconds(1000);
}


// RS485 RECEIVE
void postTransmission()
{
  Serial2.flush();

  delayMicroseconds(1000);

  digitalWrite(
    RS485_DE_RE,
    LOW
  );
}


// READ SENSOR
bool readSensor(uint16_t &pm25, uint16_t &pm10, uint16_t &pm1)
{
  // Stop P10 refresh temporarily
  if (timer != NULL)
  {
    timerStop(timer);
  }

  // Make sure MAX485 is in receive mode
  digitalWrite(RS485_DE_RE, LOW);

  // Clear old data
  while (Serial2.available())
  {
    Serial2.read();
  }

  delay(100);

  uint8_t result = sensor.readHoldingRegisters(0x0000, 3);

  // Make sure MAX485 returns to receive mode
  digitalWrite(RS485_DE_RE, LOW);

  if (timer != NULL)
  {
    timerStart(timer);
  }

  if (result == sensor.ku8MBSuccess)
  {
    pm25 = sensor.getResponseBuffer(0);
    pm10 = sensor.getResponseBuffer(1);
    pm1  = sensor.getResponseBuffer(2);

    return true;
  }

  Serial.print("Modbus Error: 0x");

  if (result < 0x10)
    Serial.print("0");

  Serial.println(result, HEX);

  return false;
}


// AQI CALCULATION
int calculateSubAQI(
  float concentration,
  float BLow,
  float BHigh,
  int ILow,
  int IHigh
)
{
  float aqi =
    ((float)(IHigh - ILow) /
     (BHigh - BLow)) *
    (concentration - BLow) +
    ILow;

  return round(aqi);
}


// PM2.5 AQI
int calculatePM25AQI(float pm25)
{
  if (pm25 <= 30)
  {
    return calculateSubAQI(
      pm25, 0, 30, 0, 50
    );
  }

  else if (pm25 <= 60)
  {
    return calculateSubAQI(
      pm25, 30, 60, 50, 100
    );
  }

  else if (pm25 <= 90)
  {
    return calculateSubAQI(
      pm25, 60, 90, 100, 200
    );
  }

  else if (pm25 <= 120)
  {
    return calculateSubAQI(
      pm25, 90, 120, 200, 300
    );
  }

  else if (pm25 <= 250)
  {
    return calculateSubAQI(
      pm25, 120, 250, 300, 400
    );
  }

  else
  {
    return 500;
  }
}


// PM10 AQI
int calculatePM10AQI(float pm10)
{
  if (pm10 <= 50)
  {
    return calculateSubAQI(
      pm10, 0, 50, 0, 50
    );
  }

  else if (pm10 <= 100)
  {
    return calculateSubAQI(
      pm10, 50, 100, 50, 100
    );
  }

  else if (pm10 <= 250)
  {
    return calculateSubAQI(
      pm10, 100, 250, 100, 200
    );
  }

  else if (pm10 <= 350)
  {
    return calculateSubAQI(
      pm10, 250, 350, 200, 300
    );
  }

  else if (pm10 <= 430)
  {
    return calculateSubAQI(
      pm10, 350, 430, 300, 400
    );
  }

  else
  {
    return 500;
  }
}


// FINAL AQI
int calculateAQI(
  uint16_t pm25,
  uint16_t pm10
)
{
  int pm25AQI =
    calculatePM25AQI(pm25);

  int pm10AQI =
    calculatePM10AQI(pm10);

  Serial.print(
    "PM2.5 AQI = "
  );

  Serial.println(pm25AQI);

  Serial.print(
    "PM10 AQI   = "
  );

  Serial.println(pm10AQI);

  if (pm25AQI > pm10AQI)
  {
    return pm25AQI;
  }

  return pm10AQI;
}


// AQI CATEGORY
const char* getAQICategory(int aqi)
{
  if (aqi <= 50)
  {
    return "   GOOD";
  }

 else if (aqi <= 100)
{
  return "   FAIR";
}

  else if (aqi <= 200)
  {
    return "MODERATE";
  }

  else if (aqi <= 300)
  {
    return "   POOR";
  }

  else if (aqi <= 400)
  {
    return "VERY POOR";
  }

  else
  {
    return "SEVERE";
  }
}


// DISPLAY PM2.5
void showPM25(uint16_t value)
{
  char text[10];

  dmd.clearScreen(true);

  // Left panel
  drawLargeText(
    2,
    1,
    "PM2.5"
  );

  sprintf(
    text,
    "%d",
    value
  );

  // Right panel
  drawLargeText(
    39,
    1,
    text
  );

  delay(5000);
}


// DISPLAY PM10
void showPM10(uint16_t value)
{
  char text[10];

  dmd.clearScreen(true);

  // Left panel
  drawLargeText(
    2,
    1,
    "PM10"
  );

  sprintf(
    text,
    "%d",
    value
  );

  // Right panel
  drawLargeText(
    39,
    1,
    text
  );

  delay(5000);
}


// DISPLAY PM1.0
void showPM1(uint16_t value)
{
  char text[10];

  dmd.clearScreen(true);

  // Left panel
  drawLargeText(
    2,
    1,
    "PM1.0"
  );

  sprintf(
    text,
    "%d",
    value
  );

  // Right panel
  drawLargeText(
    39,
    1,
    text
  );

  delay(5000);
}


// DISPLAY AQI
void showAQI(int aqi)
{
  char text[10];

  dmd.clearScreen(true);

  // LEFT PANEL
  drawLargeText(
    7,
    1,
    "AQI"
  );

  // RIGHT PANEL - LARGE AQI VALUE
  sprintf(
    text,
    "%d",
    aqi
  );

  drawLargeText(
    39,
    1,
    text
  );

  delay(5000);
}

// DISPLAY AQI CATEGORY - AIR QUALITY STYLE
// ONE LINE, LARGE NORMAL FONT


void showAQICategory(int aqi)
{
  dmd.clearScreen(true);

  const char* category = getAQICategory(aqi);

  drawLargeText(
    9,
    1,
    category
  );

  delay(5000);
}

// DISPLAY AIR QUALITY - LARGE FONT
void showAirQuality()
{
  dmd.clearScreen(true);

  drawLargeText(
    0,
    1,
    "AIR QUALITY"
  );

  delay(5000);
}

// SETUP
void setup()
{
  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println(
    "=============================="
  );

  Serial.println(
    "    AIR QUALITY MONITOR"
  );

  Serial.println(
    "=============================="
  );

  // ---------------------------------------------------
  // MAX485
  // ---------------------------------------------------

  pinMode(
    RS485_DE_RE,
    OUTPUT
  );

  digitalWrite(
    RS485_DE_RE,
    LOW
  );

  // ---------------------------------------------------
  // RS485
  // ---------------------------------------------------

  Serial2.begin(
    4800,
    SERIAL_8N1,
    RS485_RX,
    RS485_TX
  );

  // ---------------------------------------------------
  // MODBUS SENSOR
  // ---------------------------------------------------

  sensor.begin(
    1,
    Serial2
  );

  sensor.preTransmission(
    preTransmission
  );

  sensor.postTransmission(
    postTransmission
  );

  // ---------------------------------------------------
  // DISPLAY
  // ---------------------------------------------------

  dmd.clearScreen(true);

  Serial.println(
    "Display initialized"
  );

  Serial.println(
    "Custom large font initialized"
  );

  Serial.println(
    "Sensor initialized"
  );

  // ---------------------------------------------------
  // WIFI
  // ---------------------------------------------------

  connectWiFi();

  // ---------------------------------------------------
  // THINGSBOARD
  // ---------------------------------------------------

  mqttClient.setServer(
    THINGSBOARD_SERVER,
    THINGSBOARD_PORT
  );

  connectThingsBoard();

  // ---------------------------------------------------
  // START DISPLAY TIMER
  // ---------------------------------------------------

  startP10Timer();

  Serial.println(
    "System ready"
  );
}


// LOOP
void loop()
{
  static uint16_t pm25 = 0;
  static uint16_t pm10 = 0;
  static uint16_t pm1  = 0;

  static unsigned long lastWiFiAttempt = 0;

  if (WiFi.status() != WL_CONNECTED)
  {
    if (
      millis() - lastWiFiAttempt > 10000
    )
    {
      lastWiFiAttempt = millis();

      connectWiFi();
    }
  }

  if (
    WiFi.status() == WL_CONNECTED &&
    !mqttClient.connected()
  )
  {
    connectThingsBoard();
  }

  mqttClient.loop();

  bool success =
    readSensor(
      pm25,
      pm10,
      pm1
    );

 
  if (success)
  {
    Serial.println();

    Serial.println(
      "------------------------------"
    );

    Serial.print(
      "PM2.5 = "
    );

    Serial.println(pm25);

    Serial.print(
      "PM10  = "
    );

    Serial.println(pm10);

    Serial.print(
      "PM1.0 = "
    );

    Serial.println(pm1);

    int aqi =
      calculateAQI(
        pm25,
        pm10
      );

    Serial.print(
      "AQI = "
    );

    Serial.println(aqi);

    Serial.print(
      "CATEGORY = "
    );

    Serial.println(
      getAQICategory(aqi)
    );

    Serial.println(
      "------------------------------"
    );

    sendTelemetry(
      pm25,
      pm10,
      pm1,
      aqi
    );
  
    showAirQuality();
    showPM25(pm25);

    showPM10(pm10);

    showPM1(pm1);

    showAQI(aqi);
    
    showAQICategory(aqi);
  }

 
  else
  {
    Serial.println(
      "Sensor reading failed"
    );

    dmd.clearScreen(true);

    drawLargeText(
      10,
      1,
      "NO DATA"
    );

    delay(2000);
  }
}