
#include <iostream>
#include <vector>
#include <string>

#include "include/SensorSuhu.h"
#include "include/SensorKelembaban.h"
#include "include/SensorTekanan.h"
#include "include/SensorKecepatanAngin.h"
#include "include/StasiunCuaca.h"
#include "include/SistemPeringatanDini.h"

using namespace std;

int main() {
    SistemPeringatanDini peringatan;

    SensorSuhu suhu("SHT-001", "Laboratorium");
    SensorKelembaban kelembaban("HUM-001", "Laboratorium");
    SensorTekanan tekanan("PRS-001", "Laboratorium");
    SensorKecepatanAngin angin("ANG-001", "Laboratorium");

    vector<Sensor*> sensorTersedia = {
        &suhu,
        &kelembaban,
        &tekanan,
        &angin
    };

    StasiunCuaca stasiun(&peringatan);

    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "       SISTEM STASIUN CUACA\n";
        cout << "====================================\n";
        cout << "1. Kelola Sensor\n";
        cout << "2. Baca Semua Sensor\n";
        cout << "3. Kalibrasi Sensor\n";
        cout << "4. Lihat Riwayat Pembacaan\n";
        cout << "5. Atur Ambang Batas\n";
        cout << "6. Tampilkan Ringkasan\n";
        cout << "0. Keluar\n";
        cout << "====================================\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {

        case 1: {
            int subPilihan;

            cout << "\n===== KELOLA SENSOR =====\n";
            cout << "1. Pasang Sensor\n";
            cout << "2. Lepas Sensor\n";
            cout << "3. Lihat Sensor Tersedia\n";
            cout << "Pilih: ";
            cin >> subPilihan;

            if (subPilihan == 1) {
                cout << "\n===== SENSOR TERSEDIA =====\n";

                for (size_t i = 0; i < sensorTersedia.size(); i++) {
                    cout << i + 1 << ". "
                         << sensorTersedia[i]->getId()
                         << " - "
                         << sensorTersedia[i]->getSatuan()
                         << endl;
                }

                int nomor;

                cout << "Pilih sensor yang ingin dipasang: ";
                cin >> nomor;

                if (nomor >= 1 &&
                    nomor <= static_cast<int>(sensorTersedia.size())) {

                    stasiun.pasangSensor(sensorTersedia[nomor - 1]);

                } else {
                    cout << "Pilihan sensor tidak valid!" << endl;
                }

            } else if (subPilihan == 2) {
                string idSensor;

                cout << "Masukkan ID sensor yang ingin dilepas: ";
                cin >> idSensor;

                stasiun.lepasSensor(idSensor);

            } else if (subPilihan == 3) {
                cout << "\n===== DAFTAR SENSOR TERSEDIA =====\n";

                for (Sensor* sensor : sensorTersedia) {
                    cout << "- " << sensor->getId()
                         << " | " << sensor->getSatuan()
                         << endl;
                }

            } else {
                cout << "Pilihan tidak valid!" << endl;
            }

            break;
        }

        case 2:
            stasiun.bacaSemua();
            break;

        case 3: {
            string idSensor;
            double offset;

            cout << "\n===== KALIBRASI SENSOR =====\n";
            cout << "Masukkan ID sensor: ";
            cin >> idSensor;

            Sensor* sensor = stasiun.cariSensorTerpasang(idSensor);

            if (sensor == nullptr) {
                cout << "Sensor tidak ditemukan atau belum terpasang!"
                     << endl;
                break;
            }

            cout << "Masukkan nilai offset: ";
            cin >> offset;

            if (sensor->kalibrasi(offset)) {
                cout << "Kalibrasi sensor berhasil." << endl;
            } else {
                cout << "Kalibrasi gagal! "
                     << "Offset harus antara -5 sampai 5."
                     << endl;
            }

            break;
        }

        case 4:
            stasiun.tampilkanRiwayat();
            break;

        case 5: {
            string idSensor;
            double nilaiAmbang;

            cout << "\n===== ATUR AMBANG BATAS =====\n";
            cout << "Masukkan ID sensor: ";
            cin >> idSensor;

            bool ditemukan = false;

            for (Sensor* sensor : sensorTersedia) {
                if (sensor->getId() == idSensor) {
                    ditemukan = true;
                    break;
                }
            }

            if (ditemukan) {
                cout << "Masukkan nilai ambang batas: ";
                cin >> nilaiAmbang;

                peringatan.setAmbang(idSensor, nilaiAmbang);

                cout << "Ambang batas berhasil diatur."
                     << endl;
            } else {
                cout << "Sensor tidak ditemukan!" << endl;
            }

            break;
        }

        case 6:
            stasiun.tampilkanRingkasan();
            break;

        case 0:
            cout << "\nProgram WeatherStation selesai."
                 << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
        }

    } while (pilihan != 0);

    return 0;
}
