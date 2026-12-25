[![English](https://img.shields.io/badge/README-English-2ea44f?style=for-the-badge)](README.md)
[![中文](https://img.shields.io/badge/README-中文-ffb703?style=for-the-badge)](README_zh.md)

# Radio Professional Receiver

A professional radio simulator prototype built with **Qt 6.12, C++17, and QML**. The project adopts a layered architecture using C++ and QML, combining a responsive Qt Quick interface, Qt Multimedia audio effects, SQLite local storage, and multilingual support through Qt Linguist. It provides a complete radio operation and management experience, including channel management, PTT transmission, automatic scanning, volume and squelch adjustment, power configuration, battery and temperature simulation, device status display, screen brightness control, startup passwords, and basic device settings.

## Features

- PTT transmission simulation
- Battery consumption and over-temperature protection
- Signal-strength simulation
- Channel switching, swipe switching, and automatic scanning
- Add, edit, and delete channels
- Per-channel frequency, power, bandwidth, and group settings
- Volume, squelch, and screen brightness controls
- Chinese and English interfaces
- Keypress sound effects
- Startup password protection with salted hash verification
- SQLite-based persistence for channels and settings
- Device lock, low-battery, and over-temperature warnings

## Technology Stack

- C++ 17
- Qt 6.8+
- Qt Quick / QML
- Qt Multimedia
- Qt SQL / SQLite
- Qt Linguist
- CMake 3.16+

## Build

Open the project root using a Qt development environment, or run:

```shell
cmake --build "builds/qt612-6.12.1-mingw_64-x86_64/Debug" --config Debug --target all

".\builds\qt612-6.12.1-mingw_64-x86_64\Debug\RadioDemoApp.exe"
```

Run the generated `RadioDemoApp` executable.

On Windows, when using MinGW or another compatible C++ compiler, ensure that CMake can locate Qt 6.

## Data Storage

Channels and settings are automatically stored in the operating system's application data directory:

```text
radio-demo.sqlite
```

## Project Structure

```text
main.cpp           Application initialization, translation loading, and QML engine
cpp/controllers/   Radio state, scanning, persistence, and password logic
cpp/models/        Channel list model
qml/pages/         Home, radio, channel, and settings pages
qml/components/    Display, PTT, scanning, and status components
translations/      User interface translations
sounds/            Sound-effect resources
```

## Third-Party Components

This project uses Qt 6. Qt components are governed by their own licenses and are not covered by this project's Apache-2.0 license. When distributing the application, you must comply with the license terms and component requirements of the Qt version used for the build.

The source and license of each audio resource should be documented here.

## License

This is an open-source project licensed under the **Apache License 2.0**.

## Author and Acknowledgments

Author: Junliang Li   
Email: [940747544@qq.com](mailto:940747544@qq.com)
