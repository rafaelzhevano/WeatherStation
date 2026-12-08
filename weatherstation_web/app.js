
const API_BASE = "http://192.168.1.9:8080/api";

const sensors = [
    ["temperature", "SHT-001", "temperature", "temperature-state", "°C"],
    ["humidity", "HUM-001", "humidity", "humidity-state", "% RH"],
    ["pressure", "PRS-001", "pressure", "pressure-state", "hPa"],
    ["wind", "ANG-001", "wind", "wind-state", "m/s"]
];

const sensorNames = {
    "SHT-001": "Suhu Udara",
    "HUM-001": "Kelembapan Udara",
    "PRS-001": "Tekanan Udara",
    "ANG-001": "Kecepatan Angin"
};

const $ = id => document.getElementById(id);

const esc = s => String(s ?? "—").replace(/[&<>"']/g, c => ({
    "&": "&amp;",
    "<": "&lt;",
    ">": "&gt;",
    '"': "&quot;",
    "'": "&#39;"
}[c]));

function translateStatus(status) {
    const value = String(status || "NORMAL").toUpperCase();

    const translations = {
        "NORMAL": "NORMAL",
        "ALERT": "PERINGATAN",
        "WARNING": "PERINGATAN",
        "ANOMALI": "ANOMALI",
        "NOT INSTALLED": "TIDAK TERPASANG",
        "OFFLINE": "LURING"
    };

    return translations[value] || value;
}

function toast(msg, error = false) {
    const el = $("toast");
    el.textContent = msg;
    el.classList.toggle("error", error);
    el.classList.add("show");

    clearTimeout(toast.timer);
    toast.timer = setTimeout(() => el.classList.remove("show"), 3000);
}

function connection(ok) {
    $("connection").classList.toggle("connected", ok);

    $("connection").querySelector("b").textContent =
        ok ? "Terhubung" : "Luring";

    $("connection").querySelector("small").textContent =
        ok ? "BACKEND TERHUBUNG" : "API BELUM TERHUBUNG";

    $("side-status").textContent =
        ok ? "Sistem terhubung" : "Menunggu koneksi API";

    $("station-status").textContent =
        ok ? "Beroperasi" : "Menunggu data";
}

async function request(path, options = {}) {
    const r = await fetch(API_BASE + path, {
        cache: "no-store",
        ...options,
        headers: {
            Accept: "application/json",
            ...(options.headers || {})
        }
    });

    const d = await r.json();

    if (!r.ok) {
        throw Error(d.message || "Kesalahan API " + r.status);
    }

    return d;
}

const get = path => request(path);

const post = (path, values) => request(path, {
    method: "POST",
    headers: {
        "Content-Type": "application/x-www-form-urlencoded"
    },
    body: new URLSearchParams(values)
});

function draw(values) {
    const line = $("line");
    const area = $("area");
    const point = $("point");

    if (!values.length) {
        $("chart-empty").style.display = "block";
        return;
    }

    $("chart-empty").style.display = "none";

    const pts = values.slice(-24).map((v, i, a) => [
        i / (Math.max(1, a.length - 1)) * 680,
        169 - (Math.max(20, Math.min(35, v)) - 20) / 15 * 159
    ]);

    const d = pts.map((p, i) =>
        (i ? "L" : "M") +
        p[0].toFixed(1) + " " +
        p[1].toFixed(1)
    ).join(" ");

    line.setAttribute("d", d);

    area.setAttribute(
        "d",
        d + " L" + pts.at(-1)[0] +
        " 169 L" + pts[0][0] + " 169 Z"
    );

    point.setAttribute("cx", pts.at(-1)[0]);
    point.setAttribute("cy", pts.at(-1)[1]);
}

