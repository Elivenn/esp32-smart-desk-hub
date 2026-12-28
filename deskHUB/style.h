const char STYLE_CSS[] PROGMEM = R"rawliteral(
* {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
  font-family: "Segoe UI", system-ui, -apple-system, sans-serif;
}

body {
  min-height: 100vh;
  background: radial-gradient(circle at top, #13203a 0%, #0b1120 65%);
  color: #f1f5f9;
  display: flex;
  flex-direction: column;
  align-items: center;
  padding: 28px 16px 40px;
}

.topbar {
  text-align: center;
  margin-bottom: 24px;
}

.brand {
  display: inline-flex;
  align-items: center;
  gap: 10px;
}

.dot {
  width: 10px;
  height: 10px;
  border-radius: 50%;
  background: #f59e0b;
  box-shadow: 0 0 12px #f59e0b;
}

h1 {
  font-size: 1.65rem;
  font-weight: 800;
  letter-spacing: 2px;
  color: #f8fafc;
}

.subtitle {
  margin-top: 4px;
  font-size: 0.82rem;
  color: #94a3b8;
  letter-spacing: 0.5px;
}

.cards {
  display: grid;
  grid-template-columns: repeat(2, 330px);
  gap: 18px;
  justify-content: center;
  width: 100%;
  max-width: 700px;
}

.card {
  background: #162032;
  border: 1px solid #293548;
  border-radius: 16px;
  padding: 20px 22px;
  box-shadow: 0 10px 28px rgba(0, 0, 0, 0.35);
  display: flex;
  flex-direction: column;
  justify-content: space-between;
  gap: 14px;
}

.card-head {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

h2 {
  font-size: 0.92rem;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 1px;
  color: #cbd5e1;
}

.tag {
  font-size: 0.78rem;
  font-weight: 600;
  color: #94a3b8;
  background: #0f172a;
  padding: 4px 10px;
  border-radius: 999px;
  border: 1px solid #263247;
}

.badge {
  font-size: 0.75rem;
  font-weight: 700;
  letter-spacing: 0.8px;
  color: #f59e0b;
  background: rgba(245, 158, 11, 0.14);
  border: 1px solid rgba(245, 158, 11, 0.35);
  padding: 4px 12px;
  border-radius: 999px;
}

.big-clock {
  font-family: Consolas, "Courier New", monospace;
  font-size: 2.45rem;
  font-weight: 700;
  text-align: center;
  letter-spacing: 2px;
  color: #f8fafc;
  padding: 8px 0;
}

.big-clock.accent {
  color: #f59e0b;
}

.stats {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 10px;
}

.stat-box {
  background: #0f172a;
  border: 1px solid #243044;
  border-radius: 10px;
  padding: 10px 12px;
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 4px;
}

.stat-label {
  font-size: 0.7rem;
  text-transform: uppercase;
  letter-spacing: 0.8px;
  color: #94a3b8;
}

.stat-val {
  font-size: 1.15rem;
  font-weight: 700;
  color: #e2e8f0;
}

.meta {
  font-size: 0.85rem;
  color: #94a3b8;
  text-align: center;
}

.meta strong {
  color: #f8fafc;
}

.meta.left {
  text-align: left;
  font-size: 0.82rem;
}

a {
  text-decoration: none;
  display: block;
}

.btn-row {
  display: grid;
  gap: 10px;
}

.btn-row.three {
  grid-template-columns: repeat(3, 1fr);
}

.btn-row.two {
  grid-template-columns: repeat(2, 1fr);
}

.btn {
  width: 100%;
  padding: 10px 8px;
  border: none;
  border-radius: 10px;
  color: #f8fafc;
  font-size: 0.88rem;
  font-weight: 600;
  cursor: pointer;
  transition: transform 0.15s ease, filter 0.15s ease, background 0.15s ease;
}

.btn:hover {
  filter: brightness(1.12);
  transform: translateY(-1px);
}

.btn:active {
  transform: translateY(0);
}

.start { background: #10b981; }
.pause { background: #3b82f6; }
.reset { background: #ef4444; }
.send  { background: #f59e0b; color: #0b1120; }
.clear { background: #334155; color: #e2e8f0; }

.note-input {
  width: 100%;
  padding: 11px 12px;
  border-radius: 10px;
  border: 1px solid #334155;
  background: #0f172a;
  color: #f1f5f9;
  font-size: 0.9rem;
  outline: none;
  transition: border-color 0.2s;
}

.note-input::placeholder {
  color: #64748b;
}

.note-input:focus {
  border-color: #f59e0b;
}

.note-display {
  background: #0f172a;
  border: 1px solid #243044;
  border-left: 3px solid #f59e0b;
  border-radius: 10px;
  padding: 10px 12px;
  text-align: left;
}

.note-label {
  display: block;
  font-size: 0.68rem;
  text-transform: uppercase;
  letter-spacing: 0.8px;
  color: #94a3b8;
  margin-bottom: 4px;
}

.note-display p {
  font-size: 0.95rem;
  font-weight: 600;
  color: #f8fafc;
  word-break: break-word;
}

.menu-stack {
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.menu-btn {
  background: #1e293b;
  border: 1px solid #334155;
  color: #e2e8f0;
  padding: 11px 14px;
}

.menu-btn:hover {
  background: #273549;
  border-color: #f59e0b;
  color: #ffffff;
}

@media (max-width: 720px) {
  .cards {
    grid-template-columns: 1fr;
    max-width: 380px;
  }
}
)rawliteral";
