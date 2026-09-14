# my-arduino-project · 双电机智能小车

基于 PlatformIO 的 Arduino 小车固件：L298N 双电机 PWM 调速 + MPU6050 姿态解算 + 超声波测距，串口实时输出遥测数据。

## 功能

- **双电机驱动** — L298N H 桥两路电机，`setMotorSpeed()` 接受 -100~100 的速度值（正转/反转/停止），内部映射为 0~255 PWM
- **姿态测量** — MPU6050 陀螺仪加速度计（[`lib/MPU6050_light`](lib/MPU6050_light)），上电 `calcOffsets()` 自动校准零偏（校准期间需保持静止），输出俯仰角 / 滚转角
- **超声波测距** — HC-SR04 封装为 [`Ultrasonic`](src/ultrasonic.h) 类，`getDistance()` 返回厘米距离
- **串口遥测** — 板载 LED 心跳闪烁，每秒打印一次 `distance / pitch / roll`

## 硬件接线（按代码当前定义）

| 模块 | 引脚 |
|---|---|
| 电机 0（L298N） | PWM=D5, IN1=D6, IN2=D7 |
| 电机 1（L298N） | PWM=D10, IN1=D12, IN2=D13 |
| MPU6050（I²C） | SDA=18, SCL=19 |
| 超声波 TRIG / ECHO | GPIO 27 / GPIO 21 |
| 状态 LED | D2 |

## 构建与烧录

```bash
pio run -t upload             # 编译并烧录
pio device monitor -b 115200  # 查看遥测输出
```

也可用 VSCode + PlatformIO 插件完成同样操作。

## 目录结构

```
├── platformio.ini      # PlatformIO 配置（env:uno / atmelavr）
├── src/
│   ├── main.cpp        # 入口：电机控制、IMU 校准、主循环遥测
│   ├── ultrasonic.cpp  # HC-SR04 超声波测距实现
│   └── ultrasonic.h
├── include/
└── lib/
    └── MPU6050_light/  # 第三方 MPU6050 轻量库
```

## 注意

超声波 TRIG=27 / ECHO=21、SDA=18 / SCL=19 是 **ESP32 风格的 GPIO 编号**，而 `platformio.ini` 当前目标板是 `uno`（ATmega328P 没有 GPIO 21/27，Uno 的 I²C 引脚是 A4/A5）。若实际使用的是 ESP32，请将 env 改为 `board = esp32dev`；若确实是 Uno，请把引脚宏改到 Uno 可用引脚。
