# U8g2_test

Touch Test

<img width="637" height="1180" alt="20261219_205830" src="https://github.com/user-attachments/assets/aa761ea5-3532-4a6f-a40e-a49e597d784f" />

<img width="648" height="1198" alt="20261219_205826" src="https://github.com/user-attachments/assets/a6ef7a5c-19b0-44d8-9cfd-fea25d30e9fa" />


RP2040

Connection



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
