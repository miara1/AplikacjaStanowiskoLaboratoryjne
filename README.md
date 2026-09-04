# FSR Force Sensor Measurement System — Desktop Application (Qt/C++)

> 🇬🇧 **English version below**

Aplikacja desktopowa stanowiąca interfejs użytkownika dla stanowiska laboratoryjnego do badania czujników siły nacisku **FSR (Force Sensitive Resistor)**.

Aplikacja została napisana w **C++ z wykorzystaniem Qt** i komunikuje się z mikrokontrolerem STM32 przez UART. Umożliwia konfigurację pomiarów, odbieranie danych z firmware oraz ich wizualizację i analizę.

## Repozytoria projektu

* ⚙️ **STM32 Firmware:** [STM32StanowiskoSilyNacisku](https://github.com/miara1/STM32StanowiskoSilyNacisku)
* 🖥️ **Desktop Application:** jesteś tutaj

---

## Technologie

**C++17 • Qt • Qt Charts • Qt SerialPort • Qt Multimedia • UART**

---

## Główne funkcje

Aplikacja umożliwia m.in.:

* komunikację ze stanowiskiem pomiarowym przez **UART 115200 baud**,
* konfigurację i wykonywanie pomiarów statycznych oraz dynamicznych,
* obsługę pomiarów z matrycy czujników FSR,
* wizualizację danych pomiarowych na wykresach,
* zarządzanie seriami i wynikami pomiarów,
* zapisywanie i ponowne otwieranie danych,
* obsługę kamery i obrazu stanowiska,
* zmianę języka interfejsu między polskim i angielskim.

Komunikacja z firmware wykorzystuje własny format ramek z kontrolą integralności danych za pomocą **CRC16**.

---

## Architektura systemu

```mermaid
flowchart LR
    FSR["FSR Sensors"] --> STM["STM32 Firmware"]
    STM <--> UART["UART"]
    UART <--> APP["Qt/C++ Desktop Application"]
    APP --> CFG["Measurement Configuration"]
    APP --> PLOT["Data Visualization"]
    APP --> DATA["Measurement Data"]
```

Firmware STM32 odpowiada za akwizycję danych i obsługę sprzętu, natomiast aplikacja desktopowa realizuje konfigurację stanowiska, komunikację oraz prezentację wyników.

---

## Struktura projektu

```text
src/        # implementacja aplikacji
inc/        # pliki nagłówkowe
ui/         # interfejs Qt Designer
res/        # zasoby aplikacji
plugin/     # dodatkowe funkcje/pluginy

Praca_inzynierska.pro
```

Projekt zawiera m.in. osobne moduły odpowiedzialne za:

* komunikację szeregową,
* serie pomiarów statycznych i dynamicznych,
* zarządzanie wykresami,
* zapis i odczyt danych,
* obsługę kamery,
* obsługę platformy pomiarowej.

---

## Uruchomienie

### Wymagania

* Qt z modułami:

  * Charts
  * SerialPort
  * Multimedia
  * MultimediaWidgets
* kompilator obsługujący **C++17**

### Build

1. Otwórz:

```text
Praca_inzynierska.pro
```

w **Qt Creator**.

2. Skonfiguruj odpowiedni Qt Kit.
3. Zbuduj i uruchom projekt.
4. Podłącz stanowisko STM32 przez USB/UART.

---

# FSR Force Sensor Measurement System — Desktop Application (Qt/C++)

Desktop application providing the user interface for a laboratory system designed for testing **FSR (Force Sensitive Resistor)** force sensors.

The application is written in **C++ using Qt** and communicates with the STM32 firmware over UART. It provides measurement configuration, data acquisition control, visualization and analysis of measurement results.

## Project repositories

* ⚙️ **STM32 Firmware:** [STM32StanowiskoSilyNacisku](https://github.com/miara1/STM32StanowiskoSilyNacisku)
* 🖥️ **Desktop Application:** you are here

---

## Technologies

**C++17 • Qt • Qt Charts • Qt SerialPort • Qt Multimedia • UART**

---

## Main features

The application provides:

* communication with the measurement system over **UART at 115200 baud**,
* configuration and execution of static and dynamic measurements,
* support for FSR sensor matrix measurements,
* real-time measurement data visualization,
* measurement series and result management,
* saving and reopening measurement data,
* camera and measurement platform image support,
* Polish and English user interface translations.

Communication with the STM32 firmware uses a custom frame format with **CRC16** data integrity validation.

---

## System architecture

```mermaid
flowchart LR
    FSR["FSR Sensors"] --> STM["STM32 Firmware"]
    STM <--> UART["UART"]
    UART <--> APP["Qt/C++ Desktop Application"]
    APP --> CFG["Measurement Configuration"]
    APP --> PLOT["Data Visualization"]
    APP --> DATA["Measurement Data"]
```

The STM32 firmware handles hardware interaction and data acquisition, while the desktop application provides system configuration, communication and visualization of measurement results.

---

## Project structure

```text
src/        # application implementation
inc/        # header files
ui/         # Qt Designer interface
res/        # application resources
plugin/     # additional functions/plugins

Praca_inzynierska.pro
```

The project contains separate modules responsible for:

* serial communication,
* static and dynamic measurement series,
* chart management,
* data saving and loading,
* camera handling,
* measurement platform handling.

---

## Running the project

### Requirements

Qt with the following modules:

* Charts
* SerialPort
* Multimedia
* MultimediaWidgets

and a compiler supporting **C++17**.

### Build

1. Open:

```text
Praca_inzynierska.pro
```

in **Qt Creator**.

2. Configure an appropriate Qt Kit.
3. Build and run the application.
4. Connect the STM32 measurement system through USB/UART.
