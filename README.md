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

## Управление элементами интерфейса

В секции `Hidden_launcher_settings` файла `cfg/launcher/launcher_settings.xml` хранятся
скрытые параметры окна, начального размера, масштаба камеры и отображения отдельных
элементов интерфейса:

```xml
<Hidden_launcher_settings>
    <MinimalSizeWidth>1465</MinimalSizeWidth>
    <MinimalSizeHeight>860</MinimalSizeHeight>
    <StartSizeWidth>1465</StartSizeWidth>
    <StartSizeHeight>860</StartSizeHeight>
    <DefaultCameraZoom>1.85</DefaultCameraZoom>
    <ShowOfficialServer>false</ShowOfficialServer>
    <ShowLoginButton>false</ShowLoginButton>
</Hidden_launcher_settings>
```

Значение `false` или `0` скрывает соответствующий элемент. Значение `true` или `1`
показывает его. Если параметры отсутствуют или некорректны, используются значения
по умолчанию.

## Описания установленных дополнений

Для отображения описания рядом с изображением дополнения добавьте в соответствующий объект `files` манифеста поле `description_path`. Путь указывается относительно корня установленного симулятора, а сам Markdown-файл должен входить в архив дополнения и распаковываться по этому пути.

Пример:

```json
{
  "name": "TEM15.zip",
  "role": "addon",
  "id": "TEM15",
  "display_name_ru": "ТЭМ15",
  "image_path": "cfg/launcher/logos/TEM15.png",
  "description_path": "cfg/launcher/descriptions/descriptions_tem15.md"
}
```

Лаунчер читает Markdown-файл после установки и показывает его справа от изображения под названием дополнения. Если поле отсутствует или файл не найден, дополнительный блок описания не отображается. Длинные описания прокручиваются внутри карточки.
