
#ifndef SENSOR_KELEMBABAN_H
#define SENSOR_KELEMBABAN_H

#include "Sensor.h"

class SensorKelembaban : public Sensor {
private:
    double nilaiSaatIni;
    double nilaiMinimum;
    double nilaiMaksimum;
    double langkah;
    int arah;

public:
    SensorKelembaban(std::string id, std::string lokasi);

    double bacaNilai() override;
    std::string getSatuan() override;
    bool kalibrasi(double offset) override;
};

#endif
