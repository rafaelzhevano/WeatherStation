
#include "../include/SensorTekanan.h"

SensorTekanan::SensorTekanan(
    std::string id, std::string lokasi
) : Sensor(id, lokasi) {
    nilaiSaatIni = 1013.0;
    nilaiMinimum = 980.0;
    nilaiMaksimum = 1030.0;
    langkah = 0.5;
    arah = 1;
}

double SensorTekanan::bacaNilai() {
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

std::string SensorTekanan::getSatuan() {
    return "hPa";
}

bool SensorTekanan::kalibrasi(double offset) {
    if (offset < -5.0 || offset > 5.0) {
        return false;
    }

    terapkanOffset(offset);
    return true;
}
