const char MAIN_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 Desk Hub</title>
  <link rel="stylesheet" href="style.css">
</head>
<body>
  <header class="topbar">
    <div class="brand">
      <span class="dot"></span>
      <h1>DESK HUB</h1>
    </div>
    <p class="subtitle">ESP32 Smart Assistant</p>
  </header>

  <main class="cards">
    <!-- 1. Live Clock & Room Card -->
    <section class="card">
      <div class="card-head">
        <h2>Live Overview</h2>
        <span class="tag" id="date">%DATE%</span>
      </div>
      <div class="big-clock" id="time">%TIME%</div>
      <div class="stats">
        <div class="stat-box">
          <span class="stat-label">Temperature</span>
          <span class="stat-val" id="temp">%TEMP%</span>
        </div>
        <div class="stat-box">
          <span class="stat-label">Humidity</span>
          <span class="stat-val" id="hum">%HUM%</span>
        </div>
      </div>
    </section>

    <!-- 2. Pomodoro Card -->
    <section class="card">
      <div class="card-head">
        <h2>Pomodoro</h2>
        <span class="badge" id="pomoStatus">%POMODORO_STATUS%</span>
      </div>
      <div class="big-clock accent" id="pomoTime">%POMODORO_TIME%</div>
      <p class="meta">Completed sessions: <strong id="pomoCount">%POMODORO_COUNT%</strong></p>
      <div class="btn-row three">
        <a href="/startPomodoro"><button class="btn start">Start</button></a>
        <a href="/pausePomodoro"><button class="btn pause">Pause</button></a>
        <a href="/resetPomodoro"><button class="btn reset">Reset</button></a>
      </div>
    </section>

    <!-- 3. Quick Note Card -->
    <section class="card">
      <div class="card-head">
        <h2>OLED Note</h2>
        <span class="tag">Board</span>
      </div>
      <form action="/msg" id="msg">
        <input name="msg" type="text" placeholder="Type a note for OLED..." class="note-input" autocomplete="off">
      </form>
      <div class="btn-row two">
        <button type="submit" form="msg" class="btn send">Send</button>
        <a href="/clearMsg"><button class="btn clear">Clear</button></a>
      </div>
      <div class="note-display">
        <span class="note-label">Current Note</span>
        <p id="noteText">%MSG%</p>
      </div>
    </section>

    <!-- 4. OLED Screen Switcher Card -->
    <section class="card">
      <div class="card-head">
        <h2>OLED Display</h2>
        <span class="tag">Mode</span>
      </div>
      <p class="meta left">Choose which screen to show on the device:</p>
      <div class="menu-stack">
        <a href="/mainScreen"><button class="btn menu-btn">Home &amp; Clock</button></a>
        <a href="/pomodoroScreen"><button class="btn menu-btn">Pomodoro Timer</button></a>
        <a href="/noteScreen"><button class="btn menu-btn">Pinned Note</button></a>
      </div>
    </section>
  </main>

  <script src="script.js"></script>
</body>
</html>
)rawliteral";
