#include <Arduino.h>
#include <IRremote.hpp>

constexpr int ledPin = LED_BUILTIN;
constexpr int irPin = A5;

constexpr int pin1MotorG = 12;
constexpr int pin2MotorG = 8;
constexpr int pinPMotorG = 11;

constexpr int pin1MotorD = 2;
constexpr int pin2MotorD = 4;
constexpr int pinPMotorD = 5;

constexpr int speedG = 40;
constexpr int speedD = 50;

static unsigned long lastIrTime = 0;
constexpr unsigned long disableDelayMs = 150;

void setup() {
    Serial.begin(9600);
    Serial.println("Arduino Uno Nano v3.0 running...");
    // ir
    IrReceiver.begin(irPin);
    pinMode(ledPin, OUTPUT);
    // left
    pinMode(pin1MotorG, OUTPUT);
    pinMode(pin2MotorG, OUTPUT);
    pinMode(pinPMotorG, OUTPUT);
    // right
    pinMode(pin1MotorD, OUTPUT);
    pinMode(pin2MotorD, OUTPUT);
    pinMode(pinPMotorD, OUTPUT);
}

static void dirMotor(const int motor, const int dir, const int pourcentage) {
    // def vars
    int pinForward, stateForward, pinBackwards, stateBackwards, pinPower;
    // def pins depending on motor
    if (motor == 1) {
        pinForward = pin1MotorG;
        pinBackwards = pin2MotorG;
        pinPower = pinPMotorG;
    } else {
        pinForward = pin1MotorD;
        pinBackwards = pin2MotorD;
        pinPower = pinPMotorD;
    }
    // def states depending on dir
    if (dir==1) {
        stateForward = 1;
        stateBackwards = 0;
    } else if (dir == -1) {
        stateForward = 0;
        stateBackwards = 1;
    } else {
        stateForward = 0;
        stateBackwards = 0;
    }

    // pwr
    const int statePower = map(pourcentage, 0, 100, 0, 255);
    digitalWrite(pinForward, stateForward);
    digitalWrite(pinBackwards, stateBackwards);
    analogWrite(pinPower, statePower);
}

static void forward() {
    dirMotor(1, 1, 100);
    dirMotor(2, 1, 100);
}
static void backwards() {
    dirMotor(1, -1, 100);
    dirMotor(2, -1, 100);
}
static void right() {
    dirMotor(1, 1, 100);
    dirMotor(2, -1, 100);
}
static void left() {
    dirMotor(1, -1, 100);
    dirMotor(2, 1, 100);
}

static void stopMotor() {
    dirMotor(1, 0, 0);
    dirMotor(2, 0, 0);
}

void loop() {
    if (IrReceiver.decode()) {
        IrReceiver.printIRResultShort(&Serial);
        Serial.print(IrReceiver.decodedIRData.command);

        lastIrTime = millis();
        if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT))
            switch (IrReceiver.decodedIRData.command) {
                case 0x18:
                    forward();
                    break;
                case 0x52:
                    backwards();
                    break;
                case 0x08:
                    right();
                    break;
                case 0x5A:
                    left();
                    break;
                default:
                    stopMotor();
                    break;
            }
        IrReceiver.resume();
    }
    if (millis() - lastIrTime > disableDelayMs) {
        stopMotor();
    }
}
