# M5Dial Timer

カウントダウンタイマーアプリケーション for M5Dial

[English version below](#english)

## 概要

このプロジェクトは、M5Dialデバイスを使用したカウントダウンタイマーを実装したものです。ロータリーエンコーダーを使って時間を設定し、ボタンを押すとカウントダウンを開始する、シンプルで使いやすいタイマーアプリケーションです。

## 機能

- **時間設定**: ロータリーエンコーダーを回して任意の時間（分単位）を設定
- **タイマー開始**: ボタンを短く押してカウントダウンを開始
- **タイマーリセット**: カウントダウン中にボタンを押すと元の設定時間にリセット
- **視覚的フィードバック**: 画面上にカウントダウン残り時間を表示（分：秒単位）
- **音声アラート**: タイマー終了時に音声とミニファンの回転で通知

## 使用方法

1. デバイスの電源を入れると、設定モードが起動します
2. ダイヤルを回して希望の時間（分単位）を設定します
3. ボタンを押してカウントダウンを開始します
4. カウントダウン中にボタンを押すとタイマーがリセットされます
5. カウントダウンが0になると、アラート音が鳴り、ファンが回転します
6. アラート中にボタンを押すと、音とファンが止まりタイマーがリセットされます

## 技術的実装詳細

- **表示**: M5Dial.Display APIを使用して、カウントダウン時間と状態を表示
- **入力検知**: 
  - M5Dial.Encoder.read() でロータリーエンコーダーの値を検出
  - M5Dial.BtnA.wasPressed() でボタン押下を検出
- **タイマー処理**: millis()関数を使用した非ブロッキングタイマー実装
- **音声通知**: M5Dial.Speaker.tone()を使用して終了時の通知音を出力
- **視覚的フィードバック**: 円形のプログレスバーで残り時間を視覚的に表現

## 必要なライブラリ

- M5GFX: https://github.com/m5stack/M5GFX
- M5Unified: https://github.com/m5stack/M5Unified

## ハードウェア要件

- M5Dial デバイス
- M5Stack用ミニファンユニット

---

<a name="english"></a>
# M5Dial Timer

Countdown Timer Application for M5Dial

## Overview

This project implements a countdown timer using the M5Dial device. It's a simple and easy-to-use timer application where you can set the time using the rotary encoder and start the countdown with a button press.

## Features

- **Time Setting**: Set any time (in minutes) by turning the rotary encoder
- **Timer Start**: Press the button briefly to start countdown
- **Timer Reset**: Press the button during countdown to reset to the original set time
- **Visual Feedback**: Display remaining time on screen (in minutes:seconds)
- **Alert Notification**: Sound and mini fan rotation notification when timer ends

## How to Use

1. When the device is powered on, setup mode starts
2. Turn the dial to set the desired time (in minutes)
3. Press the button to start the countdown
4. Press the button during countdown to reset the timer
5. When the countdown reaches 0, an alert sound plays and the fan rotates
6. Press the button during the alert to stop the sound and fan, and reset the timer

## Installation

1. Install the Arduino IDE
2. Add M5Stack board support via Board Manager
3. Install required libraries (M5GFX and M5Unified)
4. Select "M5Dial" as the board
5. Upload the sketch to your M5Dial device

## Technical Implementation Details

- **Display**: Uses M5Dial.Display API to show countdown time and status
- **Input Detection**: 
  - M5Dial.Encoder.read() to detect rotary encoder values
  - M5Dial.BtnA.wasPressed() to detect button presses
- **Timer Processing**: Non-blocking timer implementation using the millis() function
- **Audio Notification**: Uses M5Dial.Speaker.tone() to output notification sounds
- **Visual Feedback**: Circular progress bar visually represents remaining time

## Required Libraries

- M5GFX: https://github.com/m5stack/M5GFX
- M5Unified: https://github.com/m5stack/M5Unified

## Hardware Requirements

- M5Dial device
- M5Stack Mini Fan Unit

## License

This project is licensed under the MIT License - see the LICENSE file for details.