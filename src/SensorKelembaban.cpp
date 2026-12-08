
#include "../include/SensorKelembaban.h"

SensorKelembaban::SensorKelembaban(
    std::string id, std::string lokasi
) : Sensor(id, lokasi) {
    nilaiSaatIni = 60.0;
    nilaiMinimum = 30.0;
    nilaiMaksimum = 90.0;
    langkah = 1.0;
    arah = 1;
}

double SensorKelembaban::bacaNilai() {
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

std::string SensorKelembaban::getSatuan() {
    return "% RH";
}

bool SensorKelembaban::kalibrasi(double offset) {
    if (offset < -5.0 || offset > 5.0) {
        return false;
    }

    terapkanOffset(offset);
    return true;
}
