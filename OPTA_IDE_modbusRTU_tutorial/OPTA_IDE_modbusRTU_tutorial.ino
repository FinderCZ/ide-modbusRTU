#include <Arduino.h>
#include <ArduinoModbus.h>
#include <ArduinoRS485.h>

#define ADDRESS 33
#define BAUDRATE 19200
#define PREDELAY 1750
#define POSTDELAY 1750
#define TIMEOUT 1000

#define REG_RUN_TIME 103     // Run time
#define REG_FREQUENCY 105    // Frequency
#define REG_VOLTAGE 107      // Voltage U1
#define REG_ACTIVE_POWER 140 // Active Power
#define REG_ENERGY 406       // MID certified active energy

#define BUTTON_PIN I1
#define RELAY_OUT RELAY4
#define LED_SIGNAL LED_D0

void setup()
{
    Serial.begin(9600);

    RS485.setDelays(PREDELAY, POSTDELAY);
    ModbusRTUClient.setTimeout(TIMEOUT);
    ModbusRTUClient.begin(BAUDRATE, SERIAL_8N2);
}

void loop()
{
    uint32_t runTime = cti2registry(ADDRESS, REG_RUN_TIME);
    uint32_t frequency = cti2registry(ADDRESS, REG_FREQUENCY);
    uint32_t voltage = cti2registry(ADDRESS, REG_VOLTAGE);
    uint32_t activePower = cti2registry(ADDRESS, REG_ACTIVE_POWER);

    Serial.print("Run time = " + String(runTime));
    Serial.print(", Frequency = " + String(convertT5(frequency)));
    Serial.print(", Voltage = " + String(convertT5(voltage)));
    Serial.println(", Active power = " + String(convertT6(activePower)));

    if(digitalRead(BUTTON_PIN) == TRUE){
      digitalWrite(RELAY_OUT, HIGH);
      digitalWrite(LED_SIGNAL, HIGH);
    }
    else{
      digitalWrite(RELAY_OUT, LOW);
      digitalWrite(LED_SIGNAL, LOW);
    }
}

uint32_t cti2registry(uint8_t address, uint16_t reg)
{
    ModbusRTUClient.requestFrom(address, INPUT_REGISTERS, reg, 2);
    uint32_t data1 = ModbusRTUClient.read();
    uint32_t data2 = ModbusRTUClient.read();

    return data1 << 16 | data2;
}

float convertT5(uint32_t n)
{
    uint32_t s = (n & 0x80000000) >> 31;
    int32_t e = (n & 0x7F000000) >> 24;
    if (s == 1)
    {
        e = e - 0x80;
    }
    uint32_t m = n & 0x00FFFFFF;
    return (float)m * pow(10, e);
}

float convertT6(uint32_t n)
{
    uint32_t s = (n & 0x80000000) >> 31;
    int32_t e = (n & 0x7F000000) >> 24;
    if (s == 1)
    {
        e = e - 0x80;
    }
    uint32_t ms = (n & 0x00800000) >> 23;
    int32_t mv = (n & 0x007FFFFF);
    if (ms == 1)
    {
        mv = mv - 0x800000;
    }
    return (float)mv * pow(10, e);
}
