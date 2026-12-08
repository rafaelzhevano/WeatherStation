
#include "../include/SensorSuhu.h"

SensorSuhu::SensorSuhu(std::string id, std::string lokasi)
    : Sensor(id, lokasi) {
    nilaiSaatIni = 28.0;
    nilaiMinimum = 20.0;
    nilaiMaksimum = 35.0;
    langkah = 0.5;
    arah = 1;
}

double SensorSuhu::bacaNilai() {
    double hasil = nilaiSaatIni + getOffset();

    nilaiSaatIni += langkah * arah;

    if (nilaiSaatIni >= nilaiMaksimum) {
        nilaiSaatIni = nilaiMaksimum;
        arah = -1;
    }
    else if (nilaiSaatIni <= nilaiMinimum) {
        nilaiSaatIni = nilaiMinimum;
        arah = 1;
    }

    return hasil;
}

std::string SensorSuhu::getSatuan() {
    return "°C";
}

bool SensorSuhu::kalibrasi(double offset) {
    if (offset < -5.0 || offset > 5.0) {
        return false;
    }

    terapkanOffset(offset);
    return true;
}