function renderLatest(data) {
    const rows = data.sensors || {};
    let count = 0;

    sensors.forEach(([key, id, valueId, stateId]) => {
        const row = rows[key];

        if (row && row.value != null) {
            count++;

            $(valueId).textContent = Number(row.value).toFixed(2);

            $(stateId).textContent = translateStatus(row.status);
        } else {
            $(valueId).textContent = "—";
            $(stateId).textContent = "TIDAK TERPASANG";
        }
    });

    $("active-sensors").textContent = count;
}

function renderHistory(data) {
    const rows = data.readings || data || [];

    if (!Array.isArray(rows) || !rows.length) {
        $("history-body").innerHTML =
            '<tr><td colspan="5" class="empty">Belum ada riwayat pembacaan.</td></tr>';

        draw([]);
        return;
    }

    $("history-body").innerHTML = rows.slice(0, 8).map(r => {
        const sensor = sensors.find(s => s[1] === r.sensor_id);

        const time = r.timestamp
            ? new Date(r.timestamp).toLocaleTimeString("id-ID")
            : r.time || "—";

        const name = sensorNames[r.sensor_id] || r.sensor_name || "Sensor";

        return `
        <tr>
            <td>${esc(time)}</td>
            <td>
                ${esc(r.sensor_id)}
                <br><small>${esc(name)}</small>
            </td>
            <td>
                <b>${esc(Number(r.value).toFixed(2))} ${esc(r.unit || sensor?.[4] || "")}</b>
            </td>
            <td>${esc(r.location)}</td>
            <td>${esc(translateStatus(r.status))}</td>
        </tr>`;
    }).join("");

    draw(
        rows.filter(r => r.sensor_id === "SHT-001")
            .map(r => Number(r.value))
            .filter(Number.isFinite)
            .reverse()
    );
}

function renderAlerts(data) {
    const rows = data.alerts || data || [];

    $("alert-count").textContent = rows.length;

    $("alert-list").innerHTML = rows.length
        ? rows.slice(0, 4).map(a => {
            const name = sensorNames[a.sensor_id] || a.sensor_id || "Sensor";

            const message = a.sensor_id
                ? name + " melewati ambang batas."
                : a.message || "Terdapat peringatan sistem.";

            return `
            <div class="alert-item">
                <div>
                    <b>${esc(message)}</b>
                    <small>
                        ${esc(a.timestamp
                            ? new Date(a.timestamp).toLocaleString("id-ID")
                            : "Peringatan sistem")}
                    </small>
                </div>
            </div>`;
        }).join("")
        : '<p class="empty">Tidak ada peringatan aktif.</p>';
}

function renderManagement(data) {
    const rows = data.sensors || [];

    if (!rows.length) {
        $("sensor-management-list").innerHTML =
            '<p class="empty">Belum ada sensor yang tersedia.</p>';
        return;
    }

    $("sensor-management-list").innerHTML = rows.map(s => {
        const name = sensorNames[s.sensor_id] || s.name;

        return `
        <article class="manage-card">

            <div class="manage-head">
                <div>
                    <span class="manage-id">${esc(s.sensor_id)}</span>
                    <h3>${esc(name)}</h3>
                    <p>${esc(s.location)} · ${esc(s.unit)}</p>
                </div>

                <span class="status-pill ${s.installed ? "installed" : "removed"}">
                    ${s.installed ? "TERPASANG" : "TIDAK TERPASANG"}
                </span>
            </div>

            <div class="manage-actions">
                <button
                    class="action-button ${s.installed ? "danger" : "primary"}"
                    data-action="${s.installed ? "remove" : "install"}"
                    data-id="${esc(s.sensor_id)}">

                    ${s.installed ? "Lepas Sensor" : "Pasang Sensor"}

                </button>
            </div>

            <div class="manage-settings">

                <form class="control-form"
                    data-action="calibrate"
                    data-id="${esc(s.sensor_id)}">

                    <label>
                        Kalibrasi (Offset)
                        <small>Rentang -5 sampai +5</small>
                    </label>

                    <div class="form-line">
                        <input
                            name="offset"
                            type="number"
                            step="0.1"
                            min="-5"
                            max="5"
                            placeholder="Contoh: 1.5"
                            ${s.installed ? "" : "disabled"}>

                        <button type="submit" ${s.installed ? "" : "disabled"}>
                            Terapkan
                        </button>
                    </div>
                </form>

                <form class="control-form"
                    data-action="threshold"
                    data-id="${esc(s.sensor_id)}">

                    <label>
                        Ambang Batas
                        <small>Nilai pemicu peringatan</small>
                    </label>

                    <div class="form-line">
                        <input
                            name="value"
                            type="number"
                            step="0.1"
                            value="${Number(s.threshold).toFixed(1)}"
                            required>

                        <button type="submit">Simpan</button>
                    </div>
                </form>

            </div>
        </article>`;
    }).join("");
}

