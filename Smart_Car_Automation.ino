/***************************************************************************
 * Project   : Smart Car Automation
 * Author    : Narala Heshma Sree
 * Platform  : ESP32 Development Board
 * IDE       : Arduino IDE
 * Language  : Embedded C++
 *
 * Description:
 * IoT-based Smart Car Body Control Module using ESP32 and Blynk IoT.
 *
 * Features:
 *  - Individual Power Window Control
 *  - Group Window UP/DOWN
 *  - Child Lock
 *  - Engine Start / Stop
 *  - Automatic Door Lock / Unlock
 *  - AC Control
 *  - Cabin Light Control
 *  - Horn & Hazard Control
 *  - Battery Voltage Monitoring
 *  - Cabin Temperature Monitoring
 *  - Engine Temperature Monitoring
 *  - Rain Detection (Framework)
 *  - Door Status Monitoring (Framework)
 *  - Wi-Fi Auto Reconnection
 *  - Wi-Fi Signal Strength Monitoring
 *
 * Note:
 * This project is developed as an educational prototype to demonstrate
 * automotive Body Control Module (BCM) concepts using ESP32 and IoT.
 ***************************************************************************/

//==========================================================================//
//                           BLYNK CONFIGURATION
//==========================================================================//

#define BLYNK_TEMPLATE_ID     "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME   "Smart Car Automation"
#define BLYNK_AUTH_TOKEN      "YOUR_BLYNK_AUTH_TOKEN"

//==========================================================================//
//                               LIBRARIES
//==========================================================================//

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Uncomment when DS18B20 sensors are connected
// #include <OneWire.h>
// #include <DallasTemperature.h>

//==========================================================================//
//                           Wi-Fi CONFIGURATION
//==========================================================================//

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

//==========================================================================//
//                              BLYNK TIMER
//==========================================================================//

BlynkTimer timer;

//==========================================================================//
//                         WINDOW CONTROL STATUS
//==========================================================================//

bool flWindowBusy = false;
bool frWindowBusy = false;
bool rlWindowBusy = false;
bool rrWindowBusy = false;

//==========================================================================//
//                         VEHICLE STATUS FLAGS
//==========================================================================//

bool engineRunning = false;
bool carLocked     = false;
bool childLock     = false;

//==========================================================================//
//                       BATTERY MONITORING
//==========================================================================//

const int batteryPin = 34;

int   adcValue        = 0;
float adcVoltage      = 0.0f;
float batteryVoltage  = 0.0f;

bool lowBattery = false;

//==========================================================================//
//                     CABIN TEMPERATURE MONITORING
//==========================================================================//

float cabinTemperature = 0.0f;

bool highCabinTemp = false;

//==========================================================================//
//                    ENGINE TEMPERATURE MONITORING
//==========================================================================//

float engineTemperature = 0.0f;

bool engineOverHeat = false;

//==========================================================================//
//                        RAIN SENSOR STATUS
//==========================================================================//

bool rainDetected = false;

// Hardware integration pending

//==========================================================================//
//                         DOOR STATUS MONITORING
//==========================================================================//

bool driverDoor     = false;
bool passengerDoor  = false;
bool rearLeftDoor   = false;
bool rearRightDoor  = false;

// Hardware integration pending

//==========================================================================//
//                          LIGHTING STATUS
//==========================================================================//

bool headlightsON  = false;
bool parkingLights = false;
//==========================================================================//
//                  FRONT LEFT WINDOW CONTROL
//==========================================================================//

void stopFLUp()
{
    relayOFF(0);
    Blynk.virtualWrite(V0, 0);

    flWindowBusy = false;
}

void stopFLDown()
{
    relayOFF(1);
    Blynk.virtualWrite(V1, 0);

    flWindowBusy = false;
}

//==========================================================================//
//                 FRONT RIGHT WINDOW CONTROL
//==========================================================================//

void stopFRUp()
{
    relayOFF(2);
    Blynk.virtualWrite(V2, 0);

    frWindowBusy = false;
}

