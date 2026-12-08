
#include "../include/SistemPeringatanDini.h"
#include <iostream>

void SistemPeringatanDini::setAmbang(
    const std::string& idSensor,
    double nilaiAmbang
) {
    ambang_[idSensor] = nilaiAmbang;
}

bool SistemPeringatanDini::periksa(
    const std::string& idSensor,
    double nilai
) {
    auto it = ambang_.find(idSensor);

    if (it == ambang_.end()) {
        return false;
    }

    if (nilai >= it->second) {
        std::cout << "PERINGATAN: Sensor "
                  << idSensor
                  << " mencapai/melewati ambang batas!"
                  << std::endl;
        return true;
    }

    return false;
}
