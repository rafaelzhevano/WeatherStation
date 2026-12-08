
#ifndef STASIUN_CUACA_H
#define STASIUN_CUACA_H

#include <vector>
#include <string>

#include "Sensor.h"
#include "UnitCatuDaya.h"
#include "BufferMemoriLokal.h"
#include "SistemPeringatanDini.h"

class StasiunCuaca {
private:
    std::vector<Sensor*> daftarSensor_;

    UnitCatuDaya catuDaya_;
    BufferMemoriLokal buffer_;

    SistemPeringatanDini* peringatan_;

public:
    StasiunCuaca(
        SistemPeringatanDini* peringatan = nullptr
    );

    ~StasiunCuaca();

    void pasangSensor(Sensor* sensor);
    void lepasSensor(const std::string& idSensor);

    Sensor* cariSensorTerpasang(
        const std::string& idSensor
    ) const;

    void bacaSemua();
    void tampilkanRingkasan();
    void tampilkanRiwayat() const;
};

#endif
