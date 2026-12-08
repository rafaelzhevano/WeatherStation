
#include "../include/StasiunCuaca.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>

StasiunCuaca::StasiunCuaca(
    SistemPeringatanDini* peringatan
) {
    peringatan_ = peringatan;
}

StasiunCuaca::~StasiunCuaca() {
    // Sensor tidak dihapus karena menggunakan aggregation.
    // Komponen catu daya dan buffer dihancurkan otomatis.
}

void StasiunCuaca::pasangSensor(Sensor* sensor) {
    if (sensor == nullptr) {
        std::cout << "Sensor tidak valid!" << std::endl;
        return;
    }

    for (Sensor* s : daftarSensor_) {
        if (s == sensor || s->getId() == sensor->getId()) {
            std::cout << "Sensor sudah terpasang!" << std::endl;
            return;
        }
    }

    daftarSensor_.push_back(sensor);

    std::cout << "Sensor " << sensor->getId()
              << " berhasil dipasang." << std::endl;
}

void StasiunCuaca::lepasSensor(
    const std::string& idSensor
) {
    auto it = std::find_if(
        daftarSensor_.begin(),
        daftarSensor_.end(),
        [&idSensor](Sensor* sensor) {
            return sensor->getId() == idSensor;
        }
    );

    if (it != daftarSensor_.end()) {
        daftarSensor_.erase(it);

        std::cout << "Sensor " << idSensor
                  << " berhasil dilepas." << std::endl;
    } else {
        std::cout << "Sensor tidak ditemukan!" << std::endl;
    }
}

Sensor* StasiunCuaca::cariSensorTerpasang(
    const std::string& idSensor
) const {
    for (Sensor* sensor : daftarSensor_) {
        if (sensor->getId() == idSensor) {
            return sensor;
        }
    }

    return nullptr;
}

void StasiunCuaca::bacaSemua() {
    if (daftarSensor_.empty()) {
        std::cout << "Belum ada sensor yang terpasang."
                  << std::endl;
        return;
    }

    std::cout << "\n===== PEMBACAAN SENSOR =====\n";

    for (Sensor* sensor : daftarSensor_) {
        double nilai = sensor->bacaNilai();

        std::cout << "ID Sensor : "
                  << sensor->getId() << std::endl;

        std::cout << "Lokasi    : "
                  << sensor->getLokasi() << std::endl;

        std::cout << "Nilai     : "
                  << std::fixed << std::setprecision(2)
                  << nilai << " "
                  << sensor->getSatuan() << std::endl;

        std::ostringstream data;

        data << "ID: " << sensor->getId()
             << " | Lokasi: " << sensor->getLokasi()
             << " | Nilai: " << std::fixed
             << std::setprecision(2) << nilai
             << " " << sensor->getSatuan();

        buffer_.simpan(data.str());

        if (peringatan_ != nullptr) {
            peringatan_->periksa(sensor->getId(), nilai);
        }

        std::cout << "-----------------------------\n";
    }

    std::cout << "Pembacaan selesai." << std::endl;
}

void StasiunCuaca::tampilkanRingkasan() {
    std::cout << "\n===== RINGKASAN STASIUN CUACA =====\n";

    std::cout << "Jumlah sensor terpasang : "
              << daftarSensor_.size() << std::endl;

    std::cout << "Jumlah riwayat pembacaan : "
              << buffer_.jumlah() << std::endl;

    if (daftarSensor_.empty()) {
        std::cout << "Status: Belum ada sensor."
                  << std::endl;
        return;
    }

    std::cout << "\nDaftar sensor:\n";

    for (Sensor* sensor : daftarSensor_) {
        std::cout << "- " << sensor->getId()
                  << " | " << sensor->getLokasi()
                  << " | " << sensor->getSatuan()
                  << std::endl;
    }

    std::cout << "\nStatus: Stasiun beroperasi."
              << std::endl;
}

void StasiunCuaca::tampilkanRiwayat() const {
    std::cout << "\n===== RIWAYAT PEMBACAAN SENSOR =====\n";

    const auto& riwayat = buffer_.ambilRiwayat();

    if (riwayat.empty()) {
        std::cout << "Belum ada riwayat pembacaan.\n";
        return;
    }

    for (size_t i = 0; i < riwayat.size(); i++) {
        std::cout << i + 1 << ". "
                  << riwayat[i] << std::endl;
    }
}
