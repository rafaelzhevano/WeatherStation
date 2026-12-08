
FROM gcc:14

WORKDIR /app

COPY . .

RUN g++ -std=c++17 -pthread -Iinclude \
    api_main.cpp \
    src/sensor.cpp \
    src/SensorSuhu.cpp \
    src/SensorKelembaban.cpp \
    src/SensorTekanan.cpp \
    src/SensorKecepatanAngin.cpp \
    src/UnitCatuDaya.cpp \
    src/BufferMemoriLokal.cpp \
    src/SistemPeringatanDini.cpp \
    src/StasiunCuaca.cpp \
    -o WeatherStationAPI

CMD ["./WeatherStationAPI"]
