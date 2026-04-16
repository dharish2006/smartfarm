This project is an IoT-based smart environmental monitoring system designed to measure key agricultural parameters such as temperature, soil moisture, humidity, and precipitation.

Sensors including a temperature sensor, soil moisture sensor, and precipitation (rain) sensor are interfaced with an Arduino Uno, which acts as the primary data acquisition unit. The collected sensor data is then transmitted to an ESP32 module, which provides wireless communication capabilities through its built-in Wi-Fi antenna.

The ESP32 sends the processed data in real time to a web-based application, where a user-friendly interface displays live readings in an organized and visually appealing format. Simultaneously, all sensor values are stored in a cloud database using Firebase Realtime Database, ensuring continuous data logging, remote accessibility, and scalability.

Overall, the system enables real-time monitoring, remote access, and efficient data management, making it suitable for applications such as smart agriculture, environmental monitoring, and automated irrigation systems.
