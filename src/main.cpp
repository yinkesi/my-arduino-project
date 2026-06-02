#include <Arduino.h>
#include <Wire.h>
#include "MPU6050_light.h"
#include "ultrasonic.h"

#define LED_PIN  2
#define TRIG_PIN 27
#define ECHO_PIN 21

// 电机引脚定义 (H桥 L298N)
// 电机0: PWM=5, IN1=6, IN2=7
#define MOTOR0_PWM 5
#define MOTOR0_IN1 6
#define MOTOR0_IN2 7
// 电机1: PWM=10, IN1=12, IN2=13
#define MOTOR1_PWM 10
#define MOTOR1_IN1 12
#define MOTOR1_IN2 13

Ultrasonic ultrasonic(TRIG_PIN, ECHO_PIN);
MPU6050 mpu(Wire);

unsigned long lastPrint = 0;

// 设置电机速度: speed 范围 -100~100，正=正转，负=反转，0=停
void setMotorSpeed(uint8_t pwmPin, uint8_t in1, uint8_t in2, int speed) {
    speed = constrain(speed, -100, 100);
    if (speed > 0) {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
        analogWrite(pwmPin, map(speed, 0, 100, 0, 255));
    } else if (speed < 0) {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
        analogWrite(pwmPin, map(-speed, 0, 100, 0, 255));
    } else {
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);
        analogWrite(pwmPin, 0);
    }
}

void setup() {
    pinMode(LED_PIN, OUTPUT);
    Serial.begin(115200);

    // 电机引脚初始化
    pinMode(MOTOR0_PWM, OUTPUT);
    pinMode(MOTOR0_IN1, OUTPUT);
    pinMode(MOTOR0_IN2, OUTPUT);
    pinMode(MOTOR1_PWM, OUTPUT);
    pinMode(MOTOR1_IN1, OUTPUT);
    pinMode(MOTOR1_IN2, OUTPUT);

    Wire.begin();             // SDA=18, SCL=19 (Arduino Uno 默认)
    mpu.begin();             // 初始化 MPU6050
    mpu.calcOffsets();       // 计算零点偏移（此时传感器必须保持静止！）

    ultrasonic.begin();

    // 启动电机
    setMotorSpeed(MOTOR0_PWM, MOTOR0_IN1, MOTOR0_IN2, 70);  // 电机0 正向70%
    setMotorSpeed(MOTOR1_PWM, MOTOR1_IN1, MOTOR1_IN2, 70);  // 电机1 正向70%
}

void loop() {
    // LED 闪烁
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));

    // 更新 MPU6050 数据（每次循环都要调用）
    mpu.update();

    // 每秒打印一次
    if (millis() - lastPrint > 1000) {
        lastPrint = millis();

        float distance = ultrasonic.getDistance();
        float pitch    = mpu.getAngleX();  // 俯仰角
        float roll     = mpu.getAngleY();  // 滚转角

        Serial.print("distance=");
        Serial.print(distance);
        Serial.print(" cm | pitch=");
        Serial.print(pitch);
        Serial.print("° | roll=");
        Serial.print(roll);
        Serial.println("°");
    }
}
