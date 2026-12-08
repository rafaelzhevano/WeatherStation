
#ifndef SENSOR_H
#define SENSOR_H

#include <string>

class Sensor {
protected:
    std::string id;
    std::string lokasi;

private:
    double offset_;

public:
    Sensor(std::string id, std::string lokasi);
    virtual ~Sensor();

    virtual double bacaNilai() = 0;
    virtual std::string getSatuan() = 0;
    virtual bool kalibrasi(double offset) = 0;

    std::string getId() const;
    std::string getLokasi() const;

protected:
    void terapkanOffset(double nilai);
    double getOffset() const;
};

#endif