void stopFRDown()
{
    relayOFF(3);
    Blynk.virtualWrite(V3, 0);

    frWindowBusy = false;
}

//==========================================================================//
//                  REAR LEFT WINDOW CONTROL
//==========================================================================//

void stopRLUp()
{
    relayOFF(4);
    Blynk.virtualWrite(V4, 0);

    rlWindowBusy = false;
}

void stopRLDown()
{
    relayOFF(5);
    Blynk.virtualWrite(V5, 0);

    rlWindowBusy = false;
}

//==========================================================================//
//                 REAR RIGHT WINDOW CONTROL
//==========================================================================//

void stopRRUp()
{
    relayOFF(6);
    Blynk.virtualWrite(V6, 0);

    rrWindowBusy = false;
}

void stopRRDown()
{
    relayOFF(7);
    Blynk.virtualWrite(V7, 0);

    rrWindowBusy = false;
}
//==========================================================================//
//                      ENGINE CONTROL FUNCTIONS
//==========================================================================//

void stopEngineStart()
{
    relayOFF(8);
    Blynk.virtualWrite(V8, 0);
}

void stopEngineStop()
{
    relayOFF(9);
    Blynk.virtualWrite(V9, 0);
}

//==========================================================================//
//                      CENTRAL LOCK FUNCTIONS
//==========================================================================//

void stopLock()
{
    relayOFF(12);
    Blynk.virtualWrite(V12, 0);
}

void stopUnlock()
{
    relayOFF(13);
    Blynk.virtualWrite(V13, 0);
}

//==========================================================================//
//                        HORN CONTROL FUNCTION
//==========================================================================//

void stopHorn()
{
    relayOFF(14);
    Blynk.virtualWrite(V14, 0);
}
//==========================================================================//
//                         RELAY PIN CONFIGURATION
//==========================================================================//

const int relayPin[16] =
{
    23, 22, 21, 19,
    18,  5, 17, 16,
     4, 32, 14, 15,
    25, 26, 27, 33
};

//==========================================================================//
//                         RELAY FUNCTION NAMES
//==========================================================================//

const char *relayName[16] =
{
    "FL Window UP",
    "FL Window DOWN",
    "FR Window UP",
    "FR Window DOWN",
    "RL Window UP",
    "RL Window DOWN",
    "RR Window UP",
    "RR Window DOWN",
    "Engine START",
    "Engine STOP",
    "AC",
    "Cabin Light",
    "Central Lock",
    "Central Unlock",
    "Horn",
    "Hazard"
};

//==========================================================================//
//                          RELAY CONTROL FUNCTIONS
//==========================================================================//

// Activate Relay (Active LOW)

void relayON(byte relay)
{
    digitalWrite(relayPin[relay], LOW);

    Serial.print(relayName[relay]);
    Serial.println(" ON");
}

// Deactivate Relay (Active LOW)

void relayOFF(byte relay)
{
    digitalWrite(relayPin[relay], HIGH);

    Serial.print(relayName[relay]);
    Serial.println(" OFF");
}

//==========================================================================//
//                         EMERGENCY STOP FUNCTION
//==========================================================================//

void emergencyStop()
{
    // Stop all Power Windows

    for (int relay = 0; relay <= 7; relay++)
    {
        relayOFF(relay);
    }

    // Turn OFF Remaining Loads

    relayOFF(10);      // AC
    relayOFF(11);      // Cabin Light
    relayOFF(14);      // Horn
    relayOFF(15);      // Hazard

    // Reset Window Status

    flWindowBusy = false;
    frWindowBusy = false;
    rlWindowBusy = false;
    rrWindowBusy = false;

    // Reset Dashboard Buttons

    for (int pin = 0; pin <= 15; pin++)
    {
        Blynk.virtualWrite(pin, 0);
    }

    Blynk.virtualWrite(V20, 0);      // Engine Running
    Blynk.virtualWrite(V21, 0);      // Car Locked
    Blynk.virtualWrite(V22, 0);      // Child Lock
    Blynk.virtualWrite(V23, 0);      // AC
    Blynk.virtualWrite(V24, 0);      // Cabin Light

    Serial.println();
    Serial.println("====================================");
    Serial.println("        EMERGENCY STOP ACTIVE");
    Serial.println("====================================");
}
//==========================================================================//
//                     GROUP WINDOW UP FUNCTIONS
//==========================================================================//

