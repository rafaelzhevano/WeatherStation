
#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <mutex>
#include <cmath>
#include <cstdlib>

#include "api/httplib.h"

#include "Sensor.h"
#include "SensorSuhu.h"
#include "SensorKelembaban.h"
#include "SensorTekanan.h"
#include "SensorKecepatanAngin.h"
#include "SistemPeringatanDini.h"

using namespace std;

struct DataPembacaan {
    string sensorId;
    string nama;
    string lokasi;
    double nilai;
    string satuan;
    string status;
    string waktu;
};

vector<DataPembacaan> riwayat;
vector<DataPembacaan> dataTerakhir;
vector<DataPembacaan> daftarPeringatan;

map<string, Sensor*> sensorTersedia;
vector<Sensor*> sensorAktif;
map<string, double> ambangBatas;

mutex dataMutex;

string waktuSekarang() {
    time_t sekarang = time(nullptr);
    tm waktu;

#ifdef _WIN32
    localtime_s(&waktu, &sekarang);
#else
    localtime_r(&sekarang, &waktu);
#endif

    stringstream ss;
    ss << put_time(&waktu, "%Y-%m-%dT%H:%M:%S");
    ss << "+07:00";

    return ss.str();
}

string escapeJSON(const string& teks) {
    string hasil;

    for (char c : teks) {
        switch (c) {
            case '"': hasil += "\\\""; break;
            case '\\': hasil += "\\\\"; break;
            case '\n': hasil += "\\n"; break;
            case '\r': hasil += "\\r"; break;
            case '\t': hasil += "\\t"; break;
            default: hasil += c;
        }
    }

    return hasil;
}

string formatAngka(double nilai) {
    stringstream ss;
    ss << fixed << setprecision(2) << nilai;
    return ss.str();
}

string namaSensor(const string& id) {
    if (id == "SHT-001") return "Air temperature";
    if (id == "HUM-001") return "Humidity";
    if (id == "PRS-001") return "Air pressure";
    if (id == "ANG-001") return "Wind speed";
    return "Unknown sensor";
}

string kunciSensor(const string& id) {
    if (id == "SHT-001") return "temperature";
    if (id == "HUM-001") return "humidity";
    if (id == "PRS-001") return "pressure";
    if (id == "ANG-001") return "wind";
    return "unknown";
}

string buatJSONPembacaan(const DataPembacaan& data) {
    stringstream ss;

    ss << "{"
       << "\"timestamp\":\"" << escapeJSON(data.waktu) << "\","
       << "\"sensor_id\":\"" << escapeJSON(data.sensorId) << "\","
       << "\"sensor_name\":\"" << escapeJSON(data.nama) << "\","
       << "\"value\":" << formatAngka(data.nilai) << ","
       << "\"unit\":\"" << escapeJSON(data.satuan) << "\","
       << "\"location\":\"" << escapeJSON(data.lokasi) << "\","
       << "\"status\":\"" << data.status << "\""
       << "}";

    return ss.str();
}

void kirimJSON(
    httplib::Response& res,
    const string& isi,
    int status = 200
) {
    res.status = status;
    res.set_content(isi, "application/json");
}

bool sensorTerpasang(const string& id) {
    for (Sensor* sensor : sensorAktif) {
        if (sensor->getId() == id) {
            return true;
        }
    }

    return false;
}

