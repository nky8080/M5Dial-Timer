/**
 * @file DialTimer.ino
 * @brief M5Dial Countdown Timer with Fan control
 * @version 1.1
 * @date 2025-07-23
 *
 * @Hardwares: M5Dial, Mini Fan UNIT connected to Port A
 * @Platform Version: Arduino M5Stack Board Manager v2.0.7
 * @Dependent Library:
 * M5GFX: https://github.com/m5stack/M5GFX
 * M5Unified: https://github.com/m5stack/M5Unified
 */

#include "M5Dial.h"

// Define pins for Port A
#define PORT_A_PIN 13  // G32 for Port A

// Fan speed (PWM value 0-255)
#define FAN_FREQ 10000
#define FAN_CHANNEL 1
#define FAN_RESOLUTION 10

// タイマーの状態を管理する列挙型
enum TimerState {
    SETTING,     // タイマー設定中
    RUNNING,     // カウントダウン中
    ALARM        // アラーム中
};

// グローバル変数
TimerState currentState = SETTING;  // 現在の状態
int timerMinutes = 1;              // タイマーの分数（デフォルト1分）
unsigned long timerEndTime = 0;    // タイマー終了予定時刻
unsigned long remainingTimeMs = 0; // 残り時間（ミリ秒）
int alarmCounter = 0;              // アラーム用カウンター

// 色の定義
#define COLOR_BACKGROUND 0x0000   // 黒
#define COLOR_TEXT       0x07E0   // 緑
#define COLOR_PROGRESS   0x07FF   // シアン
#define COLOR_ALARM      0xF800   // 赤

// 円形プログレスバーの設定
#define DIAL_CENTER_X   (M5Dial.Display.width() / 2)
#define DIAL_CENTER_Y   (M5Dial.Display.height() / 2)
#define DIAL_RADIUS     (M5Dial.Display.width() / 2 - 10)
#define DIAL_THICKNESS  10

void setup() {
    // M5Dialの初期化
    auto cfg = M5.config();
    M5Dial.begin(cfg, true, false);
    
    // シリアル通信の初期化
    Serial.begin(115200);
    Serial.println("M5Dial Timer started");

    // Port Aのピンをファン制御用に設定
    ledcAttachChannel(PORT_A_PIN, FAN_FREQ, FAN_RESOLUTION, FAN_CHANNEL);
    // 起動時にファンを停止
    ledcWrite(PORT_A_PIN, 0);
 
    // ディスプレイの設定
    M5Dial.Display.setBrightness(255);  // 画面の明るさを最大に設定
    M5Dial.Display.setTextColor(COLOR_TEXT);
    M5Dial.Display.setTextDatum(middle_center);
    M5Dial.Display.setFont(&fonts::Orbitron_Light_32);  // setTextFontは非推奨なのでsetFontに変更
    M5Dial.Display.setTextSize(1);

    // 初期画面の表示
    updateDisplay();
}

long oldPosition = 0;

void loop() {
    // M5Dialの状態を更新
    M5Dial.update();
    
    // 現在の状態に応じた処理を行う
    switch (currentState) {
        case SETTING:
            handleSettingState();
            break;
        case RUNNING:
            handleRunningState();
            break;
        case ALARM:
            handleAlarmState();
            break;
    }
}

// 設定状態の処理
void handleSettingState() {
    // エンコーダーの値を読み取る
    long newPosition = M5Dial.Encoder.read() / 2;  // 回転の感度を調整
    
    // 負の値を防止
    if (newPosition < 0) {
        newPosition = 0;
        M5Dial.Encoder.write(0);
    }
    
    // 最大値を60分に制限
    if (newPosition > 60) {
        newPosition = 60;
        M5Dial.Encoder.write(120);  // 感度調整のため2倍
    }
    
    // 値が変わった場合のみ処理
    if (newPosition != timerMinutes) {
        // 分数を更新
        timerMinutes = newPosition;
        
        // 表示を更新
        updateDisplay();
        
        Serial.print("Timer set to: ");
        Serial.print(timerMinutes);
        Serial.println(" minutes");
    }
    
    // ボタンが押されたらタイマーを開始
    if (M5Dial.BtnA.wasPressed()) {
        if (timerMinutes > 0) {
            startTimer();
        } 
    }
}

// カウントダウン状態の処理
void handleRunningState() {
    // 残り時間を計算
    if (timerEndTime > millis()) {
        remainingTimeMs = timerEndTime - millis();
    } else {
        remainingTimeMs = 0;
        startAlarm();  // 時間切れ、アラーム状態へ
        return;
    }
    
    // 1秒ごとに表示を更新（毎フレーム更新すると負荷が高い）
    static unsigned long lastUpdateTime = 0;
    if (millis() - lastUpdateTime > 500) {  // 500msごとに更新
        lastUpdateTime = millis();
        updateDisplay();
    }
    
    // ボタンが押されたらタイマーリセット
    if (M5Dial.BtnA.wasPressed()) {
        resetTimer();
    }
}

