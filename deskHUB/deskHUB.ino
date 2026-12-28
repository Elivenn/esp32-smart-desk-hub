#include "index.h"
#include "style.h"
#include "script.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <WebServer.h>
#include <time.h>
#include <DHT.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

DHT dht(4, DHT11);
WebServer server(80);

#define BUZZER 27
#define BUTTON 32

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Time variables
unsigned long previousTime = 0;
char timeStr[9] = "00:00:00";
char dateStr[11] = "00.00.0000";

// DHT variables
float temp = 0;
float hum = 0;
unsigned long previousTimeDHT = 0;

// Multiscreen variables
int screen = 0;
String note = "No notes yet";

// Pomodoro & button variables
int workDuration = 1500;
int breakDuration = 300;
int remainingTime = workDuration;
int totalTime = workDuration;
bool isRunning = false;
bool isBreak = false;
int pomodoroCount = 0;
bool buttonPressed = false;
unsigned long pressStartTime = 0;
bool longPressHandled = false;

void homePage(){
  String html = MAIN_PAGE;
  html.replace("%TIME%", String(timeStr));
  html.replace("%DATE%", String(dateStr));
  html.replace("%TEMP%", String(temp, 1) + "&deg;C");
  html.replace("%HUM%", String(hum, 0) + "%");
  char pomoStr[6];
  sprintf(pomoStr, "%02d:%02d", remainingTime / 60, remainingTime % 60);
  html.replace("%POMODORO_TIME%", String(pomoStr));
  html.replace("%POMODORO_STATUS%", getPomodoroStatus());
  html.replace("%POMODORO_COUNT%", String(pomodoroCount));
  html.replace("%MSG%", note);

  server.send(200, "text/html", html);
}

void sendCSS() {
  server.send(200, "text/css", STYLE_CSS);
}

void sendJS(){
  server.send(200, "application/javascript", SCRIPT_JS);
}

void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void showIP(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(4, 4);
  display.println("WiFi successful!");
  display.setCursor(4, 28);
  display.print("IP: ");
  display.println(WiFi.localIP());
  display.display();
}

void showMenuScreen(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 20);
  display.println("1- Home");
  display.setCursor(20, 32);
  display.println("2- Pomodoro");
  display.setCursor(20, 44);
  display.println("3- Note");
  display.display();
}