void allWindowsUP1()
{
    relayON(0);
    timer.setTimeout(3000, stopFLUp);
}

void allWindowsUP2()
{
    relayON(2);
    timer.setTimeout(3000, stopFRUp);
}

void allWindowsUP3()
{
    if (childLock)
    {
        Serial.println("Rear Left Window Blocked (Child Lock)");
        return;
    }

    relayON(4);
    timer.setTimeout(3000, stopRLUp);
}

void allWindowsUP4()
{
    if (childLock)
    {
        Serial.println("Rear Right Window Blocked (Child Lock)");
        return;
    }

    relayON(6);
    timer.setTimeout(3000, stopRRUp);
}

//==========================================================================//
//                    GROUP WINDOW DOWN FUNCTIONS
//==========================================================================//

void allWindowsDOWN1()
{
    relayON(1);
    timer.setTimeout(3000, stopFLDown);
}

void allWindowsDOWN2()
{
    relayON(3);
    timer.setTimeout(3000, stopFRDown);
}

void allWindowsDOWN3()
{
    if (childLock)
    {
        Serial.println("Rear Left Window Blocked (Child Lock)");
        return;
    }

    relayON(5);
    timer.setTimeout(3000, stopRLDown);
}

void allWindowsDOWN4()
{
    if (childLock)
    {
        Serial.println("Rear Right Window Blocked (Child Lock)");
        return;
    }

    relayON(7);
    timer.setTimeout(3000, stopRRDown);
}

//==========================================================================//
//                    AUTOMATIC CENTRAL LOCK FUNCTION
//==========================================================================//

void autoLockCar()
{
    if (!carLocked)
    {
        carLocked = true;

        relayON(12);

        Serial.println("AUTO LOCK ACTIVATED");

        Blynk.virtualWrite(V21, 255);

        timer.setTimeout(800, stopLock);
    }
}
//==========================================================================//
//                     WELCOME LIGHT CONTROL
//==========================================================================//

void welcomeLightOff()
{
    relayOFF(11);

    Blynk.virtualWrite(V11, 0);
    Blynk.virtualWrite(V24, 0);

    Serial.println("Welcome Light OFF");
}

//==========================================================================//
//                    RELAY INITIALIZATION
//==========================================================================//

void initializeRelays()
{
    // Configure all relay pins as OUTPUT
    // Active LOW relay module:
    // HIGH = OFF
    // LOW  = ON

    for (uint8_t i = 0; i < 16; i++)
    {
        pinMode(relayPin[i], OUTPUT);
        digitalWrite(relayPin[i], HIGH);
    }

    Serial.println();
    Serial.println("==========================================");
    Serial.println("     SMART CAR AUTOMATION SYSTEM");
    Serial.println("==========================================");
    Serial.println("ESP32 Initialized Successfully");
    Serial.println("16 Relay Channels Ready");
    Serial.println("System Ready...");
    Serial.println("==========================================");
}
//==========================================================================//
//                      BLYNK CONNECTION CALLBACK
//==========================================================================//

