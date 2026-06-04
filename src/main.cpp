#include <Arduino.h>

// 定义四个LED的引脚（根据实际接线修改）
#define LED1_PIN 13
#define LED2_PIN 12
#define LED3_PIN 14
#define LED4_PIN 27

// LED引脚数组
const int ledPins[4] = {LED1_PIN, LED2_PIN, LED3_PIN, LED4_PIN};
// LED状态数组（记录当前是否点亮）
bool ledState[4] = {false, false, false, false};

void setup() {
    Serial.begin(115200);
    Serial.println("ESP32 LED Control Ready");
    Serial.println("Enter LED number (1-4) to toggle on/off");

    // 初始化所有LED引脚为输出，并确保初始状态为关闭
    for (int i = 0; i < 4; i++) {
        pinMode(ledPins[i], OUTPUT);
        digitalWrite(ledPins[i], LOW);
    }
}

void loop() {
    if (Serial.available() > 0) {
        String input = Serial.readStringUntil('\n'); // 读取一行直到换行符
        input.trim(); // 去掉前后空白字符

        // 检查输入是否是一个数字
        int ledNumber = input.toInt();

        if (ledNumber >= 1 && ledNumber <= 4) {
            int index = ledNumber - 1; // 转为数组索引(0-3)

            // 切换状态
            ledState[index] = !ledState[index];
            digitalWrite(ledPins[index], ledState[index] ? HIGH : LOW);

            // 打印反馈信息
            Serial.print("LED ");
            Serial.print(ledNumber);
            Serial.print(" is now ");
            Serial.println(ledState[index] ? "ON" : "OFF");
        } 
        else {
            // 输入无效
            Serial.print("Invalid input: ");
            Serial.println(input);
            Serial.println("Please enter a number between 1 and 4");
        }
    }
}