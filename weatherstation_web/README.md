# WeatherStation Web Dashboard

Frontend dashboard bergaya **Modern Editorial** dengan warna Navy dan Hijau.

## File
- `index.html`: struktur halaman.
- `style.css`: desain responsif.
- `app.js`: integrasi REST API dari frontend.

## Menjalankan
Buka folder melalui VS Code dan jalankan `index.html` dengan Live Server.

Saat API belum tersedia, dashboard sengaja menampilkan status Offline dan tanda `—`, bukan mengarang data sensor aktual.

## Kontrak API yang dibutuhkan

`GET /api/status`
```json
{"status":"online","active_sensors":4}
```

`GET /api/readings/latest`
```json
{"sensors":{
 "temperature":{"sensor_id":"SHT-001","value":28.5,"unit":"°C","status":"NORMAL"},
 "humidity":{"sensor_id":"HUM-001","value":60,"unit":"% RH","status":"NORMAL"},
 "pressure":{"sensor_id":"PRS-001","value":1013,"unit":"hPa","status":"NORMAL"},
 "wind":{"sensor_id":"ANG-001","value":5,"unit":"m/s","status":"NORMAL"}
}}
```

`GET /api/readings/history?limit=24`
```json
{"readings":[{"timestamp":"2026-12-08T10:30:10+07:00","sensor_id":"SHT-001","sensor_name":"Air temperature","value":28.5,"unit":"°C","location":"Area Terbuka","status":"NORMAL"}]}
```

`GET /api/alerts`
```json
{"alerts":[{"sensor_id":"SHT-001","message":"Suhu mencapai ambang batas","timestamp":"2026-12-08T10:30:10+07:00"}]}
```

## Catatan integrasi
Endpoint tersebut adalah kontrak yang perlu dibuat pada backend; program CLI yang sekarang belum otomatis menyediakan API. Backend harus memakai logika C++ WeatherStation yang sama. Jika API berada di domain berbeda, konfigurasi CORS atau reverse proxy. Ganti `API_BASE` di `app.js` jika alamat API bukan `/api`.