async function loadManagement() {
    try {
        renderManagement(await get("/sensors"));

        $("management-message").textContent =
            "Daftar sensor berhasil dimuat.";

        $("management-message").className =
            "management-message success";

    } catch (e) {
        $("management-message").textContent =
            "Gagal memuat daftar sensor: " + e.message;

        $("management-message").className =
            "management-message failure";
    }
}

async function refresh() {
    try {
        const [latest, history, alerts, status] = await Promise.all([
            get("/readings/latest"),
            get("/readings/history?limit=24"),
            get("/alerts"),
            get("/status")
        ]);

        renderLatest(latest);
        renderHistory(history);
        renderAlerts(alerts);

        if (status.active_sensors != null) {
            $("active-sensors").textContent = status.active_sensors;
        }

        connection(true);

        $("updated").textContent =
            "Diperbarui " + new Date().toLocaleTimeString("id-ID");

    } catch (e) {
        connection(false);
        $("updated").textContent = "Menunggu backend";

        console.info("WeatherStation API:", e.message);
    }
}

// Pengelolaan pemasangan dan pelepasan sensor
$("sensor-management-list").addEventListener("click", async e => {
    const b = e.target.closest("button[data-action]");

    if (!b) return;

    const { action, id } = b.dataset;

    const question = action === "remove"
        ? "Lepas sensor " + id + "?"
        : "Pasang sensor " + id + "?";

    if (!confirm(question)) return;

    b.disabled = true;

    try {
        const d = await post("/sensors/" + action, { id });

        toast(d.message || "Perubahan berhasil dilakukan.");

        await loadManagement();
        await refresh();

    } catch (err) {
        toast(err.message, true);
        b.disabled = false;
    }
});

// Kalibrasi dan pengaturan ambang batas
$("sensor-management-list").addEventListener("submit", async e => {
    const f = e.target.closest("form[data-action]");

    if (!f) return;

    e.preventDefault();

    const action = f.dataset.action;
    const id = f.dataset.id;

    const field = action === "calibrate" ? "offset" : "value";
    const n = Number(new FormData(f).get(field));

    if (!Number.isFinite(n)) {
        toast("Masukkan angka yang valid.", true);
        return;
    }

    if (action === "calibrate" && (n < -5 || n > 5)) {
        toast("Offset harus berada di antara -5 sampai +5.", true);
        return;
    }

    const b = f.querySelector("button[type=submit]");
    b.disabled = true;

    try {
        const d = await post("/sensors/" + action, {
            id,
            [field]: String(n)
        });

        toast(d.message || (
            action === "calibrate"
                ? "Kalibrasi berhasil diterapkan."
                : "Ambang batas berhasil diubah."
        ));

        await loadManagement();
        await refresh();

    } catch (err) {
        toast(err.message, true);

    } finally {
        b.disabled = false;
    }
});

// Inisialisasi website
$("date").textContent = new Date().toLocaleDateString("id-ID", {
    day: "2-digit",
    month: "long",
    year: "numeric"
});

$("refresh").addEventListener("click", () => {
    refresh();
    loadManagement();
});

$("reload-sensors").addEventListener("click", loadManagement);

refresh();
loadManagement();

setInterval(refresh, 10000);
setInterval(loadManagement, 30000);
