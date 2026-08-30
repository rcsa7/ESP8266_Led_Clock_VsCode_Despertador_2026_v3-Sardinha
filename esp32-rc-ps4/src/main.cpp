#include <Arduino.h>
#include <PS4Controller.h>
#include <ESP32Servo.h>

/**
 * ESP32 RC Controller com PS4 - MVP
 *
 * Objetivo:
 *   - Parear um controle PS4 (DualShock 4) via Bluetooth
 *   - Ler o analógico esquerdo (X = direção, Y = aceleração/reversão)
 *   - Controlar 1 motor DC (via ponte H, PWM) e 1 servo (direção)
 *   - Failsafe: se o controle desconectar, parar motor e centralizar servo
 *
 * Pinagem (ajustar conforme o hardware disponível):
 *   - MOTOR_PWM_PIN   -> entrada PWM da ponte H (velocidade)
 *   - MOTOR_IN1_PIN   -> direção 1 da ponte H
 *   - MOTOR_IN2_PIN   -> direção 2 da ponte H
 *   - SERVO_PIN       -> sinal do servo de direção
 */

#define MOTOR_PWM_PIN   25
#define MOTOR_IN1_PIN   26
#define MOTOR_IN2_PIN   27
#define SERVO_PIN       13

#define PWM_CHANNEL     0
#define PWM_FREQ        20000
#define PWM_RESOLUTION  8

#define STICK_DEADZONE  15
#define FAILSAFE_TIMEOUT_MS 500

Servo steeringServo;
unsigned long lastInputTime = 0;

int applyDeadzone(int value) {
    if (abs(value) < STICK_DEADZONE) return 0;
    return value;
}

void setMotor(int speedPercent) {
    // speedPercent: -100 (ré total) a 100 (frente total)
    speedPercent = constrain(speedPercent, -100, 100);
    bool forward = speedPercent >= 0;
    int duty = map(abs(speedPercent), 0, 100, 0, 255);

    digitalWrite(MOTOR_IN1_PIN, forward ? HIGH : LOW);
    digitalWrite(MOTOR_IN2_PIN, forward ? LOW : HIGH);
    ledcWrite(PWM_CHANNEL, duty);
}

void stopMotor() {
    digitalWrite(MOTOR_IN1_PIN, LOW);
    digitalWrite(MOTOR_IN2_PIN, LOW);
    ledcWrite(PWM_CHANNEL, 0);
}

void setSteering(int stickX) {
    // stickX: -127 a 127  ->  ângulo do servo: 45 a 135 (90 = centro)
    int angle = map(stickX, -127, 127, 45, 135);
    steeringServo.write(angle);
}

void failsafeStop() {
    stopMotor();
    steeringServo.write(90);
}

void onPS4Notify() {
    lastInputTime = millis();

    int rawY = PS4.LStickY(); // -127 a 127
    int rawX = PS4.LStickX(); // -127 a 127

    int throttle = applyDeadzone(rawY);
    int steer = applyDeadzone(rawX);

    int speedPercent = map(throttle, -127, 127, -100, 100);
    setMotor(speedPercent);
    setSteering(steer);
}

void setup() {
    Serial.begin(115200);
    Serial.println("Iniciando ESP32 RC Controller (PS4)...");

    pinMode(MOTOR_IN1_PIN, OUTPUT);
    pinMode(MOTOR_IN2_PIN, OUTPUT);
    ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
    ledcAttachPin(MOTOR_PWM_PIN, PWM_CHANNEL);
    stopMotor();

    steeringServo.setPeriodHertz(50);
    steeringServo.attach(SERVO_PIN, 500, 2400);
    steeringServo.write(90);

    // Endereço MAC do controle PS4 (obtido no primeiro pareamento).
    // Ver docs/README.md para instruções de pareamento.
    PS4.attach(onPS4Notify);
    PS4.begin();

    Serial.println("Aguardando conexao do controle PS4...");
}

void loop() {
    if (PS4.isConnected()) {
        lastInputTime = millis();
    } else if (millis() - lastInputTime > FAILSAFE_TIMEOUT_MS) {
        failsafeStop();
    }
    delay(20);
}
