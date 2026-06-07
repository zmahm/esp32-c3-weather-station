const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32-C3 Weather Station</title>
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght=300;400;600&display=swap" rel="stylesheet">
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <style>
        :root {
            --bg-color: rgb(15, 23, 42);
            --card-bg: rgba(30, 41, 59, 0.7);
            --text-main: rgb(248, 250, 252);
            --text-sub: rgb(148, 163, 184);
            --accent-temp: rgb(244, 63, 94);
            --accent-press: rgb(56, 189, 248);
        }
        * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Inter', sans-serif; }
        body { background: var(--bg-color); color: var(--text-main); padding: 20px; display: flex; flex-direction: column; align-items: center; min-height: 100vh; }
        header { margin-bottom: 30px; text-align: center; }
        header h1 { font-weight: 600; font-size: 2rem; letter-spacing: -0.5px; }
        header p { color: var(--text-sub); margin-top: 5px; }
        .container { width: 100%; max-width: 900px; display: grid; gap: 20px; }
        .grid-cards { display: grid; grid-template-columns: repeat(auto-fit, minmax(240px, 1fr)); gap: 20px; }
        .card { background: var(--card-bg); border: 1px solid rgba(255,255,255,0.05); border-radius: 16px; padding: 24px; backdrop-filter: blur(12px); box-shadow: 0 4px 30px rgba(0,0,0,0.2); }
        .card-title { font-size: 0.85rem; text-transform: uppercase; letter-spacing: 1px; color: var(--text-sub); margin-bottom: 10px; font-weight: 600; }
        .card-value { font-size: 2.5rem; font-weight: 300; }
        .temp-val { color: var(--accent-temp); }
        .press-val { color: var(--accent-press); }
        .chart-card { width: 100%; height: 350px; position: relative; }
    </style>
</head>
<body>
    <header>
        <h1>ESP32-C3 Climate Dashboard</h1>
        <p>Live Asynchronous Telemetry via Access Point</p>
    </header>
    <div class="container">
        <div class="grid-cards">
            <div class="card">
                <div class="card-title">Temperature</div>
                <div class="card-value temp-val"><span id="temp">--</span> &deg;C</div>
            </div>
            <div class="card">
                <div class="card-title">Atmospheric Pressure</div>
                <div class="card-value press-val"><span id="press">--</span> hPa</div>
            </div>
        </div>
        <div class="card chart-card">
            <canvas id="liveChart"></canvas>
        </div>
    </div>
    <script>
        const ctx = document.getElementById('liveChart').getContext('2d');
        const maxPoints = 20;
        const chartData = {
            labels: [],
            datasets: [
                { label: 'Temp (C)', borderColor: 'rgb(244,63,94)', backgroundColor: 'rgba(244,63,94,0.1)', data: [], yAxisID: 'y' },
                { label: 'Pressure (hPa)', borderColor: 'rgb(56,189,248)', backgroundColor: 'rgba(56,189,248,0.1)', data: [], yAxisID: 'y1' }
            ]
        };
        const config = {
            type: 'line',
            data: chartData,
            options: {
                responsive: true,
                maintainAspectRatio: false,
                scales: {
                    y: { type: 'linear', display: true, position: 'left', grid: { color: 'rgba(255,255,255,0.05)' }, ticks: { color: 'rgb(148,163,184)' } },
                    y1: { type: 'linear', display: true, position: 'right', grid: { drawOnChartArea: false }, ticks: { color: 'rgb(148,163,184)' } }
                },
                plugins: { legend: { labels: { color: 'rgb(248,250,252)' } } }
            }
        };
        const liveChart = new Chart(ctx, config);

        setInterval(function() {
            fetch('/data')
                .then(function(res) { return res.json(); })
                .then(function(data) {
                    document.getElementById('temp').innerText = data.temperature;
                    document.getElementById('press').innerText = data.pressure;
                    let now = new Date().toLocaleTimeString();
                    if (chartData.labels.length >= maxPoints) {
                        chartData.labels.shift();
                        chartData.datasets[0].data.shift();
                        chartData.datasets[1].data.shift();
                    }
                    chartData.labels.push(now);
                    chartData.datasets[0].data.push(data.temperature);
                    chartData.datasets[1].data.push(data.pressure);
                    liveChart.update();
                })
                .catch(function(err) { console.error(err); });
        }, 3000);
    </script>
</body>
</html>
)rawliteral";