BLYNK_CONNECTED()
{
    Serial.println();
    Serial.println("==========================================");
    Serial.println("         BLYNK CLOUD CONNECTED");
    Serial.println("==========================================");

    // Synchronize all Blynk widgets with the ESP32
    Blynk.syncAll();

    //======================================================================//
    //                      VEHICLE STATUS INDICATORS
    //======================================================================//

    Blynk.virtualWrite(V20, engineRunning ? 255 : 0);
    Blynk.virtualWrite(V21, carLocked     ? 255 : 0);
    Blynk.virtualWrite(V22, childLock     ? 255 : 0);

    //======================================================================//
    //                    AC & CABIN LIGHT STATUS
    //======================================================================//

    Blynk.virtualWrite(V23, digitalRead(relayPin[10]) == LOW ? 255 : 0);
    Blynk.virtualWrite(V24, digitalRead(relayPin[11]) == LOW ? 255 : 0);

    //======================================================================//
    //                        Wi-Fi CONNECTION STATUS
    //======================================================================//

    Blynk.virtualWrite(V26, 255);

    //======================================================================//
    //                       BATTERY MONITORING
    //======================================================================//

    Blynk.virtualWrite(V27, batteryVoltage);
    Blynk.virtualWrite(V28, lowBattery ? 255 : 0);

    if (batteryVoltage >= 12.4f)
    {
        Blynk.virtualWrite(V29, "Battery Excellent");
    }
    else if (batteryVoltage >= 12.0f)
    {
        Blynk.virtualWrite(V29, "Battery Good");
    }
    else if (batteryVoltage >= 11.8f)
    {
        Blynk.virtualWrite(V29, "Battery Low");
    }
    else
    {
        Blynk.virtualWrite(V29, "Battery Critical");
    }

    //======================================================================//
    //                    CABIN TEMPERATURE MONITORING
    //======================================================================//

    Blynk.virtualWrite(V30, cabinTemperature);
    Blynk.virtualWrite(V31, highCabinTemp ? 255 : 0);

    //======================================================================//
    //                   ENGINE TEMPERATURE MONITORING
    //======================================================================//

    Blynk.virtualWrite(V32, engineTemperature);
    Blynk.virtualWrite(V33, engineOverHeat ? 255 : 0);

    //======================================================================//
    //                        RAIN SENSOR STATUS
    //======================================================================//

    Blynk.virtualWrite(V34, rainDetected ? 255 : 0);

    //======================================================================//
    //                        DOOR STATUS
    //======================================================================//

    Blynk.virtualWrite(V35, driverDoor     ? 255 : 0);
    Blynk.virtualWrite(V36, passengerDoor  ? 255 : 0);
    Blynk.virtualWrite(V37, rearLeftDoor   ? 255 : 0);
    Blynk.virtualWrite(V38, rearRightDoor  ? 255 : 0);

    //======================================================================//
    //                    LIGHTING STATUS
    //======================================================================//

    Blynk.virtualWrite(V39, headlightsON  ? 255 : 0);
    Blynk.virtualWrite(V40, parkingLights ? 255 : 0);

    Serial.println("Dashboard Synchronization Completed");
    Serial.println("==========================================");
}
//==========================================================================//
//                     BATTERY MONITORING FUNCTION
//==========================================================================//

