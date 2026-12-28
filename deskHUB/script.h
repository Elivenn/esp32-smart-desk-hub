const char SCRIPT_JS[] PROGMEM = R"rawliteral(
async function updateStatus() {
  const res = await fetch('/status');
  const data = await res.json();

  document.getElementById('time').textContent = data.time;
  document.getElementById('date').textContent = data.date;
  document.getElementById('temp').textContent = data.temp;
  document.getElementById('hum').textContent = data.hum;
  document.getElementById('pomoTime').textContent = data.pomoTime;
  document.getElementById('pomoStatus').textContent = data.pomoStatus;
  document.getElementById('pomoCount').textContent = data.pomoCount;
  document.getElementById('noteText').textContent = data.msg;
}

setInterval(updateStatus, 1000);
)rawliteral";