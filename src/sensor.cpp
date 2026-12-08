
#include "../include/Sensor.h"

Sensor::Sensor(std::string id, std::string lokasi) {
    this->id = id;
    this->lokasi = lokasi;
    this->offset_ = 0.0;
}

Sensor::~Sensor() {
}

std::string Sensor::getId() const {
    return id;
}

std::string Sensor::getLokasi() const {
    return lokasi;
}

void Sensor::terapkanOffset(double nilai) {
    offset_ = nilai;
}

double Sensor::getOffset() const {
    return offset_;
}