void showMainScreen(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(4, 4);
  display.print("DESK HUB  ");
  display.print(dateStr);
  display.drawFastHLine(0, 15, 128, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(20, 22);
  display.println(timeStr);
  display.setTextSize(1);
  display.setCursor(20,48);
  display.printf("T: %.1fC  H: %.0f%%", temp, hum);
  display.display();
}

String getPomodoroStatus(){
  if(isRunning){
    if(isBreak){
      return "BREAK";
    }else{
      return "FOCUS";
    }
  }else{
    if(remainingTime < totalTime){
      return "PAUSED";
    }else{
      return "READY";
    }
  }
}

void showPomodoroScreen(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(36, 4);
  display.printf("POMODORO-%d", pomodoroCount);
  display.drawFastHLine(0, 15, 128, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(34, 22);

  int remainingMinute = remainingTime / 60;
  int remainingSecond = remainingTime % 60;

  display.printf("%02d:%02d", remainingMinute, remainingSecond);
  display.setTextSize(1);
  display.setCursor(48, 42);
  display.println(getPomodoroStatus());

  int progressBar = ((totalTime - remainingTime) * 108) / totalTime;
  display.drawRect(10, 54, 108, 8, SSD1306_WHITE);
  display.fillRect(10, 54, progressBar, 8, SSD1306_WHITE);
  display.display();
}

void showNoteScreen(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(52, 4);
  display.println("NOTE");
  display.drawFastHLine(0, 15, 128, SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println(note);
  display.display();
}

void showScreen(int screen){
  switch(screen){
    case 0:
      showMenuScreen();
      break;
    case 1:
      showMainScreen();
      break;
    case 2:
      showPomodoroScreen();
      break;
    case 3:
      showNoteScreen();
      break;
  }
}

void goMainScreen(){
  screen = 1;
  showScreen(screen);
  goHome();
}

void goPomodoroScreen(){
  screen = 2;
  showScreen(screen);
  goHome();
}

void goNoteScreen(){
  screen = 3;
  showScreen(screen);
  goHome();
}

void getMessage(){
  String message = server.arg("msg");
  if (message != ""){
    screen = 3;
    note = message;
    tone(BUZZER, 1200, 150);
    showScreen(screen);
  }
  goHome();
}

void clearMessage(){
  note = "No notes yet";
  showScreen(screen);
  goHome();
}

void pausePomodoro(){
  isRunning = false;
  tone(BUZZER, 1200, 50);
  showScreen(screen);
  goHome();
}

void startPomodoro(){
  isRunning = true;
  tone(BUZZER, 1200, 50);
  showScreen(screen);
  goHome();
}

void resetPomodoro(){
  isRunning = false;
  remainingTime = workDuration;
  if(isBreak){
    remainingTime = breakDuration;
  }
  showScreen(screen);
  goHome();
}

void changeMode(){
  isBreak = !isBreak;
  isRunning = false;
  remainingTime = workDuration;
  if(isBreak){
    remainingTime = breakDuration;
  }
  totalTime = remainingTime;
  showScreen(screen);
}

void timeUp(){
  tone(BUZZER, 800, 120);
  delay(150);
  tone(BUZZER, 1200, 120);
  delay(150);
  tone(BUZZER, 800, 250);
}

void sendStatus() {
  char pomoStr[6];
  sprintf(pomoStr, "%02d:%02d", remainingTime / 60, remainingTime % 60);

  String json = "{";
  json += "\"time\":\"" + String(timeStr) + "\",";
  json += "\"date\":\"" + String(dateStr) + "\",";
  json += "\"temp\":\"" + String(temp, 1) + " °C" + "\",";
  json += "\"hum\":\"" + String(hum, 0) + "%" + "\",";
  json += "\"pomoTime\":\"" + String(pomoStr) + "\",";
  json += "\"pomoStatus\":\"" + getPomodoroStatus() + "\",";
  json += "\"pomoCount\":\"" + String(pomodoroCount) + "\",";
  json += "\"msg\":\"" + note + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  dht.begin();
  pinMode(BUZZER, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(4, 4);
  display.print("Waiting for WiFi");

  WiFi.begin(ssid, password);
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    display.print(".");
    display.display();
  }
  display.display();
  configTime(3 * 3600, 0, "pool.ntp.org");

  showIP();
  delay(3000);

  server.on("/style.css", sendCSS);
  server.on("/script.js", sendJS);
  server.on("/status", sendStatus);
  server.on("/startPomodoro", startPomodoro);
  server.on("/pausePomodoro", pausePomodoro);
  server.on("/resetPomodoro", resetPomodoro);
  server.on("/msg", getMessage);
  server.on("/clearMsg", clearMessage);
  server.on("/mainScreen", goMainScreen);
  server.on("/pomodoroScreen", goPomodoroScreen);
  server.on("/noteScreen", goNoteScreen);
  server.on("/", homePage);
  server.begin();
}

void loop() {
  server.handleClient();
  struct tm t;
  if (millis() - previousTime >= 1000 && getLocalTime(&t)){
    previousTime = millis();
    sprintf(timeStr, "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
    sprintf(dateStr, "%02d.%02d.%04d", t.tm_mday, t.tm_mon + 1, t.tm_year + 1900);

    if(isRunning){
      remainingTime -= 1;
      if(remainingTime <= 0){
        if(!isBreak){
          pomodoroCount++;
        }
        isRunning = false;
        timeUp();
        changeMode();
      }
    }

    showScreen(screen);
  }

  if(millis() - previousTimeDHT >= 2000){
    previousTimeDHT = millis();
    float newTemp = dht.readTemperature();
    float newHum = dht.readHumidity();
    if(!isnan(newTemp) && !isnan(newHum)){
      temp = newTemp;
      hum = newHum;
    }
  }

  int btn = digitalRead(BUTTON);
  if(btn == LOW && buttonPressed == false){
    buttonPressed = true;
    pressStartTime = millis();
    longPressHandled = false;
  }else if(btn == LOW && buttonPressed == true && longPressHandled == false){
    if(millis() - pressStartTime >= 700){
      longPressHandled = true;
      isRunning = !isRunning;
      screen = 2;
      showScreen(screen);
      tone(BUZZER, 600, 150);
    }
  }else if(btn == HIGH && buttonPressed == true){
    buttonPressed = false;
    if(longPressHandled == false && millis() - pressStartTime >= 40){
      screen++;
      if(screen > 3){
        screen = 0;
      }
      tone(BUZZER, 1200, 40);
      showScreen(screen);
    }
  }
}
