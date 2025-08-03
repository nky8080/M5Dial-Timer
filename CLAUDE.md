# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview
This is a DialTimer project for the M5Dial device. The project is based on the M5Dial hardware and uses the M5Dial library.

## Development Environment
- Platform: Arduino
- Hardware: M5Dial 
- Required Libraries:
  - M5GFX: https://github.com/m5stack/M5GFX
  - M5Unified: https://github.com/m5stack/M5Unified

## Development Commands
- To compile and upload to M5Dial:
  Use the Arduino IDE with M5Stack Board Manager v2.0.7 or newer
  Select "M5Dial" as the board
  Click "Upload" to compile and flash to device

## Project Structure
- DialTimer.ino: Main Arduino sketch file containing setup() and loop() functions