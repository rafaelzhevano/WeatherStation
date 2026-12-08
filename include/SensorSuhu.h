
#ifndef SENSOR_SUHU_H
#define SENSOR_SUHU_H

#include "Sensor.h"

class SensorSuhu : public Sensor {
private:
    double nilaiSaatIni;
    double nilaiMinimum;
    double nilaiMaksimum;
    double langkah;
    int arah;

public:
    SensorSuhu(std::string id, std::string lokasi);

    double bacaNilai() override;
    std::string getSatuan() override;
    bool kalibrasi(double offset) override;
};

#endif