int main() {
    // Membuat objek sensor
    SensorSuhu suhu("SHT-001", "Laboratorium");
    SensorKelembaban kelembaban("HUM-001", "Laboratorium");
    SensorTekanan tekanan("PRS-001", "Laboratorium");
    SensorKecepatanAngin angin("ANG-001", "Laboratorium");

    // Daftar sensor yang tersedia
    sensorTersedia = {
        {"SHT-001", &suhu},
        {"HUM-001", &kelembaban},
        {"PRS-001", &tekanan},
        {"ANG-001", &angin}
    };

    // Awalnya semua sensor terpasang
    sensorAktif = {
        &suhu,
        &kelembaban,
        &tekanan,
        &angin
    };

    // Ambang batas awal
    ambangBatas = {
        {"SHT-001", 35.0},
        {"HUM-001", 85.0},
        {"PRS-001", 1025.0},
        {"ANG-001", 15.0}
    };

    SistemPeringatanDini peringatan;

    for (const auto& item : ambangBatas) {
        peringatan.setAmbang(item.first, item.second);
    }

    httplib::Server server;

    server.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    server.Options("/api/.*",
        [](const httplib::Request&, httplib::Response& res) {
            res.status = 204;
        }
    );

    // =====================================
    // STATUS SERVER
    // =====================================

    server.Get("/api/status",
        [&](const httplib::Request&, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            string json =
                "{\"status\":\"online\",\"active_sensors\":" +
                to_string(sensorAktif.size()) + "}";

            kirimJSON(res, json);
        }
    );

    // =====================================
    // DAFTAR SENSOR
    // =====================================

    server.Get("/api/sensors",
        [&](const httplib::Request&, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            stringstream json;
            json << "{\"sensors\":[";

            bool pertama = true;

            for (const auto& item : sensorTersedia) {
                Sensor* sensor = item.second;

                if (!pertama) json << ",";
                pertama = false;

                json << "{"
                     << "\"sensor_id\":\"" << sensor->getId() << "\","
                     << "\"name\":\"" << namaSensor(sensor->getId()) << "\","
                     << "\"unit\":\"" << escapeJSON(sensor->getSatuan()) << "\","
                     << "\"location\":\"" << escapeJSON(sensor->getLokasi()) << "\","
                     << "\"installed\":"
                     << (sensorTerpasang(sensor->getId()) ? "true" : "false")
                     << ",\"threshold\":"
                     << formatAngka(ambangBatas[sensor->getId()])
                     << "}";
            }

            json << "]}";

            kirimJSON(res, json.str());
        }
    );

    // =====================================
    // MEMASANG SENSOR
    // POST /api/sensors/install
    // Parameter: id
    // =====================================

    server.Post("/api/sensors/install",
        [&](const httplib::Request& req, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            if (!req.has_param("id")) {
                kirimJSON(res, "{\"message\":\"ID sensor wajib diisi\"}", 400);
                return;
            }

            string id = req.get_param_value("id");

            auto ditemukan = sensorTersedia.find(id);

            if (ditemukan == sensorTersedia.end()) {
                kirimJSON(res, "{\"message\":\"Sensor tidak ditemukan\"}", 404);
                return;
            }

            if (sensorTerpasang(id)) {
                kirimJSON(res, "{\"message\":\"Sensor sudah terpasang\"}", 409);
                return;
            }

            sensorAktif.push_back(ditemukan->second);

            kirimJSON(res,
                "{\"success\":true,\"message\":\"Sensor berhasil dipasang\"}"
            );
        }
    );

    // =====================================
    // MELEPAS SENSOR
    // POST /api/sensors/remove
    // Parameter: id
    // =====================================

    server.Post("/api/sensors/remove",
        [&](const httplib::Request& req, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            if (!req.has_param("id")) {
                kirimJSON(res, "{\"message\":\"ID sensor wajib diisi\"}", 400);
                return;
            }

            string id = req.get_param_value("id");

            auto ditemukan = find_if(
                sensorAktif.begin(),
                sensorAktif.end(),
                [&](Sensor* sensor) {
                    return sensor->getId() == id;
                }
            );

            if (ditemukan == sensorAktif.end()) {
                kirimJSON(res, "{\"message\":\"Sensor belum terpasang\"}", 404);
                return;
            }

            sensorAktif.erase(ditemukan);

            dataTerakhir.erase(
                remove_if(
                    dataTerakhir.begin(),
                    dataTerakhir.end(),
                    [&](const DataPembacaan& data) {
                        return data.sensorId == id;
                    }
                ),
                dataTerakhir.end()
            );

            daftarPeringatan.erase(
                remove_if(
                    daftarPeringatan.begin(),
                    daftarPeringatan.end(),
                    [&](const DataPembacaan& data) {
                        return data.sensorId == id;
                    }
                ),
                daftarPeringatan.end()
            );

            kirimJSON(res,
                "{\"success\":true,\"message\":\"Sensor berhasil dilepas\"}"
            );
        }
    );

    // =====================================
    // KALIBRASI SENSOR
    // POST /api/sensors/calibrate
    // Parameter: id, offset
    // =====================================

    server.Post("/api/sensors/calibrate",
        [&](const httplib::Request& req, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            if (!req.has_param("id") || !req.has_param("offset")) {
                kirimJSON(res,
                    "{\"message\":\"ID dan offset wajib diisi\"}", 400);
                return;
            }

            string id = req.get_param_value("id");
            double offset;

            try {
                offset = stod(req.get_param_value("offset"));
            } catch (...) {
                kirimJSON(res,
                    "{\"message\":\"Nilai offset tidak valid\"}", 400);
                return;
            }

            if (!isfinite(offset)) {
                kirimJSON(res,
                    "{\"message\":\"Nilai offset tidak valid\"}", 400);
                return;
            }

            if (!sensorTerpasang(id)) {
                kirimJSON(res,
                    "{\"message\":\"Sensor belum terpasang\"}", 404);
                return;
            }

            Sensor* sensor = sensorTersedia[id];

            if (!sensor->kalibrasi(offset)) {
                kirimJSON(res,
                    "{\"message\":\"Kalibrasi ditolak oleh sensor\"}", 400);
                return;
            }

            kirimJSON(res,
                "{\"success\":true,\"message\":\"Kalibrasi berhasil\"}"
            );
        }
    );

    // =====================================
    // MENGATUR AMBANG BATAS
    // POST /api/sensors/threshold
    // Parameter: id, value
    // =====================================

    server.Post("/api/sensors/threshold",
        [&](const httplib::Request& req, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            if (!req.has_param("id") || !req.has_param("value")) {
                kirimJSON(res,
                    "{\"message\":\"ID dan nilai ambang wajib diisi\"}", 400);
                return;
            }

            string id = req.get_param_value("id");
            double nilai;

            try {
                nilai = stod(req.get_param_value("value"));
            } catch (...) {
                kirimJSON(res,
                    "{\"message\":\"Nilai ambang tidak valid\"}", 400);
                return;
            }

            if (!isfinite(nilai)) {
                kirimJSON(res,
                    "{\"message\":\"Nilai ambang tidak valid\"}", 400);
                return;
            }

            if (sensorTersedia.find(id) == sensorTersedia.end()) {
                kirimJSON(res,
                    "{\"message\":\"Sensor tidak ditemukan\"}", 404);
                return;
            }

            ambangBatas[id] = nilai;
            peringatan.setAmbang(id, nilai);

            kirimJSON(res,
                "{\"success\":true,\"message\":\"Ambang batas berhasil diubah\"}"
            );
        }
    );

    // =====================================
    // PEMBACAAN SENSOR TERBARU
    // =====================================

    server.Get("/api/readings/latest",
        [&](const httplib::Request&, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            dataTerakhir.clear();
            daftarPeringatan.clear();

            stringstream json;
            json << "{\"sensors\":{";

            bool pertama = true;

            for (Sensor* sensor : sensorAktif) {
                double nilai = sensor->bacaNilai();

                bool alert = peringatan.periksa(
                    sensor->getId(), nilai
                );

                DataPembacaan data = {
                    sensor->getId(),
                    namaSensor(sensor->getId()),
                    sensor->getLokasi(),
                    nilai,
                    sensor->getSatuan(),
                    alert ? "ALERT" : "NORMAL",
                    waktuSekarang()
                };

                dataTerakhir.push_back(data);
                riwayat.push_back(data);

                if (alert) {
                    daftarPeringatan.push_back(data);
                }

                if (!pertama) json << ",";
                pertama = false;

                json << "\"" << kunciSensor(sensor->getId()) << "\":{"
                     << "\"sensor_id\":\"" << data.sensorId << "\","
                     << "\"value\":" << formatAngka(data.nilai) << ","
                     << "\"unit\":\"" << escapeJSON(data.satuan) << "\","
                     << "\"status\":\"" << data.status << "\""
                     << "}";
            }

            json << "}}";

            kirimJSON(res, json.str());
        }
    );

    // =====================================
    // RIWAYAT PEMBACAAN
    // =====================================

    server.Get("/api/readings/history",
        [&](const httplib::Request& req, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            int limit = 24;

            if (req.has_param("limit")) {
                try {
                    limit = stoi(req.get_param_value("limit"));
                } catch (...) {
                    limit = 24;
                }
            }

            limit = max(1, min(limit, 500));

            stringstream json;
            json << "{\"readings\":[";

            size_t mulai = riwayat.size() > (size_t)limit
                ? riwayat.size() - limit
                : 0;

            for (size_t i = mulai; i < riwayat.size(); i++) {
                if (i > mulai) json << ",";
                json << buatJSONPembacaan(riwayat[i]);
            }

            json << "]}";

            kirimJSON(res, json.str());
        }
    );

    // =====================================
    // DAFTAR PERINGATAN
    // =====================================

    server.Get("/api/alerts",
        [&](const httplib::Request&, httplib::Response& res) {
            lock_guard<mutex> lock(dataMutex);

            stringstream json;
            json << "{\"alerts\":[";

            for (size_t i = 0; i < daftarPeringatan.size(); i++) {
                const auto& d = daftarPeringatan[i];

                if (i > 0) json << ",";

                json << "{"
                     << "\"sensor_id\":\"" << d.sensorId << "\","
                     << "\"message\":\""
                     << escapeJSON(d.nama + " melewati ambang batas")
                     << "\","
                     << "\"timestamp\":\"" << d.waktu << "\""
                     << "}";
            }

            json << "]}";

            kirimJSON(res, json.str());
        }
    );

    // =====================================
    // MENJALANKAN SERVER
    // =====================================

    
    cout << "====================================\n";
    cout << "     WEATHER STATION API SERVER\n";
    cout << "====================================\n";

    // Mengambil port dari environment Render
    const char* portEnv = getenv("PORT");
    int port = portEnv ? stoi(portEnv) : 8080;

    cout << "Server berjalan pada port: " << port << "\n";
    cout << "Fitur pengelolaan sensor tersedia.\n";
    cout << "Tekan Ctrl + C untuk menghentikan.\n";
    cout << "====================================\n";


    server.listen("0.0.0.0", 8080);

    return 0;
}
