#include <OneWire.h>
#include <DallasTemperature.h>

// Định nghĩa phần cứng
#define ONE_WIRE_BUS 2
#define FAN_PIN 8
#define ALARM_PIN 9

// Cấu hình ngưỡng (để ở dạng const giúp quản lý dễ dàng)
const float TEMP_FAN_ON = 40.0;
const float TEMP_ALARM_ON = 55.0;
const unsigned long SENSOR_READ_INTERVAL = 2000; // Đọc mỗi 2 giây

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

unsigned long lastReadTime = 0;

void setup() {
    Serial.begin(115200); // Tốc độ baud cao hơn để truyền dữ liệu nhanh
    sensors.begin();
    sensors.setWaitForConversion(false); // Kỹ thuật non-blocking

    pinMode(FAN_PIN, OUTPUT);
    pinMode(ALARM_PIN, OUTPUT);
    
    Serial.println("System Initialized. Monitoring active...");
}

void loop() {
    unsigned long currentMillis = millis();

    // Thay thế delay() bằng kỹ thuật non-blocking để hệ thống không bị treo
    if (currentMillis - lastReadTime >= SENSOR_READ_INTERVAL) {
        lastReadTime = currentMillis;
        
        sensors.requestTemperatures();
        float tempC = sensors.getTempCByIndex(0);

        if (tempC == DEVICE_DISCONNECTED_C) {
            Serial.println("Error: Sensor Disconnected!");
            handleSystemError(); // Kích hoạt quy trình xử lý lỗi
            return;
        }

        updateSystemState(tempC);
    }
}

void updateSystemState(float temp) {
    // Điều khiển quạt và báo động với logic phản hồi
    digitalWrite(FAN_PIN, (temp >= TEMP_FAN_ON) ? HIGH : LOW);
    digitalWrite(ALARM_PIN, (temp >= TEMP_ALARM_ON) ? HIGH : LOW);

    // Xuất log dữ liệu để kiểm tra (có thể dùng cho giám sát qua PC)
    Serial.print("Temp: "); Serial.print(temp); Serial.println(" C");
}

void handleSystemError() {
    digitalWrite(FAN_PIN, HIGH);   // Fail-safe: Quạt chạy tối đa khi mất cảm biến
    digitalWrite(ALARM_PIN, HIGH); // Báo động
}

// Sử dụng không cần delay
// #include <OneWire.h>
// #include <DallasTemperature.h>

// // Định nghĩa phần cứng
// #define ONE_WIRE_BUS 2
// #define FAN_PIN 8
// #define ALARM_PIN 9

// // Cấu hình ngưỡng (để ở dạng const giúp quản lý dễ dàng)
// const float TEMP_FAN_ON = 40.0;
// const float TEMP_ALARM_ON = 55.0;
// const unsigned long SENSOR_READ_INTERVAL = 2000; // Đọc mỗi 2 giây

// OneWire oneWire(ONE_WIRE_BUS);
// DallasTemperature sensors(&oneWire);

// unsigned long lastReadTime = 0;

// void setup() {
//     Serial.begin(115200); // Tốc độ baud cao hơn để truyền dữ liệu nhanh
//     sensors.begin();
//     sensors.setWaitForConversion(false); // Kỹ thuật non-blocking

//     pinMode(FAN_PIN, OUTPUT);
//     pinMode(ALARM_PIN, OUTPUT);
    
//     Serial.println("System Initialized. Monitoring active...");
// }

// void loop() {
//     unsigned long currentMillis = millis();

//     // Thay thế delay() bằng kỹ thuật non-blocking để hệ thống không bị treo
//     if (currentMillis - lastReadTime >= SENSOR_READ_INTERVAL) {
//         lastReadTime = currentMillis;
        
//         sensors.requestTemperatures();
//         float tempC = sensors.getTempCByIndex(0);

//         if (tempC == DEVICE_DISCONNECTED_C) {
//             Serial.println("Error: Sensor Disconnected!");
//             handleSystemError(); // Kích hoạt quy trình xử lý lỗi
//             return;
//         }

//         updateSystemState(tempC);
//     }
// }

// void updateSystemState(float temp) {
//     // Điều khiển quạt và báo động với logic phản hồi
//     digitalWrite(FAN_PIN, (temp >= TEMP_FAN_ON) ? HIGH : LOW);
//     digitalWrite(ALARM_PIN, (temp >= TEMP_ALARM_ON) ? HIGH : LOW);

//     // Xuất log dữ liệu để kiểm tra (có thể dùng cho giám sát qua PC)
//     Serial.print("Temp: "); Serial.print(temp); Serial.println(" C");
// }

// void handleSystemError() {
//     digitalWrite(FAN_PIN, HIGH);   // Fail-safe: Quạt chạy tối đa khi mất cảm biến
//     digitalWrite(ALARM_PIN, HIGH); // Báo động
// }