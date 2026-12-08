
#ifndef SENSOR_TEKANAN_H
#define SENSOR_TEKANAN_H

#include "Sensor.h"

class SensorTekanan : public Sensor {
private:
    double nilaiSaatIni;
    double nilaiMinimum;
    double nilaiMaksimum;
    double langkah;
    int arah;

public:
    SensorTekanan(std::string id, std::string lokasi);

    double bacaNilai() override;
    std::string getSatuan() override;
    bool kalibrasi(double offset) override;
};

#endif
