# U8g2_test

Touch Test

<img width="648" height="1198" alt="20261219_205826" src="https://github.com/user-attachments/assets/a6ef7a5c-19b0-44d8-9cfd-fea25d30e9fa" />

<img width="637" height="1180" alt="20261219_205830" src="https://github.com/user-attachments/assets/aa761ea5-3532-4a6f-a40e-a49e597d784f" />


RP2040

Connection

```
21 fpc to DIP 2.54
Adapter

GND		Black			GND
TP_INT		Purple			GPIO12			1
TP_SCL		Orange			GPIO9			2
TP_SDA		Yellow			GPIO8			3
TP_RST		White			GPIO11			4
GND		Black			GND

RS		Gray			GPIO6			5	used as DC
3V3		Red			3V3
TE		Brown			GPIO7				Not needed
DC			Not used ?
CS		Orange			GPIO5			6
SCK		Yellow			GPIO2			7
SDI		Blue			GPIO3			8
RESET		White			GPIO10			9
```


```
sudo apt -y install python3-full python3-virtualenv
virtualenv .
source bin/activate
pip3 install platformio

pip3 install --upgrade pip
python3 -m pip install --upgrade setuptools

git clone -b touch https://github.com/markbirss/U8g2_test.git
cd U8g2_test

pio run -e rp2040-zero -t upload
```



https://wokwi.com/projects/411261860615092225
