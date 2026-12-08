
#ifndef BUFFER_MEMORI_LOKAL_H
#define BUFFER_MEMORI_LOKAL_H

#include <string>
#include <vector>

class BufferMemoriLokal {
private:
    std::vector<std::string> riwayat_;

public:
    void simpan(const std::string& data);
    const std::vector<std::string>& ambilRiwayat() const;
    int jumlah() const;
};

#endif