void readBattery()
{
    // Read ADC Value

    adcValue = analogRead(batteryPin);

    // Convert ADC Value to Voltage

    adcVoltage = (adcValue * 3.3f) / 4095.0f;

    // Voltage Divider Ratio
    // R1 = 100kΩ
    // R2 = 33kΩ
    // Divider Ratio = 4.03

    batteryVoltage = adcVoltage * 4.03f;

    //======================================================================//
    //                       SERIAL MONITOR OUTPUT
    //======================================================================//

    Serial.println();
    Serial.println("==========================================");
    Serial.println("          BATTERY MONITORING");
    Serial.println("==========================================");

    Serial.print("ADC Value          : ");
    Serial.println(adcValue);

    Serial.print("ADC Voltage        : ");
    Serial.print(adcVoltage, 2);
    Serial.println(" V");

    Serial.print("Battery Voltage    : ");
    Serial.print(batteryVoltage, 2);
    Serial.println(" V");

    //======================================================================//
    //                       BLYNK DASHBOARD
    //======================================================================//

    Blynk.virtualWrite(V27, batteryVoltage);

    //======================================================================//
    //                     BATTERY HEALTH STATUS
    //======================================================================//

    if (batteryVoltage >= 12.4f)
    {
        Blynk.virtualWrite(V29, "Battery Excellent");
    }
    else if (batteryVoltage >= 12.0f)
    {
        Blynk.virtualWrite(V29, "Battery Good");
    }
    else if (batteryVoltage >= 11.8f)
    {
        Blynk.virtualWrite(V29, "Battery Low");
    }
    else
    {
        Blynk.virtualWrite(V29, "Battery Critical");
    }

    //======================================================================//
    //                     LOW BATTERY DETECTION
    //======================================================================//

    if (batteryVoltage < 11.8f)
    {
        if (!lowBattery)
        {
            lowBattery = true;

            Serial.println("WARNING : LOW BATTERY");

            Blynk.virtualWrite(V28, 255);
        }
    }
    else
    {
        if (lowBattery)
        {
            lowBattery = false;

            Serial.println("Battery Status : NORMAL");

            Blynk.virtualWrite(V28, 0);
        }
    }

    Serial.println("==========================================");
}
//==========================================================================//
//                 CABIN TEMPERATURE MONITORING
//==========================================================================//

void simulateCabinTemperature()
{
    // Simulated Cabin Temperature
    // Replace with actual sensor reading (e.g., DS18B20) during hardware integration.

    cabinTemperature = 28.5f;

    //======================================================================//
    //                       BLYNK DASHBOARD
    //======================================================================//

    Blynk.virtualWrite(V30, cabinTemperature);

    //======================================================================//
    //                  HIGH TEMPERATURE DETECTION
    //======================================================================//

    if (cabinTemperature >= 40.0f)
    {
        if (!highCabinTemp)
        {
            highCabinTemp = true;

            Serial.println("WARNING : HIGH CABIN TEMPERATURE");

            Blynk.virtualWrite(V31, 255);
        }
    }
    else
    {
        if (highCabinTemp)
        {
            highCabinTemp = false;

            Serial.println("Cabin Temperature : NORMAL");

            Blynk.virtualWrite(V31, 0);
        }
    }

    //======================================================================//
    //                      SERIAL MONITOR OUTPUT
    //======================================================================//

    Serial.print("Cabin Temperature : ");
    Serial.print(cabinTemperature, 1);
    Serial.println(" °C");
}
//==========================================================================//
//                 ENGINE TEMPERATURE MONITORING
//==========================================================================//

void simulateEngineTemperature()
{
    // Simulated Engine Temperature
    // Replace with actual sensor reading during hardware integration.

    engineTemperature = 82.5f;

    //======================================================================//
    //                       BLYNK DASHBOARD
    //======================================================================//

    Blynk.virtualWrite(V32, engineTemperature);

    //======================================================================//
    //                    ENGINE OVERHEAT DETECTION
    //======================================================================//

    if (engineTemperature >= 95.0f)
    {
        if (!engineOverHeat)
        {
            engineOverHeat = true;

            Serial.println("WARNING : ENGINE OVERHEAT");

            // Activate Hazard (Prototype Demonstration)

            relayON(15);
            Blynk.virtualWrite(V15, 255);

            Serial.println("Hazard Activated");

            Blynk.virtualWrite(V33, 255);

            relayOFF(15);
            Blynk.virtualWrite(V15, 0);
        }
    }
    else
    {
        if (engineOverHeat)
        {
            engineOverHeat = false;

            Serial.println("Engine Temperature : NORMAL");

            Blynk.virtualWrite(V33, 0);
        }
    }

    //======================================================================//
    //                      SERIAL MONITOR OUTPUT
    //======================================================================//

    Serial.print("Engine Temperature : ");
    Serial.print(engineTemperature, 1);
    Serial.println(" °C");
}
//==========================================================================//
//                      RAIN SENSOR MONITORING
//==========================================================================//

