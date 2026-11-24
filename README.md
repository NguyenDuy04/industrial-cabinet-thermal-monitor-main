# industrial-cabinet-thermal-monitor

#### Hệ thống giám sát và điều khiển nhiệt độ cho tủ điện công nghiệp, đảm bảo an toàn thiết bị và tối ưu hóa công tác bảo trì.

### Tính năng chính

- Giám sát nhiệt độ thời gian thực bằng cảm biến DS18B20.
- Điều khiển quạt tản nhiệt tự động dựa trên ngưỡng nhiệt độ.
- Hệ thống báo động (Còi) khi vượt ngưỡng nguy hiểm.
- Cơ chế **Fail-safe**: Tự động kích hoạt trạng thái an toàn khi cảm biến gặp sự cố.
- Lập trình **Non-blocking** đảm bảo hệ thống phản hồi tức thời.

### Công nghệ sử dụng

- **Hardware:** Arduino Uno/Nano, DS18B20, Relay Module.
- **Software:** C++, Arduino IDE.

### Sơ đồ kết nối (Pinout)

- DS18B20 Data: Pin 2
- Relay (Fan): Pin 8
- Buzzer (Alarm): Pin 9

### Ứng dụng thực tế

- Triển khai trong các tủ điều khiển PLC, tủ điện máy sản xuất để ngăn chặn quá nhiệt và giảm thiểu thời gian dừng máy (downtime).

<p align="center">
  <img src="./DS18B20.png" width="500">
</p>
<p align="center">
  <img src="test.png" width="500">
</p>
