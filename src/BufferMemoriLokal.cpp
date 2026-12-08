
#include "../include/BufferMemoriLokal.h"

void BufferMemoriLokal::simpan(const std::string& data) {
    riwayat_.push_back(data);
}

const std::vector<std::string>& BufferMemoriLokal::ambilRiwayat() const {
    return riwayat_;
}

int BufferMemoriLokal::jumlah() const {
    return static_cast<int>(riwayat_.size());
}