void simulateRainSensor()
{
    // Simulated Sensor Values
    // Replace with actual rain sensor input during hardware integration.

    rainDetected = true;
    headlightsON = true;

    Blynk.virtualWrite(V39, 255);

    Serial.println("Headlights ON");

    if (rainDetected)
    {
        Serial.println("Rain Detected");
        Serial.println("Closing All Windows...");

        Blynk.virtualWrite(V34, 255);

        // Close all windows sequentially

        timer.setTimeout(0,    allWindowsUP1);
        timer.setTimeout(3200, allWindowsUP2);
        timer.setTimeout(6400, allWindowsUP3);
        timer.setTimeout(9600, allWindowsUP4);
    }
    else
    {
        Serial.println("No Rain");

        Blynk.virtualWrite(V34, 0);
    }
}

//==========================================================================//
//                       DOOR STATUS MONITORING
//==========================================================================//

void simulateDoorStatus()
{
    // Simulated Door Status
    // Replace with actual door switch inputs.

    driverDoor    = true;
    passengerDoor = false;
    rearLeftDoor  = false;
    rearRightDoor = false;

    Blynk.virtualWrite(V35, driverDoor    ? 255 : 0);
    Blynk.virtualWrite(V36, passengerDoor ? 255 : 0);
    Blynk.virtualWrite(V37, rearLeftDoor  ? 255 : 0);
    Blynk.virtualWrite(V38, rearRightDoor ? 255 : 0);

    if (driverDoor)
    {
        Serial.println("Driver Door Open");

        if (engineRunning)
        {
            relayON(11);

            Blynk.virtualWrite(V11, 255);
            Blynk.virtualWrite(V24, 255);

            Serial.println("Cabin Light ON");
        }
    }

    if (passengerDoor)
    {
        Serial.println("Front Passenger Door Open");
    }

    if (rearLeftDoor)
    {
        Serial.println("Rear Left Door Open");
    }

    if (rearRightDoor)
    {
        Serial.println("Rear Right Door Open");
    }
}
//==========================================================================//
//                    HEADLIGHT STATUS MONITORING
//==========================================================================//

void simulateHeadlights()
{
    // Simulated Headlight Status
    // Replace with actual headlight switch input during hardware integration.

    headlightsON = true;

    if (headlightsON)
    {
        Blynk.virtualWrite(V39, 255);

        Serial.println("Headlights ON");
    }
    else
    {
        Blynk.virtualWrite(V39, 0);

        Serial.println("Headlights OFF");
    }
}

//==========================================================================//
//                    PARKING LIGHT STATUS MONITORING
//==========================================================================//

void simulateParkingLights()
{
    // Simulated Parking Light Status
    // Replace with actual parking light switch input during hardware integration.

    parkingLights = true;

    if (parkingLights)
    {
        Blynk.virtualWrite(V40, 255);

        Serial.println("Parking Lights ON");
    }
    else
    {
        Blynk.virtualWrite(V40, 0);

        Serial.println("Parking Lights OFF");
    }
}
//==========================================================================//
//                     Wi-Fi CONNECTION MANAGER
//==========================================================================//

void checkWiFi()
{
    //======================================================================//
    //                    CHECK Wi-Fi CONNECTION
    //======================================================================//

    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("Wi-Fi Connection Lost");
        Serial.println("Attempting Reconnection...");

        Blynk.virtualWrite(V26, 0);

        WiFi.disconnect();
        WiFi.begin(ssid, pass);

        unsigned long startTime = millis();

        while ((WiFi.status() != WL_CONNECTED) &&
               (millis() - startTime < 10000))
        {
            delay(500);
            Serial.print(".");
        }

        if (WiFi.status() == WL_CONNECTED)
        {
            Serial.println();
            Serial.println("Wi-Fi Reconnected Successfully");

            Blynk.virtualWrite(V26, 255);
        }
        else
        {
            Serial.println();
            Serial.println("Wi-Fi Reconnection Failed");
        }
    }

    //======================================================================//
    //                     CHECK BLYNK CONNECTION
    //======================================================================//

    if (WiFi.status() == WL_CONNECTED)
    {
        if (!Blynk.connected())
        {
            Serial.println("Connecting to Blynk Cloud...");

            if (Blynk.connect(5000))
            {
                Serial.println("Blynk Connected");

                Blynk.virtualWrite(V26, 255);
            }
            else
            {
                Serial.println("Blynk Connection Failed");
            }
        }
    }
}

