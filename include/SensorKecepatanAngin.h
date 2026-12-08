
#ifndef SENSOR_KECEPATAN_ANGIN_H
#define SENSOR_KECEPATAN_ANGIN_H

#include "Sensor.h"

class SensorKecepatanAngin : public Sensor {
private:
    double nilaiSaatIni;
    double nilaiMinimum;
    double nilaiMaksimum;
    double langkah;
    int arah;

public:
    SensorKecepatanAngin(std::string id, std::string lokasi);

    double bacaNilai() override;
    std::string getSatuan() override;
    bool kalibrasi(double offset) override;
};

#endif
