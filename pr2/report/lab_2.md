# Практика. srsRAN_4G with ZMQ Virtual Radios

#### Выполнил: Шаповал Н.О.

srsRAN_4G
1. Что это такое?
srsRAN_4G — это программная реализация LTE-сети с открытым исходным кодом.


Она работает полностью в софте, а радиосигналы передаются через SDR-
платформу
То есть вы получаете свою собственную LTE-сеть на обычном компьютере.
2. Из чего состоит?
srsRAN_4G имитирует все основные части LTE:



eNodeB — базовая станция.
EPC (Evolved Packet Core) — ядро сети (MME, SGW, PGW, HSS).
UE (User Equipment) — можно эмулировать прямо программой или подключить

## Сборка srsRAN


```python
git clone https://github.com/srsRAN/srsRAN_4G.git
cd srsRAN_4G
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo ../ ../
make
sudo make install
```

Начнем с создания нового сетевого пространства имен под названием «ue1» для (первого)
UE:

![1](1.png)

![2](2.png)

![5](5.png)

![6](6.png)

![8](8.png)

![9](9.png)

## Генерация трафика

![10](10.png)

![11](11.png)

## Вывод:
Собрал и запустил srsRAN вместе с ZMQ в режиме отладки. Далее запустил полноценную сквозную сеть LTE на одном компьютере : EPC, ENb, UE.