//==========================================================================//
//                    Wi-Fi SIGNAL STRENGTH MONITORING
//==========================================================================//

void wifiSignalStrength()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        int rssi = WiFi.RSSI();

        // RSSI Gauge

        Blynk.virtualWrite(V41, rssi);

        // Signal Quality

        if (rssi >= -50)
        {
            Blynk.virtualWrite(V42, "Excellent");
        }
        else if (rssi >= -60)
        {
            Blynk.virtualWrite(V42, "Very Good");
        }
        else if (rssi >= -70)
        {
            Blynk.virtualWrite(V42, "Good");
        }
        else if (rssi >= -80)
        {
            Blynk.virtualWrite(V42, "Weak");
        }
        else
        {
            Blynk.virtualWrite(V42, "Very Weak");
        }

        Serial.print("Wi-Fi Signal Strength : ");
        Serial.print(rssi);
        Serial.println(" dBm");
    }
}
//==========================================================================//
//                           SYSTEM INITIALIZATION
//==========================================================================//

void setup()
{
    //======================================================================//
    //                    SERIAL COMMUNICATION
    //======================================================================//

    Serial.begin(115200);

    //======================================================================//
    //                     HARDWARE INITIALIZATION
    //======================================================================//

    initializeRelays();

    pinMode(batteryPin, INPUT);

    //======================================================================//
    //                        Wi-Fi CONNECTION
    //======================================================================//

    Serial.println();
    Serial.println("==========================================");
    Serial.println("Connecting to Wi-Fi...");
    Serial.println("==========================================");

    WiFi.begin(ssid, pass);

    unsigned long startTime = millis();

    while ((WiFi.status() != WL_CONNECTED) &&
           (millis() - startTime < 15000))
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.println("Wi-Fi Connected Successfully");
        Serial.print("IP Address : ");
        Serial.println(WiFi.localIP());
    }
    else
    {
        Serial.println("Wi-Fi Connection Failed");
    }

    //======================================================================//
    //                     BLYNK INITIALIZATION
    //======================================================================//

    Blynk.config(BLYNK_AUTH_TOKEN);

    if (Blynk.connect(10000))
    {
        Serial.println("Blynk Connected Successfully");

        Blynk.virtualWrite(V26, 255);

        //==============================================================//
        //               PERIODIC MONITORING FUNCTIONS
        //==============================================================//

        // timer.setInterval(1000L,  readBattery);
        // timer.setInterval(2000L,  simulateCabinTemperature);
        // timer.setInterval(2000L,  simulateEngineTemperature);
        // timer.setInterval(5000L,  simulateRainSensor);
        // timer.setInterval(3000L,  simulateDoorStatus);
        // timer.setInterval(5000L,  simulateHeadlights);
        // timer.setInterval(5000L,  simulateParkingLights);
        // timer.setInterval(10000L, checkWiFi);
        // timer.setInterval(5000L,  wifiSignalStrength);
    }
    else
    {
        Serial.println("Blynk Connection Failed");

        Blynk.virtualWrite(V26, 0);
    }

    Serial.println();
    Serial.println("==========================================");
    Serial.println(" System Initialization Completed");
    Serial.println("==========================================");
}
//==========================================================================//
//                            MAIN PROGRAM LOOP
//==========================================================================//

void loop()
{
    // Run Blynk only when Wi-Fi is connected

    if (WiFi.status() == WL_CONNECTED)
    {
        Blynk.run();
    }

    // Execute all scheduled timer tasks

    timer.run();
}
