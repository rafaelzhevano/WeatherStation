
#include "../include/SensorKecepatanAngin.h"

SensorKecepatanAngin::SensorKecepatanAngin(
    std::string id, std::string lokasi
) : Sensor(id, lokasi) {
    nilaiSaatIni = 5.0;
    nilaiMinimum = 0.0;
    nilaiMaksimum = 20.0;
    langkah = 0.5;
    arah = 1;
}

double SensorKecepatanAngin::bacaNilai() {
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

std::string SensorKecepatanAngin::getSatuan() {
    return "m/s";
}

bool SensorKecepatanAngin::kalibrasi(double offset) {
    if (offset < -5.0 || offset > 5.0) {
        return false;
    }

    terapkanOffset(offset);
    return true;
}
