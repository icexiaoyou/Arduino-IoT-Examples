# Arduino IoT Examples

**Yu Junzhan** · [MIT](LICENSE) · Arduino Uno R3 / ESP32 / UNO R4 WiFi / Raspberry Pi

三个可分别运行的通信实验。第一组读取真实温湿度，后两组发送递增计数，方便先排查网络和订阅问题。代码根据文章重新编写，SPI 数据帧与原稿不同，主从程序需成对使用。

| 实验 | 发送方 | 接收方 | 看什么 |
|---|---|---|---|
| 01 · SPI | Uno R3 + DHT11 | 经典 ESP32 DevKit | 串口温湿度 |
| 02 · MQTT | UNO R4 WiFi | MQTTX | 主题 lab/uno/seq |
| 03 · MQTT | 同上 | Pi 上的 Python 订阅端 | 序号与重连 |

## 01 · SPI 从机采样，主机轮询

用 Arduino IDE 安装 **DHT11 2.1.0**（Dhruba Saha）并分别打开 spi 下的同名草图。Uno R3 接 DHT11 模块，DATA 接 D2。使用模块标称供电，裸传感器按其手册配置上拉。

**断电接线，先确认电平。** 下面是逻辑对应表。使用适用于 SPI 推挽信号的电平转换器匹配 Uno 5 V 和 ESP32 3.3 V，按箭头设置方向，不能把 Uno 的 5 V 输出直接接到 ESP32。两块板分别用 USB 供电，仅共地，不并联电源输出。

| 信号 | Uno R3 从机 | 方向 | ESP32 主机 |
|---|---|:---:|---|
| SCK | D13 | ← | GPIO18 |
| MISO | D12 | → | GPIO19 |
| MOSI | D11 | ← | GPIO23 |
| SS | D10 | ← | GPIO27 |
| GND | GND | 共地 | GND |

先烧录 arduino_slave，再烧录 esp32_master。ESP32 串口设为 115200。主机用 SPI mode 0、100 kHz，拉低 SS 后发 0xA5 锁存样本，再发四个 0x00，依次读有效位、温度（int8）、湿度、前三字节异或值。每字节之间留 100 μs 让从机处理。示例输出为 `T=24 C, RH=53 %`。

前两秒暂无样本属正常现象。DHT 读取期间可能影响中断响应，丢帧会等下一轮重试。持续失败时依次查共地、电平转换方向、片选和 DHT 接线。

## 02 · UNO R4 WiFi 发布，MQTTX 验证

1. 在可信局域网准备启用密码的 MQTT broker。可先按下节在 Pi 搭建。
2. 安装 ArduinoMqttClient 0.1.8，使用 UNO R4 WiFi 板包自带 WiFiS3。复制 mqtt/uno_publish/arduino_secrets.h.example 为同目录的 arduino_secrets.h，填写 WiFi、broker 局域网 IP 和测试账号。该文件已在 Git 中忽略。
3. 烧录 uno_publish.ino，串口 115200。多块板同时上线请为每块板设置不同的 client ID。
4. MQTTX 连接同一 broker，订阅 `lab/uno/seq`。每隔约 5 秒应看到一个递增整数，重启板子计数归零。串口打印成功只表示本地发送成功，接收以订阅端为准。

## 03 · Raspberry Pi 接收

在一台新实验 Pi 上安装 Mosquitto。已有 broker 可直接复用，避免重复定义监听端口。示例配置监听 1883，用户名为 lab，仅用于隔离的实验网络，明文 MQTT 不适合公网。请使用独立测试密码。

~~~bash
sudo apt install mosquitto mosquitto-clients python3-venv
sudo mosquitto_passwd -c /etc/mosquitto/lab.passwd lab
sudo chown root:mosquitto /etc/mosquitto/lab.passwd
sudo chmod 640 /etc/mosquitto/lab.passwd
sudo cp mqtt/lab.conf.example /etc/mosquitto/conf.d/lab.conf
sudo systemctl restart mosquitto
python3 -m venv .venv
. .venv/bin/activate
pip install -r mqtt/requirements.txt
python mqtt/receive.py
~~~

`-c` 会新建或覆盖密码文件，仅第一次创建时使用。接收脚本提示输入密码，默认连接本机，可在命令末尾带上 broker 地址。预期打印 `UNO sequence: 1` 等消息。连不上时查 broker 日志、监听地址与防火墙；连接正常却没数据时逐字检查主题和账号权限。

## 复现与来源

Arduino CLI 编译目标依次为 arduino:avr:uno、esp32:esp32:esp32 和 arduino:renesas_uno:unor4wifi。接线和真实设备收发尚需实测。仓库不含第三方库；[ArduinoMqttClient](https://github.com/arduino-libraries/ArduinoMqttClient)、[DHT11](https://github.com/dhrubasaha08/DHT11)、[Paho](https://github.com/eclipse-paho/paho.mqtt.python) 及板卡 SDK 各自保留原许可。

作者教程 · [SPI](https://blog.csdn.net/weixin_43034503/article/details/135325219) · [MQTTX](https://blog.csdn.net/weixin_43034503/article/details/135256573) · [树莓派接收](https://blog.csdn.net/weixin_43034503/article/details/150446589)

Copyright (c) 2026 Yu Junzhan. Original sketches and documentation are released under the MIT License.
