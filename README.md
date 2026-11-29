# RRS Launcher

Исходный проект лаунчера Russian Railway Simulator.

## Состав проекта

- `main.cpp` — главное окно, страницы лаунчера, настройки, загрузки и просмотрщик моделей.
- `ConfigXml.cpp/.h` — чтение и безопасное обновление XML-настроек.
- `SimulatorContentScanner.cpp/.h` — проверка структуры установленного содержимого симулятора.
- `CMakeLists.txt` — конфигурация сборки для Qt 6.12.
- `BUILD_SINGLE_EXE.bat` — сценарий сборки Windows-приложения.
- `rrs_launcher.png`, `rrs_launcher.ico`, `rrs_launcher.rc` — ресурсы значка приложения.

## Возможности

- Темы оформления: тёмная, светлая, Midnight Express — Luxury Railway и Russian Railway Corporate.
- Настройки графики и освещения (`cfg/settings.xml`).
- Настройки карты маршрутов (`cfg/route-map-tcp.xml`).
- Загрузка симулятора и дополнений, выбор источника загрузки.
- HTTP/HTTPS-прокси с авторизацией; пароль хранится через Windows DPAPI.
- Кэш карточек подвижного состава в `cfg/launcher/cards/`.
- Просмотр моделей через Qt OpenGL.
- Сканирование установленного содержимого симулятора.
- Открытие PDF-документов во внешней программе Windows.

## Сборка

1. При необходимости проверьте пути к Qt 6.12 Static, MinGW и Ninja в `BUILD_SINGLE_EXE.bat`.
2. Запустите `BUILD_SINGLE_EXE.bat`.
3. Готовый файл появится в `single-exe/RRSLauncher.exe`.

Требуются компоненты Qt Widgets, Gui, OpenGL, OpenGLWidgets, Xml, Network и Concurrent. Для извлечения архивов дополнений требуется `7z.exe` из PATH или настроенного расположения. Конвертация KTX2 при необходимости использует `bin/ktx.exe` симулятора.

## Примечание

В архиве находятся исходные файлы, а не готовый EXE. Сборку и запуск необходимо проверить в целевой Windows-среде с установленным Qt 6.12 Static и MinGW.
