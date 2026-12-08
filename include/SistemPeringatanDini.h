
#ifndef SISTEM_PERINGATAN_DINI_H
#define SISTEM_PERINGATAN_DINI_H

#include <string>
#include <map>

class SistemPeringatanDini {
private:
    std::map<std::string, double> ambang_;

public:
    void setAmbang(const std::string& idSensor, double nilaiAmbang);
    bool periksa(const std::string& idSensor, double nilai);
};

#endif