// アラーム状態の処理
void handleAlarmState() {
    // ディスプレイの明るさを維持
    M5Dial.Display.setBrightness(255);
    
    // ファンの制御（交互にON/OFFする）
    //if (millis() % 1000 < 500) {
        // ファンをON
        //ledcWrite(PORT_A_PIN, 255);
    //} else {
        // ファンをOFF
        //ledcWrite(PORT_A_PIN, 0);
    //}
    ledcWrite(PORT_A_PIN, 255);
    
    // 点滅表示
    if (millis() % 1000 < 500) {
        M5Dial.Display.setTextColor(COLOR_ALARM);
    } else {
        M5Dial.Display.setTextColor(COLOR_TEXT);
    }
    
    // 表示を更新（点滅させるため）
    static unsigned long lastAlarmUpdate = 0;
    if (millis() - lastAlarmUpdate > 500) {  // 500msごとに更新
        lastAlarmUpdate = millis();
        updateDisplay();
    }
    
    // ボタンが押されたらアラームを止めてリセット
    if (M5Dial.BtnA.wasPressed()) {
        resetTimer();
    }
}

// タイマーを開始する関数
void startTimer() {
    currentState = RUNNING;
    timerEndTime = millis() + (timerMinutes * 60000);  // 分をミリ秒に変換
    remainingTimeMs = timerMinutes * 60000;
    
    // 表示を更新
    updateDisplay();
    
    Serial.println("Timer started");
}

// タイマーをリセットする関数
void resetTimer() {
    currentState = SETTING;
    oldPosition = timerMinutes;
    M5Dial.Encoder.write(timerMinutes * 2);  // 感度調整のため2倍
    
    // タイマーリセット時はファンを停止
    ledcWrite(PORT_A_PIN, 0);
    
    // 画面設定を元に戻す
    M5Dial.Display.setBrightness(255);  // 画面の明るさを最大に設定
    M5Dial.Display.setTextColor(COLOR_TEXT);
    
    // 表示を更新
    updateDisplay();
    
    Serial.println("Timer reset");
}

// アラームを開始する関数
void startAlarm() {
    currentState = ALARM;
    Serial.println("ALARM!");
}

// 表示を更新する関数
void updateDisplay() {
    // 画面の明るさを確実に維持
    M5Dial.Display.setBrightness(255);
    M5Dial.Display.clear();
    M5Dial.Display.fillScreen(COLOR_BACKGROUND);  // 背景を明示的に設定
    
    // 円形プログレスバーを描画
    drawProgressCircle();
    
    // 状態に応じたテキストを表示
    String displayText = "";
    
    switch (currentState) {
        case SETTING:
            displayText = String(timerMinutes) + ":00";
            break;
        case RUNNING:
        case ALARM:
            displayText = formatTime(remainingTimeMs);
            break;
    }
    
    // テキストを中央に表示
    M5Dial.Display.drawString(displayText, DIAL_CENTER_X, DIAL_CENTER_Y);
}

// 円形プログレスバーを描画する関数
void drawProgressCircle() {
    if (currentState == SETTING) {
        // 設定中は満タンのプログレスバー
        M5Dial.Display.fillArc(DIAL_CENTER_X, DIAL_CENTER_Y, 
                              DIAL_RADIUS - DIAL_THICKNESS, DIAL_RADIUS,
                              0, 360, COLOR_PROGRESS);
    } else if (currentState == RUNNING) {
        // カウントダウン中はプログレスバーを残り時間に応じて減らす
        float initialTime = timerMinutes * 60000.0;  // 初期設定時間（ミリ秒）
        float percentRemaining = remainingTimeMs / initialTime;
        int arcDegrees = 360 * percentRemaining;
        
        // プログレスバーを描画
        M5Dial.Display.fillArc(DIAL_CENTER_X, DIAL_CENTER_Y, 
                              DIAL_RADIUS - DIAL_THICKNESS, DIAL_RADIUS,
                              -90, -90 + arcDegrees, COLOR_PROGRESS);
    } else if (currentState == ALARM) {
        // アラーム中は点滅プログレスバー
        if (millis() % 1000 < 500) {
            M5Dial.Display.fillArc(DIAL_CENTER_X, DIAL_CENTER_Y, 
                                  DIAL_RADIUS - DIAL_THICKNESS, DIAL_RADIUS,
                                  0, 360, COLOR_ALARM);
        }
    }
}

// ミリ秒を分:秒形式にフォーマットする関数
String formatTime(unsigned long milliseconds) {
    int totalSeconds = milliseconds / 1000;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    
    String result = "";
    result += String(minutes);
    result += ":";
    if (seconds < 10) result += "0";
    result += String(seconds);
    
    return result;
}