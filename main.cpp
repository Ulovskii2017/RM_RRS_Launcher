#include "SimulatorContentScanner.h"
#include "ConfigXml.h"

#include <QApplication>
#include <QSettings>
#include <QPalette>
#include <QStyleHints>
#include <QSize>
#include <QMainWindow>
#include <QWidget>
#include <QListWidget>
#include <QLabel>
#include <QPlainTextEdit>
#include <QLibrary>
#include <QStandardPaths>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>
#include <QShortcut>
#include <QKeySequence>
#include <QImage>
#include <QColorDialog>
#include <QPixmap>
#include <QTextEdit>
#include <QTextBrowser>
#include <QTextStream>
#include <QPushButton>
#include <QToolButton>
#include <QMenu>
#include <QTabWidget>
#include <QTabBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QListWidgetItem>
#include <QStatusBar>
#include <QMessageBox>
#include <QInputDialog>
#include <QFont>
#include <QDialog>
#include <QFileDialog>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QDomDocument>
#include <QSaveFile>
#include <QHash>
#include <QMap>
#include <QSet>
#include <algorithm>
#include <functional>
#include <memory>
#include <QPointer>
#include <QRecursiveMutex>
#include <QMutexLocker>
#include <QtConcurrent/QtConcurrentRun>
#include <QFutureSynchronizer>
#include <atomic>
#include <QTimer>
#include <QEventLoop>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QLineEdit>
#include <QIntValidator>
#include <QLocale>
#include <QComboBox>
#include <QCompleter>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QStackedWidget>
#include <QStackedLayout>
#include <QFormLayout>
#include <QGridLayout>
#include <QSpinBox>
#include <QDateEdit>
#include <QTimeEdit>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QStyleOptionButton>
#include <QSlider>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>
#include <QScrollBar>
#include <QAbstractItemView>
#include <QButtonGroup>
#include <QPainter>
#include <QLinearGradient>
#include <QPainterPath>
#include <QPaintEvent>
#include <QResizeEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPropertyAnimation>
#include <QPixmap>
#include <QTransform>
#include <QIcon>
#include <QtMath>
#include <QPen>
#include <QStyle>
#include <QStyleHints>
#include <QStylePainter>
#include <QProxyStyle>
#include <QStringList>
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QMatrix4x4>
#include <QVector3D>
#include <QQuaternion>
#include <QVector2D>
#include <QOpenGLShader>
#include <cstring>
#include <functional>
#include <memory>
#include <QWheelEvent>
#include <QVector>
#include <QProcess>
#include <QTemporaryDir>
#include <QImage>
#include <QTcpSocket>
#include <QElapsedTimer>
#include <QCryptographicHash>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QNetworkProxy>
#include <QNetworkProxyFactory>
#include <QNetworkProxyQuery>
#include <QProgressBar>
#include <QTableWidget>
#include <QHeaderView>
#include <QStandardPaths>
#include <QVersionNumber>
#include <QDateTime>
#include <QUuid>

#include <QUrl>
#include <QDesktopServices>
#include <QVector4D>
#include <QDebug>
#include <array>
#include <vector>
#include <cstddef>
#include <cmath>
#include <limits>


#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincrypt.h>
#include <dxgi1_2.h>
#endif





// QTextBrowser does not reliably report the full Markdown document height to a
// parent layout. This widget exposes the document's wrapped height-for-width so
// installed add-on cards can grow to fit longer descriptions.
class GalleryOverlayResizeFilter : public QObject
{
public:
    explicit GalleryOverlayResizeFilter(std::function<void()> callback, QObject *parent = nullptr)
        : QObject(parent), callback(std::move(callback)) {}

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::Resize && callback) callback();
        return QObject::eventFilter(watched, event);
    }

private:
    std::function<void()> callback;
};

class GalleryPixmapLabel : public QLabel
{
public:
    explicit GalleryPixmapLabel(QWidget *parent = nullptr) : QLabel(parent)
    {
        setAlignment(Qt::AlignCenter);
        setMinimumSize(0, 0);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setAttribute(Qt::WA_OpaquePaintEvent, false);
    }

    void setSourcePixmap(const QPixmap &pixmap)
    {
        sourcePixmap = pixmap;
        update();
    }

public:
    void setWheelCallback(std::function<void(int)> callback)
    {
        wheelCallback = std::move(callback);
        setFocusPolicy(Qt::StrongFocus);
    }

protected:
    void wheelEvent(QWheelEvent *event) override
    {
        if (wheelCallback && event->angleDelta().y() != 0) {
            wheelCallback(event->angleDelta().y() < 0 ? 1 : -1);
            event->accept();
            return;
        }
        QLabel::wheelEvent(event);
    }

    void resizeEvent(QResizeEvent *event) override
    {
        QLabel::resizeEvent(event);
        update();
    }

    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#1b2633"));
        if (sourcePixmap.isNull()) return;

        const QSize targetSize = size();
        if (targetSize.isEmpty()) return;
        const QSize scaledSize = sourcePixmap.size().scaled(
            targetSize, Qt::KeepAspectRatioByExpanding);
        QPixmap scaled = sourcePixmap.scaled(
            scaledSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        const int x = qMax(0, (scaled.width() - width()) / 2);
        const int y = qMax(0, (scaled.height() - height()) / 2);
        painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
        painter.drawPixmap(rect(), scaled, QRect(x, y, width(), height()));
    }

private:
    QPixmap sourcePixmap;
    std::function<void(int)> wheelCallback;
};

class ContentSizedTextBrowser : public QTextBrowser
{
public:
    explicit ContentSizedTextBrowser(QWidget *parent = nullptr)
        : QTextBrowser(parent)
    {
        QSizePolicy policy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        policy.setHeightForWidth(true);
        setSizePolicy(policy);
    }

    bool hasHeightForWidth() const override
    {
        return true;
    }

    int heightForWidth(int width) const override
    {
        const int frame = 2 * frameWidth();
        const int textWidth = qMax(1, width - frame - 8);
        document()->setTextWidth(textWidth);
        return qCeil(document()->size().height()) + frame + 8;
    }

    QSize sizeHint() const override
    {
        const int width = this->width() > 0 ? this->width() : 600;
        return QSize(width, heightForWidth(width));
    }
};

 // Runtime UI translation. Original Russian strings are retained in widget properties,
// so switching back and forth does not translate an already translated value.
static QString launcherTranslation(const QString &source, bool english)
{
    if (!english) return source;
    static const QHash<QString, QString> tr = {
        {"Главная", "Home"}, {"Мультиплеер", "Multiplayer"}, {"Загрузки", "Downloads"},
        {"Скриншоты", "Screenshots"}, {"Настройки", "Settings"}, {"Поезда", "Trains"},
        {"Конфигуратор поездов", "Train Configurator"}, {"Дополнения", "Add-ons"}, {"Установленные дополнения", "Installed Add-ons"},
        {"Журнал", "Journal"}, {"Журналы", "Logs"}, {"Инструменты", "Tools"}, {"Войти", "Sign in"},
        {"Никнейм", "Nickname"}, {"Запустить сервер", "Start server"}, {"Остановить сервер", "Stop server"},
        {"Запустить Viewer", "Launch Viewer"}, {"Запустить карту маршрута", "Launch route map"},
        {"Маршрут:", "Route:"}, {"Выберите маршрут...", "Select a route..."},
        {"В каталоге routes нет маршрутов", "No routes found in the routes directory"},
        {"Системное время", "System time"}, {"Время:", "Time:"},
        {"Выберите точку старта...", "Select a start point..."}, {"Прямое", "Forward"}, {"Обратное", "Reverse"},
        {"Выберите стартовую траекторию...", "Select a starting trajectory..."}, {"Выберите направление...", "Select a direction..."},
        {"Направление движения:", "Travel direction:"}, {"Точка старта:", "Starting point:"},
        {"Стартовая траектория:", "Starting trajectory:"}, {"Направление на стартовой траектории:", "Direction on starting trajectory:"},
        {"Координата:", "Coordinate:"}, {"Добавленные поезда", "Added trains"},
        {"Поиск по поездам...", "Search trains..."}, {"Подвижные единицы", "Rolling stock"},
        {"Поиск по единицам...", "Search rolling stock..."}, {"Все типы", "All types"},
        {"Локомотивы", "Locomotives"}, {"Пассажирские вагоны", "Passenger cars"},
        {"Грузовые вагоны", "Freight cars"}, {"Секции", "Sections"},
        {"Тип", "Type"}, {"Масса", "Mass"}, {"Масса груза", "Cargo mass"}, {"Длина", "Length"},
        {"Количество осей", "Number of axles"}, {"Тип автосцепок", "Coupler type"}, {"Диаметр колёс", "Wheel diameter"},
        {"Обратная ориентация", "Reverse orientation"}, {"На башмаках", "On wheel chocks"},
        {"＋  Добавить", "＋  Add"}, {"▤  Удалить", "▤  Remove"}, {"Состав поезда", "Train consist"},
        {"Информация о составе", "Consist information"}, {"⛓  Собрать новый поезд", "⛓  Build a new train"},
        {"✓  Сохранить изменения поезда", "✓  Save train changes"}, {"✎  Изменить параметры поезда", "✎  Edit train parameters"},
        {"▤  Удалить поезд", "▤  Delete train"}, {"Поезда не найдены", "No trains found"},
        {"Журналы логирования", "Logging logs"}, {"Отображать", "Display"}, {"Всю информацию", "All information"}, {"Информационные сообщения", "Information messages"}, {"Предупреждения", "Warnings"}, {"Ошибки", "Errors"}, {"Критические ошибки", "Critical errors"}, {"Содержимое TXT-файла выбранного журнала будет отображаться здесь.", "The selected log TXT file will be displayed here."},
        {"＋ Добавить сервер", "＋ Add server"}, {"Изменить сервер", "Edit server"}, {"Удалить сервер", "Remove server"},
        {"Доступные серверы не добавлены.", "No available servers have been added."},
        {"Официальный сервер RRS", "Official RRS server"}, {"Официальный сервер", "Official server"},
        {"Требуется авторизация", "Authentication required"}, {"Не проверен", "Not checked"},
        {"Обновить", "Refresh"}, {"Предыдущий скриншот", "Previous screenshot"},
        {"Следующий скриншот", "Next screenshot"}, {"Закрыть", "Close"},
        {"Основное", "General"}, {"Язык", "Language"}, {"Внешний вид", "Appearance"},
        {"Графика", "Graphics"}, {"Сеть", "Network"},
        {"Основные параметры лаунчера.", "General launcher settings."},
        {"Выбор языка интерфейса.", "Choose the interface language."},
        {"Настройки оформления и темы лаунчера.", "Launcher appearance and theme settings."},
        {"Параметры графики и отображения.", "Graphics and display settings."},
        {"Параметры сетевого подключения.", "Network connection settings."},
        {"Параметры запуска", "Launch options"}, {"Автоматический запуск вьювера", "Automatically launch Viewer"},
        {"Автоматический запуск карты маршрута", "Automatically launch route map"},
        {"Настройки Launcher", "Launcher settings"}, {"Язык лаунчера", "Launcher language"},
        {"Язык интерфейса", "Interface language"}, {"Русский", "Russian"}, {"Оформление лаунчера", "Launcher appearance"},
        {"Тёмная", "Dark"}, {"Светлая", "Light"}, {"Системная", "System"}, {"Тема", "Theme"},
        {"Стандартные", "Standard"}, {"Минималистичные", "Minimal"}, {"Классические", "Classic"}, {"Значки", "Icons"},
        {"Текущий графический процессор", "Current graphics processor"}, {"Предпочитаемый графический процессор", "Preferred graphics processor"},
        {"Автоматический выбор", "Automatic selection"}, {"Графические устройства не обнаружены", "No graphics devices detected"},
        {"Настройки окна", "Window settings"}, {"Разрешение", "Resolution"}, {"Полноэкранный режим", "Fullscreen"},
        {"Заголовок окна", "Window title"}, {"Номер монитора", "Monitor number"},
        {"Вертикальная синхронизация (V-Sync)", "Vertical synchronization (V-Sync)"},
        {"Ограничение частоты FPS", "FPS limit"}, {"Сглаживание", "Anti-aliasing"},
        {"Выключено", "Off"}, {"Настройки отображения", "Display settings"}, {"Дистанция видимости", "View distance"},
        {"Тени", "Shadows"}, {"Включить тени", "Enable shadows"}, {"Низкое", "Low"},
        {"Среднее", "Medium"}, {"Высокое", "High"}, {"Ультра", "Ultra"}, {"Пользовательское", "Custom"},
        {"Качество теней", "Shadow quality"}, {"Разрешение теней", "Shadow resolution"},
        {"Число каскадов теней", "Shadow cascade count"}, {"Дальность отрисовки теней", "Shadow render distance"},
        {"Освещение", "Lighting"}, {"Цвет солнечного освещения", "Sunlight color"}, {"Яркость солнечного освещения", "Sunlight intensity"}, {"Цвет общего освещения", "Ambient light color"}, {"Яркость общего освещения", "Ambient light intensity"}, {"Настройки графики", "Graphics settings"}, {"Обновления", "Updates"},
        {"Проверять наличие обновлений автоматически", "Check for updates automatically"},
        {"Загрузка", "Downloads"}, {"Сервер загрузки", "Download server"},
        {"Определять автоматически", "Automatic"},
        {"Есть несохранённые изменения. Сохранить их перед переходом?", "There are unsaved changes. Save them before leaving?"},
        {"Несохранённые изменения", "Unsaved changes"}, {"Сохранить", "Save"}, {"Не сохранять", "Discard"},
        {"Отмена", "Cancel"}, {"Применить", "Apply"}, {"Папка симулятора не распознана", "Simulator folder not recognized"},
        {"Выберите корневую папку RRS.", "Select the RRS root folder."}, {"Выберите папку симулятора RRS", "Select the RRS simulator folder"},
        {"Раздел находится в разработке.", "This section is under development."},
        {"Учётная запись RRS", "RRS account"},
        {"Окно авторизации будет подключено после определения официального сервиса учётных записей RRS.", "The sign-in window will be connected once the official RRS account service is available."},
        {"Имя поезда", "Train name"}, {"Подготовить поезд", "Prepare train"}, {"Сохранение состава", "Saving consist"},
        {"Изменение поезда", "Edit train"}, {"Изменение имени и параметров поезда", "Edit train name and parameters"},
        {"Удаление поезда", "Delete train"}, {"Удалить поезд для удаления.", "Select a train to delete."},
        {"Имя файла не задано", "File name not specified"}, {"Файл уже существует", "File already exists"},
        {"Ошибка сохранения", "Save error"}, {"Ошибка удаления файла", "File deletion error"},
        {"Удаление отменено", "Deletion cancelled"}, {"Не удалось удалить конфигурацию поезда", "Could not delete train configuration"},
        {"Добавление поезда", "Add train"}, {"Сначала выберите поезд в поле «Поезд».", "First select a train in the Train field."},
        {"Выберите поезд в списке.", "Select a train from the list."}, {"Выберите поезд для удаления.", "Select a train to delete."}, {"Поезд не выбран.", "No train selected."},
        {"Тип состава", "Consist type"}, {"Количество единиц", "Number of vehicles"}, {"Общая длина", "Total length"},
        {"Общая масса", "Total mass"}, {"Масса поезда", "Train mass"}, {"Порожний", "Empty"},
        {"Пользовательское", "Custom"}, {"Настройки Launcher", "Launcher settings"},
        {"Не удалось прочитать конфигурацию Launcher:", "Could not read Launcher configuration:"},
        {"Не удалось прочитать файл настроек:", "Could not read settings file:"},
        {"Не удалось сохранить настройки:", "Could not save settings:"}, {"Выберите корректное разрешение окна.", "Select a valid window resolution."},
        {"Ошибка сохранения настроек", "Settings save error"}, {"Не удалось определить файл main.lua выбранного сценария.", "Could not locate main.lua for the selected scenario."},
        {"Сначала выберите маршрут.", "Select a route first."}, {"Сначала выберите сценарий.", "Select a scenario first."},
        {"Запуск сервера", "Start server"}, {"Запуск дополнительного приложения", "Launch companion application"},
        {"Запуск Viewer", "Launch Viewer"}, {"Карта маршрута", "Route map"},
        {"Добавить пользовательский сервер", "Add custom server"}, {"Название:", "Name:"}, {"Адрес / IP:", "Address / IP:"},
        {"Порт:", "Port:"}, {"Не заполнены данные", "Missing information"}, {"Укажите название и адрес сервера.", "Enter a server name and address."},
        {"Удалить сервер «%1» из списка?", "Remove server \"%1\" from the list?"},
        {"Выбран сервер «%1».", "Selected server: \"%1\"."}, {"Ping:", "Ping:"},
        {"Не удалось открыть файл журнала:", "Could not open log file:"}, {"Не удалось открыть файл журнала: ", "Could not open log file: "}, {"Папка logs не найдена", "Logs folder not found"},
        {"Обновления", "Updates"}, {"Yandex", "Yandex"}, {"Mail.ru", "Mail.ru"}, {"Google", "Google"},
        {"Дата старта:", "Start date:"}, {"Генерация свободной поездки", "Free ride generation"},
        {"Выберите поезд...", "Select a train..."}, {"Поезд:", "Train:"}, {"＋ Добавить", "＋ Add"}, {"− Удалить", "− Remove"},
        {"Выберите стартовую траекторию или точку старта.", "Select a starting trajectory or starting point."},
        {"Стартовая траектория «%1» уже занята другим поездом.", "Starting trajectory \"%1\" is already occupied by another train."},
        {"Выберите направление на стартовой траектории.", "Select a direction on the starting trajectory."},
        {"Укажите координату старта.", "Specify the starting coordinate."}, {"Выбор сценария", "Scenario selection"},
        {"Описание", "Description"}, {"Созданные поезда", "Created trains"}, {"ВЛ80с-1274", "VL80s-1274"},
        {"да", "yes"}, {"нет", "no"}, {"В папке cfg/trains не найдено корректных XML-файлов поездов.", "No valid train XML files found in cfg/trains."},
        {"Нет", "No"}, {"Есть", "Yes"}, {"нет данных", "no data"}, {" м", " m"}, {" т", " t"},
        {"Подвижная единица", "Rolling stock unit"}, {"Не найден ModelName. Конфиг: %1", "ModelName not found. Config: %1"},
        {"ModelName должен быть относительным путём: %1", "ModelName must be a relative path: %1"},
        {"не требуется", "not required"}, {"прочитан", "read"}, {"не найден / недоступен", "not found / unavailable"},
        {"Добавление единицы", "Add rolling stock unit"}, {"Выберите подвижную единицу в каталоге.", "Select a rolling stock unit from the catalog."},
        {"Удаление единицы", "Remove rolling stock unit"}, {"Выберите единицу в ленте состава.", "Select a unit in the consist list."},
        {"Введите название поезда...", "Enter train name..."}, {"Например: MyPassengerTrain", "For example: MyPassengerTrain"},
        {"Только английские буквы A–Z, цифры, дефис и подчёркивание. Без .xml", "Only A–Z letters, digits, hyphens and underscores. No .xml extension"},
        {"Введите описание поезда...", "Enter train description..."}, {"Поезд без воздуха", "Train without air"},
        {"Имя файла (латиница):", "File name (Latin characters):"}, {"Название поезда:", "Train name:"},
        {"Зарядное давление:", "Charging pressure:"}, {"Начальное давление:", "Initial pressure:"}, {"Описание:", "Description:"},
        {"Название не задано", "Name not specified"}, {"Введите название поезда.", "Enter a train name."},
        {"Некорректное имя файла", "Invalid file name"}, {"Расширение .xml добавляется автоматически.", "The .xml extension is added automatically."},
        {"Сборка нового поезда", "Build new train"}, {"Откройте «Изменить имя поезда» и укажите имя XML-файла латиницей.", "Open Edit train name and enter the XML file name using Latin characters."},
        {"Невозможно сохранить поезд: %1.xml уже существует.", "Cannot save train: %1.xml already exists."},
        {"Старый файл не удалён", "Old file was not deleted"}, {"Имя файла обязательно должно быть написано латинскими буквами.", "The file name must use Latin characters."},
        {"Невозможно применить изменения: файл %1.xml уже существует.", "Cannot apply changes: file %1.xml already exists."},
        {"Удалить поезд «%1»?", "Delete train \"%1\"?"},
        {"В поезде «%1» есть несохранённые изменения. Сохранить их перед переключением?", "Train \"%1\" has unsaved changes. Save them before switching?"},
        {"Оставить без изменений", "Leave unchanged"},
        {"Невозможно сохранить поезд: укажите корректное имя XML-файла латиницей через «Изменить имя поезда».", "Cannot save train: enter a valid Latin-character XML file name using Edit train name."},
        {"В папке logs нет файлов", "No files in the logs folder"}, {"Доступные серверы", "Available servers"},
        {"▶ Запустить Viewer", "▶ Launch Viewer"}, {"⌖ Запустить карту маршрута", "⌖ Launch route map"},
        {"Например, Сервер друзей", "For example, Friends' server"}, {"IP-адрес или доменное имя", "IP address or domain name"},
        {"Удаление сервера", "Remove server"}, {"В папке screenshots пока нет изображений", "There are no images in the screenshots folder yet."},
        {"не выбрано", "not selected"}, {"Сценарий RRS (Lua).", "RRS scenario (Lua)."},
        {"Russian Railway Simulator · Версия %1", "Russian Railway Simulator · Version %1"},
        {"Не удалось открыть %1: %2", "Could not open %1: %2"}, {"В settings.xml не найдена секция Viewer.", "Viewer section not found in settings.xml."},
        {"В секции Viewer не найден параметр <%1>.", "Parameter <%1> not found in the Viewer section."},
        {"Не удалось записать %1: %2", "Could not write %1: %2"}, {"Не удалось сохранить %1: %2", "Could not save %1: %2"},
        {"В launcher_settings.xml не найдена секция Launcher_settings.", "Launcher_settings section not found in launcher_settings.xml."},
        {"В Launcher_settings не найден параметр <%1>.", "Parameter <%1> not found in Launcher_settings."},
        {"Ошибка формирования XML-файла.", "Error creating XML file."}, {"В конфиге не найдена основная модель", "Main model not found in config"},
        {"Не удалось открыть GLTF: %1", "Could not open GLTF: %1"}, {"Некорректный GLTF: %1", "Invalid GLTF: %1"},
        {"В модели нет BIN-буфера", "Model has no BIN buffer"}, {"Не найден BIN: %1", "BIN not found: %1"},
        {"Геометрия не найдена", "Geometry not found"},
        {"Геометрия загружена · узлов: %1 · изображений: %2/%3 · материалов с текстурой: %4", "Geometry loaded · nodes: %1 · images: %2/%3 · textured materials: %4"},
        {"Выберите подвижную единицу", "Select a rolling stock unit"}, {"не определена", "not identified"},
        {"Маршрут не выбран", "No route selected"}, {" · кэш", " · cache"}
    };
    return tr.value(source, source);
}

static bool gLauncherEnglish = false;

static void applyLauncherLanguage(QWidget *root, bool english)
{
    if (!root) return;
    gLauncherEnglish = english;
    const auto widgets = root->findChildren<QWidget *>();
    QList<QWidget *> all; all << root; all.append(widgets);
    for (QWidget *w : all) {
        if (auto *b = qobject_cast<QAbstractButton *>(w)) {
            if (!w->property("rrsSourceText").isValid()) w->setProperty("rrsSourceText", b->text());
            b->setText(launcherTranslation(w->property("rrsSourceText").toString(), english));
        } else if (auto *g = qobject_cast<QGroupBox *>(w)) {
            if (!w->property("rrsSourceText").isValid()) w->setProperty("rrsSourceText", g->title());
            g->setTitle(launcherTranslation(w->property("rrsSourceText").toString(), english));
        } else if (auto *l = qobject_cast<QLabel *>(w)) {
            if (!w->property("rrsSourceText").isValid()) w->setProperty("rrsSourceText", l->text());
            l->setText(launcherTranslation(w->property("rrsSourceText").toString(), english));
        }
        if (auto *list = qobject_cast<QListWidget *>(w)) {
            for (int i=0;i<list->count();++i) {
                QListWidgetItem *item = list->item(i);
                const int sourceRole = Qt::UserRole + 97;
                if (!item->data(sourceRole).isValid()) item->setData(sourceRole, item->text());
                item->setText(launcherTranslation(item->data(sourceRole).toString(), english));
            }
        }
        if (auto *edit = qobject_cast<QLineEdit *>(w)) {
            if (!w->property("rrsSourcePlaceholder").isValid()) w->setProperty("rrsSourcePlaceholder", edit->placeholderText());
            edit->setPlaceholderText(launcherTranslation(w->property("rrsSourcePlaceholder").toString(), english));
        }
        const auto actions = w->findChildren<QAction *>();
        for (QAction *action : actions) {
            if (!action->property("rrsSourceText").isValid()) action->setProperty("rrsSourceText", action->text());
            action->setText(launcherTranslation(action->property("rrsSourceText").toString(), english));
        }
        if (auto *tabs = qobject_cast<QTabWidget *>(w)) {
            if (!w->property("rrsSourceTabs").isValid()) {
                QStringList labels; for (int i=0;i<tabs->count();++i) labels << tabs->tabText(i);
                w->setProperty("rrsSourceTabs", labels);
            }
            const QStringList labels = w->property("rrsSourceTabs").toStringList();
            for (int i=0;i<qMin(tabs->count(), labels.size());++i) tabs->setTabText(i, launcherTranslation(labels.at(i), english));
        }
        if (auto *c = qobject_cast<QComboBox *>(w)) {
            if (!w->property("rrsSourceItems").isValid()) {
                QStringList items; for (int i=0;i<c->count();++i) items << c->itemText(i);
                w->setProperty("rrsSourceItems", items);
            }
            const QStringList originals = w->property("rrsSourceItems").toStringList();
            const QSignalBlocker blocker(c);
            for (int i=0;i<qMin(c->count(), originals.size());++i)
                c->setItemText(i, launcherTranslation(originals.at(i), english));
        }
    }
    if (root->isWindow()) {
        if (!root->property("rrsSourceTitle").isValid()) root->setProperty("rrsSourceTitle", root->windowTitle());
        root->setWindowTitle(launcherTranslation(root->property("rrsSourceTitle").toString(), english));
    }
    if (auto *mw = qobject_cast<QMainWindow *>(root)) {
        if (mw->statusBar()) {
            if (!mw->statusBar()->property("rrsSourceMessage").isValid())
                mw->statusBar()->setProperty("rrsSourceMessage", mw->statusBar()->currentMessage());
            mw->statusBar()->showMessage(launcherTranslation(mw->statusBar()->property("rrsSourceMessage").toString(), english));
        }
    }
}


class LauncherLiveTranslationFilter : public QObject
{
protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (auto *edit = qobject_cast<QLineEdit *>(watched)) {
            if (event->type() == QEvent::FocusIn && edit->property("rrsFocusPlaceholder").isValid()) {
                edit->setPlaceholderText(QString());
            } else if (event->type() == QEvent::FocusOut && edit->property("rrsFocusPlaceholder").isValid()) {
                if (edit->text().isEmpty())
                    edit->setPlaceholderText(launcherTranslation(edit->property("rrsFocusPlaceholder").toString(), gLauncherEnglish));
            }
        }
        if (event->type() == QEvent::Show) {
            if (auto *widget = qobject_cast<QWidget *>(watched))
                applyLauncherLanguage(widget, gLauncherEnglish);

            // Стандартные кнопки Qt зависят от системной локали.
            // В лаунчере фиксируем русские подписи во всех всплывающих окнах.
            if (auto *message = qobject_cast<QMessageBox *>(watched)) {
                message->setButtonText(QMessageBox::Ok, QStringLiteral("ОК"));
                message->setButtonText(QMessageBox::Yes, QStringLiteral("Да"));
                message->setButtonText(QMessageBox::No, QStringLiteral("Нет"));
                message->setButtonText(QMessageBox::Cancel, QStringLiteral("Отмена"));
                message->setButtonText(QMessageBox::Save, QStringLiteral("Сохранить"));
                message->setButtonText(QMessageBox::Close, QStringLiteral("Закрыть"));
                message->setButtonText(QMessageBox::Discard, QStringLiteral("Не сохранять"));
                message->setButtonText(QMessageBox::Apply, QStringLiteral("Применить"));
                message->setButtonText(QMessageBox::Reset, QStringLiteral("Сбросить"));
                message->setButtonText(QMessageBox::Retry, QStringLiteral("Повторить"));
                message->setButtonText(QMessageBox::Abort, QStringLiteral("Прервать"));
                message->setButtonText(QMessageBox::Ignore, QStringLiteral("Пропустить"));
                message->setButtonText(QMessageBox::Help, QStringLiteral("Справка"));
            }
            if (auto *buttons = qobject_cast<QDialogButtonBox *>(watched)) {
                const QList<QPair<QDialogButtonBox::StandardButton, QString>> labels = {
                    {QDialogButtonBox::Ok, QStringLiteral("ОК")},
                    {QDialogButtonBox::Open, QStringLiteral("Открыть")},
                    {QDialogButtonBox::Save, QStringLiteral("Сохранить")},
                    {QDialogButtonBox::Cancel, QStringLiteral("Отмена")},
                    {QDialogButtonBox::Close, QStringLiteral("Закрыть")},
                    {QDialogButtonBox::Discard, QStringLiteral("Не сохранять")},
                    {QDialogButtonBox::Apply, QStringLiteral("Применить")},
                    {QDialogButtonBox::Reset, QStringLiteral("Сбросить")},
                    {QDialogButtonBox::Retry, QStringLiteral("Повторить")},
                    {QDialogButtonBox::Abort, QStringLiteral("Прервать")},
                    {QDialogButtonBox::Yes, QStringLiteral("Да")},
                    {QDialogButtonBox::No, QStringLiteral("Нет")}
                };
                for (const auto &entry : labels) {
                    if (QAbstractButton *button = buttons->button(entry.first))
                        button->setText(entry.second);
                }
            }
        }
        return QObject::eventFilter(watched, event);
    }
};

// Блокирует элементы генератора до выбора маршрута и показывает понятное уведомление.
class RouteSelectionGuard : public QObject
{
public:
    RouteSelectionGuard(QComboBox *routeSelector, QWidget *messageParent)
        : QObject(messageParent), m_routeSelector(routeSelector), m_messageParent(messageParent) {}

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (!m_routeSelector || !m_routeSelector->currentData().toString().isEmpty())
            return QObject::eventFilter(watched, event);

        const QEvent::Type type = event->type();
        if (type == QEvent::MouseButtonPress || type == QEvent::MouseButtonDblClick ||
            type == QEvent::KeyPress || type == QEvent::Wheel || type == QEvent::FocusIn) {
            if (type != QEvent::FocusIn) {
                QMessageBox::information(m_messageParent, QStringLiteral("Маршрут не выбран"),
                    QStringLiteral("Сначала выберите маршрут.") );
            }
            return true;
        }
        return QObject::eventFilter(watched, event);
    }

private:
    QPointer<QComboBox> m_routeSelector;
    QWidget *m_messageParent = nullptr;
};

// Допустимое имя файла поезда: только латинские буквы, цифры, дефис и подчёркивание.
static bool isValidTrainFileName(const QString &name)
{
    static const QRegularExpression pattern(QStringLiteral("^[A-Za-z0-9_-]+$"));
    return pattern.match(name).hasMatch();
}

// Записывает конфигурацию поезда в XML, совместимый со структурой,
// которую Launcher читает из cfg/trains.
static bool saveTrainConfig(const QString &path, const QString &title,
                            const QString &description, double chargingPressure,
                            double initMainResPressure, bool noAir,
                            const QVariantList &blocks, QString *errorMessage = nullptr)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (errorMessage) *errorMessage = file.errorString();
        return false;
    }

    QXmlStreamWriter xml(&file);
    xml.setAutoFormatting(true);
    xml.setAutoFormattingIndent(4);
    xml.writeStartDocument(QStringLiteral("1.0"));
    xml.writeStartElement(QStringLiteral("Config"));
    xml.writeStartElement(QStringLiteral("Common"));
    xml.writeTextElement(QStringLiteral("Title"), title);
    xml.writeTextElement(QStringLiteral("Description"), description);
    xml.writeTextElement(QStringLiteral("ChargingPressure"), QString::number(chargingPressure, 'g', 15));
    xml.writeTextElement(QStringLiteral("InitMainResPressure"), QString::number(initMainResPressure, 'g', 15));
    xml.writeTextElement(QStringLiteral("NoAir"), noAir ? QStringLiteral("1") : QStringLiteral("0"));
    xml.writeEndElement(); // Common

    // В редакторе каждая физическая подвижная единица хранится отдельной
    // записью. При формировании XML объединяем одинаковые соседние/повторные
    // записи в один Vehicle и увеличиваем Count.
    QVariantList groupedVehicles;
    QHash<QString, int> groupedIndex;
    const QStringList identityFields = {
        QStringLiteral("ModuleConfigDir"), QStringLiteral("ModuleConfig"),
        QStringLiteral("IsOrientationForward"), QStringLiteral("PayloadCoeff"),
        QStringLiteral("IsBrakeShoes")
    };
    for (const QVariant &entry : blocks) {
        QVariantMap vehicle = entry.toMap();
        if (vehicle.value("ModuleConfig").toString().trimmed().isEmpty()) continue;
        if (vehicle.value("IsOrientationForward").toString().isEmpty())
            vehicle["IsOrientationForward"] = QStringLiteral("1");
        if (vehicle.value("PayloadCoeff").toString().isEmpty())
            vehicle["PayloadCoeff"] = QStringLiteral("1");
        if (vehicle.value("IsBrakeShoes").toString().isEmpty())
            vehicle["IsBrakeShoes"] = QStringLiteral("0");

        QString key;
        for (const QString &field : identityFields)
            key += vehicle.value(field).toString() + QChar(0x1f);
        const int count = qMax(1, vehicle.value("Count", 1).toInt());
        if (groupedIndex.contains(key)) {
            const int index = groupedIndex.value(key);
            QVariantMap existing = groupedVehicles[index].toMap();
            existing["Count"] = existing.value("Count", 1).toInt() + count;
            groupedVehicles[index] = existing;
        } else {
            vehicle["Count"] = count;
            groupedIndex.insert(key, groupedVehicles.size());
            groupedVehicles.append(vehicle);
        }
    }

    for (const QVariant &entry : groupedVehicles) {
        const QVariantMap vehicle = entry.toMap();
        xml.writeStartElement(QStringLiteral("Vehicle"));
        const QStringList fields = {
            QStringLiteral("ModuleConfigDir"), QStringLiteral("ModuleConfig"),
            QStringLiteral("IsOrientationForward"), QStringLiteral("PayloadCoeff"),
            QStringLiteral("Count"), QStringLiteral("IsBrakeShoes")
        };
        for (const QString &field : fields)
            xml.writeTextElement(field, vehicle.value(field).toString());
        xml.writeEndElement(); // Vehicle
    }

    xml.writeEndElement(); // Config
    xml.writeEndDocument();
    if (!file.commit()) {
        if (errorMessage) *errorMessage = file.errorString().isEmpty()
            ? QStringLiteral("Ошибка формирования XML-файла.") : file.errorString();
        return false;
    }
    return true;
}

// Принимаем только XML конфигурации подвижной единицы: корневой Config
// должен содержать непосредственные дочерние Vehicle и Model/ModelName.
static bool isVehicleConfigFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    QXmlStreamReader xml(&file);
    int depth = 0;
    bool validRoot = false;
    bool hasVehicle = false;
    bool hasMainModel = false;
    bool insideTopLevelModel = false;
    while (!xml.atEnd()) {
        xml.readNext();
        if (xml.isStartElement()) {
            if (depth == 0 && xml.name() == QStringLiteral("Config")) validRoot = true;
            if (depth == 1 && xml.name() == QStringLiteral("Vehicle")) hasVehicle = true;
            if (depth == 1 && xml.name() == QStringLiteral("Model")) insideTopLevelModel = true;
            else if (insideTopLevelModel && depth == 2 && xml.name() == QStringLiteral("ModelName")) {
                if (!xml.readElementText().trimmed().isEmpty()) hasMainModel = true;
                continue;
            }
            ++depth;
        } else if (xml.isEndElement()) {
            --depth;
            if (depth == 1 && xml.name() == QStringLiteral("Model")) insideTopLevelModel = false;
        }
    }
    return !xml.hasError() && validRoot && hasVehicle && hasMainModel;
}



// Возвращает ModelName из первого непосредственного блока Model внутри Config.
// Путь из XML всегда относительный к <корень симулятора>/data/models.
static QString readPrimaryModelName(const QString &configPath)
{
    QFile file(configPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};

    QString text = QString::fromUtf8(file.readAll());
    // Убираем XML-комментарии, чтобы закомментированные Model не участвовали в поиске.
    text.remove(QRegularExpression(QStringLiteral("<!--[\\s\\S]*?-->")));

    // Берём только первый активный блок Model верхнего уровня.
    const QRegularExpression modelBlock(
        QStringLiteral("<Model\\s*>([\\s\\S]*?)</Model\\s*>"),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch modelMatch = modelBlock.match(text);
    if (!modelMatch.hasMatch())
        return {};

    const QRegularExpression modelNameTag(
        QStringLiteral("<ModelName\\s*>([\\s\\S]*?)</ModelName\\s*>"),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch nameMatch = modelNameTag.match(modelMatch.captured(1));
    if (!nameMatch.hasMatch())
        return {};

    QString value = nameMatch.captured(1).trimmed();
    value.replace(QStringLiteral("&amp;"), QStringLiteral("&"));
    value.replace(QStringLiteral("&lt;"), QStringLiteral("<"));
    value.replace(QStringLiteral("&gt;"), QStringLiteral(">"));
    value.replace(QStringLiteral("&quot;"), QStringLiteral("\""));
    value.replace(QStringLiteral("&apos;"), QStringLiteral("'"));
    return value;
}

// Постоянный путь к миниатюре. Ключ меняется при изменении XML конфигурации,
// GLTF, BIN, текстур или используемого ktx.exe, поэтому устаревшие карточки
// автоматически перестают использоваться.
static QString persistentThumbnailCachePath(const QString &simulatorRoot,
                                            const QString &unitName,
                                            const QString &configPath,
                                            const QString &modelsRoot,
                                            const QString &ktxToolPath)
{
    QStringList signature;
    auto appendFileSignature = [&signature](const QString &path) {
        if (path.isEmpty()) return;
        const QFileInfo info(path);
        if (!info.exists() || !info.isFile()) {
            signature.append(QDir::cleanPath(QFileInfo(path).absoluteFilePath()) + QStringLiteral("|missing"));
            return;
        }
        signature.append(info.canonicalFilePath() + QStringLiteral("|") +
                         QString::number(info.size()) + QStringLiteral("|") +
                         QString::number(info.lastModified().toMSecsSinceEpoch()));
    };

    signature.append(QStringLiteral("thumbnail-render-v3-3x"));
    appendFileSignature(configPath);
    appendFileSignature(ktxToolPath);

    QStringList modelNames;
    QFile configFile(configPath);
    if (configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString xml = QString::fromUtf8(configFile.readAll());
        xml.remove(QRegularExpression(QStringLiteral("<!--[\\s\\S]*?-->")));
        const QRegularExpression modelBlock(
            QStringLiteral("<Model\\s*>([\\s\\S]*?)</Model\\s*>"),
            QRegularExpression::CaseInsensitiveOption);
        const QRegularExpression modelNameTag(
            QStringLiteral("<ModelName\\s*>([\\s\\S]*?)</ModelName\\s*>"),
            QRegularExpression::CaseInsensitiveOption);
        auto modelMatches = modelBlock.globalMatch(xml);
        while (modelMatches.hasNext()) {
            const auto modelMatch = modelMatches.next();
            const auto nameMatch = modelNameTag.match(modelMatch.captured(1));
            if (!nameMatch.hasMatch()) continue;
            QString name = nameMatch.captured(1).trimmed();
            name.replace(QStringLiteral("&amp;"), QStringLiteral("&"));
            name.replace(QStringLiteral("&lt;"), QStringLiteral("<"));
            name.replace(QStringLiteral("&gt;"), QStringLiteral(">"));
            name.replace(QStringLiteral("&quot;"), QStringLiteral("\""));
            name.replace(QStringLiteral("&apos;"), QStringLiteral("'"));
            if (!name.isEmpty()) modelNames.append(name);
        }
    }

    for (const QString &modelName : modelNames) {
        QString relative = QDir::fromNativeSeparators(modelName.trimmed());
        while (relative.startsWith(QStringLiteral("./"))) relative.remove(0, 2);
        if (QDir::isAbsolutePath(relative) ||
            QRegularExpression(QStringLiteral("^[A-Za-z]:")).match(relative).hasMatch())
            continue;

        const QString modelPath = QDir::cleanPath(QDir(modelsRoot).absoluteFilePath(relative));
        appendFileSignature(modelPath);

        QFile gltfFile(modelPath);
        if (!gltfFile.open(QIODevice::ReadOnly)) continue;
        QJsonParseError parseError{};
        const QJsonDocument document = QJsonDocument::fromJson(gltfFile.readAll(), &parseError);
        if (!document.isObject() || parseError.error != QJsonParseError::NoError) continue;

        const QJsonObject root = document.object();
        const QJsonArray buffers = root.value(QStringLiteral("buffers")).toArray();
        for (const QJsonValue &value : buffers) {
            QString uri = value.toObject().value(QStringLiteral("uri")).toString();
            if (uri.isEmpty() || uri.startsWith(QStringLiteral("data:"))) continue;
            uri = QUrl::fromPercentEncoding(uri.toUtf8());
            uri = QDir::fromNativeSeparators(uri);
            appendFileSignature(QFileInfo(modelPath).dir().filePath(uri));
        }
        const QJsonArray images = root.value(QStringLiteral("images")).toArray();
        for (const QJsonValue &value : images) {
            QString uri = value.toObject().value(QStringLiteral("uri")).toString();
            if (uri.isEmpty() || uri.startsWith(QStringLiteral("data:"))) continue;
            uri = QUrl::fromPercentEncoding(uri.toUtf8());
            uri = QDir::fromNativeSeparators(uri);
            appendFileSignature(QFileInfo(modelPath).dir().filePath(uri));
        }
    }

    const QByteArray digest = QCryptographicHash::hash(
        signature.join(QLatin1Char('\n')).toUtf8(), QCryptographicHash::Sha256).toHex();
    const QString cacheDirectory = QDir(simulatorRoot).filePath(QStringLiteral("cfg/launcher/cards"));

    // Читаемое имя подвижной единицы в имени файла. Недопустимые для Windows
    // символы заменяем подчёркиванием; длинные имена ограничиваем.
    QString safeName = unitName.trimmed();
    safeName.replace(QRegularExpression(QStringLiteral("[<>:\\\"/\\\\|?*\\x00-\\x1F]")),
                     QStringLiteral("_"));
    safeName.replace(QRegularExpression(QStringLiteral("\\s+")), QStringLiteral("_"));
    safeName = safeName.left(100);
    if (safeName.isEmpty()) safeName = QStringLiteral("vehicle");

    // Короткий отпечаток сохраняет уникальность и обновление кэша при изменении
    // конфигурации/модели/текстур, при этом имя подвижной единицы остаётся видимым.
    const QString fileName = safeName + QStringLiteral("_") +
        QString::fromLatin1(digest.left(12)) + QStringLiteral(".png");
    return QDir(cacheDirectory).filePath(fileName);
}

static std::atomic_bool gFaceCullingEnabled{true};

class GltfPreviewWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    struct Vertex { float x, y, z, u, v, nx, ny, nz, r, g, b, a; };
    struct DrawBatch {
        QVector<Vertex> data;
        int texture = -1;
        QVector4D baseColorFactor{1,1,1,1};
        QString alphaMode = QStringLiteral("OPAQUE");
        float alphaCutoff = 0.5f;
        bool doubleSided = false;
    };
    struct CachedModel {
        QVector<DrawBatch> batches;
        QVector<QImage> textureImages;
        QVector3D center;
        float radius = 10.0f;
        QString status;
    };
    static QHash<QString, CachedModel> &modelCache() {
        static QHash<QString, CachedModel> cache;
        return cache;
    }
    static QRecursiveMutex &modelCacheMutex() {
        static QRecursiveMutex mutex;
        return mutex;
    }
public:
    // Готовые миниатюры разделяются между карточками состава.
    static QHash<QString, QPixmap> &thumbnailCache() {
        static QHash<QString, QPixmap> cache;
        return cache;
    }
    static QHash<QString, QList<QPointer<QLabel>>> &pendingThumbnails() {
        static QHash<QString, QList<QPointer<QLabel>>> pending;
        return pending;
    }

    explicit GltfPreviewWidget(QWidget *parent=nullptr, float initialCameraZoom=2.0f)
        : QOpenGLWidget(parent), defaultCameraZoom(qBound(0.2f, initialCameraZoom, 8.0f)) {
        zoom = defaultCameraZoom;
        setMinimumHeight(190); setFocusPolicy(Qt::StrongFocus);
        setStyleSheet("background:#1f252d; border:1px solid #394757; border-radius:6px;");

        // Overlay виджетов Qt вместо текста, нарисованного непосредственно в OpenGL.
        // Так кириллица не зависит от состояния/масштабирования OpenGL-контекста.
        loadingLabel = new QLabel(QStringLiteral("Загрузка модели…"), this);
        loadingLabel->setAlignment(Qt::AlignCenter);
        loadingLabel->setStyleSheet(
            "QLabel { color:#d5e2f2; background:transparent; border:0; "
            "font-size:14px; font-weight:600; }");
        loadingLabel->hide();

        loadingProgress = new QProgressBar(this);
        loadingProgress->setRange(0, 0); // Неопределённая длительность загрузки.
        loadingProgress->setTextVisible(false);
        loadingProgress->setFixedHeight(8);
        loadingProgress->setStyleSheet(
            "QProgressBar { background:#303b49; border:1px solid #46566a; "
            "border-radius:4px; } "
            "QProgressBar::chunk { background:#3294df; border-radius:3px; }");
        loadingProgress->hide();
    }
    ~GltfPreviewWidget() override {
        ++loadGeneration;
        // Не допускаем уничтожения виджета, пока фоновая задача использует его CPU-данные.
        loadTasks.waitForFinished();
    }
    void setThumbnailMode() {
        // Карточка состава показывает фиксированный боковой ракурс без управления мышью.
        // Загрузкой миниатюры управляет единый overlay карточки; собственный
        // overlay GL-виджета здесь отключён, чтобы индикаторы не дублировались.
        thumbnailMode = true;
        loadingLabel->hide();
        loadingProgress->hide();
        setFixedSize(396, 264);
        setFocusPolicy(Qt::NoFocus);
        setAttribute(Qt::WA_TransparentForMouseEvents, true);
        yaw = 90.0f;
        pitch = 0.0f;
        zoom = 1.15f;
        pan = QVector2D();
    }
    void setStatusText(const QString &text) { status = text; update(); }
    bool isLoading() const { return loading.load(std::memory_order_acquire); }

    // Запуск CPU-загрузки в пуле потоков. OpenGL остаётся в GUI-потоке.
    void loadConfigSceneAsync(const QString &configPath, const QString &modelsRoot,
                              const QString &ktxToolPath = QString()) {
        const quint64 generation = ++loadGeneration;
        // GUI-поток только показывает состояние загрузки. Геометрия подготавливается
        // в фоне, а paintGL не читает её до завершения фоновой задачи.
        loading.store(true, std::memory_order_release);
        status = QStringLiteral("Загрузка модели…");
        if (!thumbnailMode) {
            updateLoadingOverlayGeometry();
            loadingLabel->show();
            loadingProgress->show();
            loadingLabel->raise();
            loadingProgress->raise();
        }
        update();

        QPointer<GltfPreviewWidget> guard(this);
        loadTasks.addFuture(QtConcurrent::run([guard, configPath, modelsRoot, ktxToolPath, generation]() {
            if (!guard) return;
            {
                QMutexLocker<QRecursiveMutex> locker(&guard->loadMutex);
                if (!guard || guard->loadGeneration.load() != generation) return;
                guard->loadConfigScene(configPath, modelsRoot, ktxToolPath);
            }
            if (!guard) return;
            QMetaObject::invokeMethod(guard, [guard, generation]() {
                if (!guard || guard->loadGeneration.load() != generation) return;
                guard->loading.store(false, std::memory_order_release);
                guard->loadingLabel->hide();
                guard->loadingProgress->hide();
                guard->update();
            }, Qt::QueuedConnection);
        }));
    }

void loadModel(const QString &path, const QString &ktxToolPath = QString()) {
        QMutexLocker<QRecursiveMutex> locker(&loadMutex);
        QMutexLocker<QRecursiveMutex> cacheLocker(&modelCacheMutex());
        batches.clear(); textureImages.clear(); modelLabel=QFileInfo(path).fileName();
        if (path.isEmpty()) { status="В конфиге не найдена основная модель"; requestRepaintFromLoader(); return; }

        // Кэш CPU-геометрии и декодированных текстур общий для всех окон и миниатюр.
        // Учитываем время изменения GLTF, чтобы после обновления модели кэш обновился.
        const QFileInfo modelInfo(path);
        const QString cacheKey = modelInfo.canonicalFilePath() + "|" +
            QString::number(modelInfo.lastModified().toMSecsSinceEpoch()) + "|" + ktxToolPath;
        auto &cache = modelCache();
        const auto cached = cache.constFind(cacheKey);
        if (cached != cache.constEnd()) {
            batches = cached->batches;
            textureImages = cached->textureImages;
            center = cached->center;
            radius = cached->radius;
            status = cached->status + " · кэш";
            uploadedTextures = false;
            textureIds.clear();
            requestRepaintFromLoader();
            return;
        }

        QFile f(path);
        if(!f.open(QIODevice::ReadOnly)){ status=QString("Не удалось открыть GLTF: %1").arg(path); requestRepaintFromLoader(); return; }
        QJsonParseError parseError{};
        QJsonDocument doc=QJsonDocument::fromJson(f.readAll(), &parseError);
        if(!doc.isObject()){status=QString("Некорректный GLTF: %1").arg(parseError.errorString());requestRepaintFromLoader();return;}
        QJsonObject root=doc.object();
        QJsonArray bufs=root.value("buffers").toArray();
        if(bufs.isEmpty()){status="В модели нет BIN-буфера";requestRepaintFromLoader();return;}
        QString uri=bufs.first().toObject().value("uri").toString();
        uri=QDir::fromNativeSeparators(uri);
        QFile bf(QFileInfo(path).dir().filePath(uri));
        if(!bf.open(QIODevice::ReadOnly)){status=QString("Не найден BIN: %1").arg(bf.fileName());requestRepaintFromLoader();return;}
        QByteArray bin=bf.readAll();

        // Decode KTX2 files into a private temporary directory. Source simulator files stay read-only.
        QJsonArray images=root.value("images").toArray();
        QJsonArray textures=root.value("textures").toArray();
        textureImages.resize(images.size());
        QVector<bool> baseColorImageUsed(images.size(), false);
        const QJsonArray previewMaterials=root.value("materials").toArray();
        for (const QJsonValue &materialValue : previewMaterials) {
            const QJsonObject pbr=materialValue.toObject().value("pbrMetallicRoughness").toObject();
            const int textureIndex=pbr.value("baseColorTexture").toObject().value("index").toInt(-1);
            if(textureIndex>=0 && textureIndex<textures.size()) {
                const int imageIndex=textures[textureIndex].toObject().value("source").toInt(-1);
                if(imageIndex>=0 && imageIndex<baseColorImageUsed.size()) baseColorImageUsed[imageIndex]=true;
            }
        }
        for (int i=0;i<images.size();++i) {
            if (!baseColorImageUsed[i]) continue;
            QString imageUri=images[i].toObject().value("uri").toString();
            imageUri=QUrl::fromPercentEncoding(imageUri.toUtf8());
            imageUri.replace('\\', '/');
            imageUri=QDir::fromNativeSeparators(imageUri);
            const QString source=QFileInfo(path).dir().filePath(imageUri);
            if (!QFileInfo::exists(source)) continue; // Белая текстура будет использована как fallback.
            QImage img;
            if (imageUri.toLower().endsWith(".ktx2")) {
                if (ktxToolPath.isEmpty() || !QFileInfo::exists(ktxToolPath)) continue;
                const QString output=textureTemp.path()+QString("/texture_%1.png").arg(i);
                QProcess proc;
                proc.start(ktxToolPath, {"extract","--transcode","rgba8",source,output});
                if (proc.waitForStarted(3000) && proc.waitForFinished(30000) &&
                    proc.exitStatus()==QProcess::NormalExit && proc.exitCode()==0)
                    img.load(output);
            } else {
                img.load(source);
            }
            if (!img.isNull()) textureImages[i]=img.convertToFormat(QImage::Format_RGBA8888);
        }

        // Не переклассифицируем GLTF alphaMode по глобальной статистике текстуры.
        // В одной atlas-текстуре могут одновременно находиться непрозрачный корпус,
        // вырезы и действительно полупрозрачные детали. Процент альфа-пикселей
        // по всей картинке не описывает конкретный материал/участок UV.

        QJsonArray views=root.value("bufferViews").toArray(), acc=root.value("accessors").toArray();
        QJsonArray meshes=root.value("meshes").toArray(), materials=root.value("materials").toArray();
        QJsonArray nodes=root.value("nodes").toArray();
        QVector<QPair<int,QMatrix4x4>> sceneMeshes;
        std::function<void(int,const QMatrix4x4&)> visitNode = [&](int nodeIndex, const QMatrix4x4 &parent) {
            if(nodeIndex<0 || nodeIndex>=nodes.size()) return;
            const QJsonObject node=nodes[nodeIndex].toObject();
            QMatrix4x4 local;
            if(node.contains("matrix")) {
                const QJsonArray matrix=node.value("matrix").toArray();
                if(matrix.size()==16) for(int col=0;col<4;++col) for(int row=0;row<4;++row)
                    local(row,col)=float(matrix[col*4+row].toDouble());
            } else {
                const QJsonArray t=node.value("translation").toArray();
                if(t.size()==3) local.translate(float(t[0].toDouble()),float(t[1].toDouble()),float(t[2].toDouble()));
                const QJsonArray r=node.value("rotation").toArray();
                if(r.size()==4) local.rotate(QQuaternion(float(r[3].toDouble()),float(r[0].toDouble()),
                                                         float(r[1].toDouble()),float(r[2].toDouble())));
                const QJsonArray sc=node.value("scale").toArray();
                if(sc.size()==3) local.scale(float(sc[0].toDouble()),float(sc[1].toDouble()),float(sc[2].toDouble()));
            }
            const QMatrix4x4 world=parent*local;
            const int meshIndex=node.value("mesh").toInt(-1);
            if(meshIndex>=0 && meshIndex<meshes.size()) sceneMeshes.append(qMakePair(meshIndex,world));
            for(const auto &child:node.value("children").toArray()) visitNode(child.toInt(-1),world);
        };
        const QJsonArray scenes=root.value("scenes").toArray();
        const int sceneIndex=root.value("scene").toInt(0);
        if(sceneIndex>=0 && sceneIndex<scenes.size()) {
            for(const auto &rootNode:scenes[sceneIndex].toObject().value("nodes").toArray()) {
                QMatrix4x4 identity; visitNode(rootNode.toInt(-1),identity);
            }
        } else {
            for(int ni=0;ni<nodes.size();++ni) if(nodes[ni].toObject().contains("mesh")) {
                QMatrix4x4 identity; visitNode(ni,identity);
            }
        }
        for(const auto &sceneMesh:sceneMeshes) {
            const QJsonObject meshValue=meshes[sceneMesh.first].toObject();
            const QMatrix4x4 nodeTransform=sceneMesh.second;
            for(const auto &primitiveValue:meshValue.value("primitives").toArray()) {
                QJsonObject prim=primitiveValue.toObject();
                QJsonObject attrs=prim.value("attributes").toObject();
                int posIndex=attrs.value("POSITION").toInt(-1);
                if(posIndex<0 || posIndex>=acc.size()) continue;
                auto readAccessor=[&](int accessorIndex, int components, QVector<float> &out)->bool {
                    if(accessorIndex<0 || accessorIndex>=acc.size()) return false;
                    QJsonObject a=acc[accessorIndex].toObject();
                    int viewIndex=a.value("bufferView").toInt(-1);
                    if(viewIndex<0 || viewIndex>=views.size()) return false;
                    QJsonObject view=views[viewIndex].toObject();
                    int componentType=a.value("componentType").toInt();
                    int componentBytes=(componentType==5126 || componentType==5125)?4:
                                       (componentType==5123?2:(componentType==5121?1:0));
                    if(componentBytes==0) return false;
                    int count=a.value("count").toInt();
                    int stride=view.value("byteStride").toInt(components*componentBytes);
                    int offset=view.value("byteOffset").toInt()+a.value("byteOffset").toInt();
                    out.resize(count*components);
                    for(int n=0;n<count;++n) for(int c=0;c<components;++c) {
                        int at=offset+n*stride+c*componentBytes;
                        if(at+componentBytes>bin.size()) return false;
                        float value=0;
                        if(componentType==5126) memcpy(&value,bin.constData()+at,4);
                        else if(componentType==5123){quint16 q;memcpy(&q,bin.constData()+at,2);value=q;}
                        else if(componentType==5121) value=(uchar)bin[at];
                        else if(componentType==5125){quint32 q;memcpy(&q,bin.constData()+at,4);value=float(q);}
                        out[n*components+c]=value;
                    }
                    return true;
                };
                QVector<float> positions, uvs, normals, colors;
                if(!readAccessor(posIndex,3,positions)) continue;
                const int uvIndex=attrs.value("TEXCOORD_0").toInt(-1);
                const bool hasUv=readAccessor(uvIndex,2,uvs) && uvs.size()/2==positions.size()/3;
                const int normalIndex=attrs.value("NORMAL").toInt(-1);
                const bool hasNormals=readAccessor(normalIndex,3,normals) && normals.size()==positions.size();
                const int colorIndex=attrs.value("COLOR_0").toInt(-1);
                int colorComponents=3;
                if(colorIndex>=0 && colorIndex<acc.size() && acc[colorIndex].toObject().value("type").toString()==QStringLiteral("VEC4")) colorComponents=4;
                const bool hasColors=readAccessor(colorIndex,colorComponents,colors) && colors.size()/colorComponents==positions.size()/3;
                const QMatrix3x3 normalTransform=nodeTransform.normalMatrix();
                QVector<quint32> indices;
                if(prim.contains("indices")) {
                    int indexAccessor=prim.value("indices").toInt(-1);
                    if(indexAccessor<0 || indexAccessor>=acc.size()) continue;
                    QJsonObject ia=acc[indexAccessor].toObject();
                    int vi=ia.value("bufferView").toInt(-1);
                    if(vi<0 || vi>=views.size()) continue;
                    QJsonObject vw=views[vi].toObject();
                    int ct=ia.value("componentType").toInt();
                    int bytes=ct==5125?4:(ct==5123?2:(ct==5121?1:0));
                    if(!bytes) continue;
                    int off=vw.value("byteOffset").toInt()+ia.value("byteOffset").toInt();
                    int count=ia.value("count").toInt();
                    for(int n=0;n<count;++n) {
                        int at=off+n*bytes; if(at+bytes>bin.size()) break;
                        quint32 q=0;
                        if(bytes==4) memcpy(&q,bin.constData()+at,4);
                        else if(bytes==2){quint16 t;memcpy(&t,bin.constData()+at,2);q=t;}
                        else q=(uchar)bin[at];
                        indices.append(q);
                    }
                } else {
                    for(int n=0;n<positions.size()/3;++n) indices.append(quint32(n));
                }
                DrawBatch batch;
                int materialIndex=prim.value("material").toInt(-1);
                if(materialIndex>=0 && materialIndex<materials.size()) {
                    const QJsonObject material=materials[materialIndex].toObject();
                    const QJsonObject pbr=material.value("pbrMetallicRoughness").toObject();
                    const QJsonArray factor=pbr.value("baseColorFactor").toArray();
                    if(factor.size()==4)
                        batch.baseColorFactor=QVector4D(float(factor[0].toDouble(1.0)),
                            float(factor[1].toDouble(1.0)),float(factor[2].toDouble(1.0)),
                            float(factor[3].toDouble(1.0)));
                    batch.alphaMode=material.value("alphaMode").toString(QStringLiteral("OPAQUE")).toUpper();
                    batch.alphaCutoff=float(material.value("alphaCutoff").toDouble(0.5));
                    batch.doubleSided=material.value("doubleSided").toBool(false);
                    // У экспортированных из Blender материалов с именем *masked
                    // alphaMode иногда ошибочно выставлен в BLEND. Для кузовных,
                    // внутренних и прочих cutout-материалов это вызывает сортировку
                    // целых больших мешей как прозрачных и потерю записи глубины.
                    // Сохраняем альфа-канал текстуры, но используем корректный MASK.
                    const QString materialName = material.value("name").toString().toLower();
                    if (materialName.contains(QStringLiteral("masked")) &&
                        batch.alphaMode == QStringLiteral("BLEND"))
                        batch.alphaMode = QStringLiteral("MASK");
                    const int baseTextureIndex=pbr.value("baseColorTexture").toObject().value("index").toInt(-1);
                    if(baseTextureIndex>=0 && baseTextureIndex<textures.size()) {
                        batch.texture=textures[baseTextureIndex].toObject().value("source").toInt(-1);
                    }
                }
                for(quint32 idx:indices) {
                    int p=int(idx)*3;
                    if(p+2>=positions.size()) continue;
                    const QVector3D transformed=nodeTransform.map(QVector3D(positions[p],positions[p+1],positions[p+2]));
                    QVector3D normal(0.0f, 1.0f, 0.0f);
                    if (hasNormals) {
                        const QVector3D sourceNormal(normals[p], normals[p+1], normals[p+2]);
                        // QMatrix3x3 в Qt 6.12 не поддерживает умножение на QVector3D.
                        // Применяем normal matrix явно, по компонентам.
                        const QVector3D transformedNormal(
                            normalTransform(0,0) * sourceNormal.x() + normalTransform(0,1) * sourceNormal.y() + normalTransform(0,2) * sourceNormal.z(),
                            normalTransform(1,0) * sourceNormal.x() + normalTransform(1,1) * sourceNormal.y() + normalTransform(1,2) * sourceNormal.z(),
                            normalTransform(2,0) * sourceNormal.x() + normalTransform(2,1) * sourceNormal.y() + normalTransform(2,2) * sourceNormal.z());
                        normal = transformedNormal.normalized();
                    }
                    const int vertexIndex=int(idx);
                    float cr=1.0f, cg=1.0f, cb=1.0f, ca=1.0f;
                    if (hasColors) {
                        const int c=vertexIndex*colorComponents;
                        cr=colors[c]; cg=colors[c+1]; cb=colors[c+2];
                        if (colorComponents==4) ca=colors[c+3];
                    }
                    Vertex v{transformed.x(),transformed.y(),transformed.z(),0,0,
                             normal.x(),normal.y(),normal.z(),cr,cg,cb,ca};
                    if(hasUv){v.u=uvs[vertexIndex*2];v.v=uvs[vertexIndex*2+1];}
                    batch.data.append(v);
                }
                if(!batch.data.isEmpty()) batches.append(batch);
            }
        }
        QVector3D mn(1e30f,1e30f,1e30f), mx(-1e30f,-1e30f,-1e30f);
        int vertexCount=0;
        for(const auto &batch:batches) for(const auto &v:batch.data) {
            mn.setX(qMin(mn.x(),v.x)); mn.setY(qMin(mn.y(),v.y)); mn.setZ(qMin(mn.z(),v.z));
            mx.setX(qMax(mx.x(),v.x)); mx.setY(qMax(mx.y(),v.y)); mx.setZ(qMax(mx.z(),v.z)); ++vertexCount;
        }
        if(!vertexCount){status="Геометрия не найдена";requestRepaintFromLoader();return;}
        center=(mn+mx)*0.5f; radius=qMax(1.0f,(mx-mn).length()*0.5f);
        uploadedTextures=false;
        int textured=0; for(const auto &img:textureImages) if(!img.isNull()) ++textured;
        int texturedBatches=0; for(const auto &batch:batches) if(batch.texture>=0) ++texturedBatches;
        status=QString("Геометрия загружена · узлов: %1 · изображений: %2/%3 · материалов с текстурой: %4")
                   .arg(sceneMeshes.size()).arg(textured).arg(textureImages.size()).arg(texturedBatches);

        CachedModel cachedModel;
        cachedModel.batches = batches;
        cachedModel.textureImages = textureImages;
        cachedModel.center = center;
        cachedModel.radius = radius;
        cachedModel.status = status;
        // Ограничиваем размер кэша, чтобы большие составы не удерживали память бесконечно.
        if (cache.size() >= 24)
            cache.erase(cache.begin());
        cache.insert(cacheKey, cachedModel);
        requestRepaintFromLoader();
    }

    // Загружает всю составную модель из XML-конфигурации: каждый активный
    // блок Model получает собственные ModelShift/ModelRotate.
    void loadConfigScene(const QString &configPath, const QString &modelsRoot,
                         const QString &ktxToolPath = QString()) {
        QMutexLocker<QRecursiveMutex> locker(&loadMutex);
        struct ConfigModel { QString name; QVector3D shift; QVector3D rotate; };
        QVector<ConfigModel> entries;
        QFile file(configPath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            loadModel(QString());
            status = QStringLiteral("Не удалось открыть конфигурацию: ") + configPath;
            requestRepaintFromLoader();
            return;
        }
        QXmlStreamReader xml(&file);
        while (!xml.atEnd()) {
            xml.readNext();
            if (!xml.isStartElement() || xml.name().compare(QStringLiteral("Model"), Qt::CaseInsensitive) != 0)
                continue;
            ConfigModel entry;
            while (!(xml.isEndElement() && xml.name().compare(QStringLiteral("Model"), Qt::CaseInsensitive) == 0) && !xml.atEnd()) {
                xml.readNext();
                if (!xml.isStartElement()) continue;
                const QString tag = xml.name().toString();
                const QString value = xml.readElementText(QXmlStreamReader::SkipChildElements).trimmed();
                if (tag.compare(QStringLiteral("ModelName"), Qt::CaseInsensitive) == 0) entry.name = value;
                else if (tag.compare(QStringLiteral("ModelShift"), Qt::CaseInsensitive) == 0 ||
                         tag.compare(QStringLiteral("ModelRotate"), Qt::CaseInsensitive) == 0) {
                    const QStringList values = value.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
                    if (values.size() >= 3) {
                        const QVector3D v(values[0].toFloat(), values[1].toFloat(), values[2].toFloat());
                        if (tag.compare(QStringLiteral("ModelShift"), Qt::CaseInsensitive) == 0) entry.shift = v;
                        else entry.rotate = v;
                    }
                }
            }
            const QString name = entry.name.trimmed();
            const QFileInfo info(name);
            // Загружаем все модели, перечисленные в конфигурации, включая cabview.
            // Исключаем только вспомогательные служебные модели.
            const bool excluded =
                info.completeBaseName().endsWith(QStringLiteral("_light"), Qt::CaseInsensitive) ||
                name.endsWith(QStringLiteral("rail_skid.gltf"), Qt::CaseInsensitive) ||
                name.endsWith(QStringLiteral("Disk_end_of_train_bwd.gltf"), Qt::CaseInsensitive) ||
                name.endsWith(QStringLiteral("Disk_end_of_train_fwd.gltf"), Qt::CaseInsensitive);
            if (!name.isEmpty() && !excluded) entries.append(entry);
        }
        if (xml.hasError()) {
            loadModel(QString());
            status = QStringLiteral("Ошибка XML конфигурации: ") + xml.errorString();
            requestRepaintFromLoader();
            return;
        }
        if (entries.isEmpty()) {
            loadModel(QString());
            status = QStringLiteral("В конфигурации нет моделей для отображения");
            requestRepaintFromLoader();
            return;
        }

        QVector<DrawBatch> mergedBatches;
        QVector<QImage> mergedImages;
        for (const ConfigModel &entry : entries) {
            QString relative = QDir::fromNativeSeparators(entry.name);
            while (relative.startsWith(QStringLiteral("./"))) relative.remove(0, 2);
            if (QDir::isAbsolutePath(relative) || QRegularExpression(QStringLiteral("^[A-Za-z]:")).match(relative).hasMatch()) continue;
            const QString modelPath = QDir::cleanPath(QDir(modelsRoot).absoluteFilePath(relative));
            if (!QFileInfo::exists(modelPath)) continue;

            // Используем существующий GLTF-парсер, затем переносим его результат
            // в общий набор с трансформацией из соответствующего XML-блока.
            loadModel(modelPath, ktxToolPath);
            if (batches.isEmpty()) continue;
            QMatrix4x4 transform;
            transform.translate(entry.shift);
            transform.rotate(entry.rotate.x(), 1.0f, 0.0f, 0.0f);
            transform.rotate(entry.rotate.y(), 0.0f, 1.0f, 0.0f);
            transform.rotate(entry.rotate.z(), 0.0f, 0.0f, 1.0f);
            const int textureOffset = mergedImages.size();
            for (QImage image : textureImages) mergedImages.append(std::move(image));
            for (DrawBatch batch : batches) {
                if (batch.texture >= 0) batch.texture += textureOffset;
                const QMatrix3x3 normalTransform = transform.normalMatrix();
                for (Vertex &v : batch.data) {
                    const QVector3D p = transform.map(QVector3D(v.x, v.y, v.z));
                    const QVector3D sourceNormal(v.nx, v.ny, v.nz);
                    const QVector3D n(
                        normalTransform(0,0) * sourceNormal.x() + normalTransform(0,1) * sourceNormal.y() + normalTransform(0,2) * sourceNormal.z(),
                        normalTransform(1,0) * sourceNormal.x() + normalTransform(1,1) * sourceNormal.y() + normalTransform(1,2) * sourceNormal.z(),
                        normalTransform(2,0) * sourceNormal.x() + normalTransform(2,1) * sourceNormal.y() + normalTransform(2,2) * sourceNormal.z());
                    const QVector3D normalizedNormal = n.normalized();
                    v.x = p.x(); v.y = p.y(); v.z = p.z();
                    v.nx = normalizedNormal.x(); v.ny = normalizedNormal.y(); v.nz = normalizedNormal.z();
                }
                mergedBatches.append(std::move(batch));
            }
        }
        batches = std::move(mergedBatches);
        textureImages = std::move(mergedImages);
        if (batches.isEmpty()) {
            status = QStringLiteral("Не удалось загрузить геометрию моделей из конфигурации");
            requestRepaintFromLoader();
            return;
        }
        QVector3D mn(1e30f,1e30f,1e30f), mx(-1e30f,-1e30f,-1e30f);
        for (const DrawBatch &batch : batches) for (const Vertex &v : batch.data) {
            mn.setX(qMin(mn.x(), v.x)); mn.setY(qMin(mn.y(), v.y)); mn.setZ(qMin(mn.z(), v.z));
            mx.setX(qMax(mx.x(), v.x)); mx.setY(qMax(mx.y(), v.y)); mx.setZ(qMax(mx.z(), v.z));
        }
        center = (mn + mx) * 0.5f;
        radius = qMax(1.0f, (mx - mn).length() * 0.5f);
        modelLabel = QFileInfo(configPath).fileName();
        status = QStringLiteral("Составная модель загружена · частей: %1").arg(batches.size());
        uploadedTextures = false;
        textureIds.clear();
        requestRepaintFromLoader();
    }

    void requestRepaintFromLoader() {
        QMetaObject::invokeMethod(this, [this]() { update(); }, Qt::QueuedConnection);
    }

protected:
    void resizeEvent(QResizeEvent *event) override {
        QOpenGLWidget::resizeEvent(event);
        updateLoadingOverlayGeometry();
    }
    void updateLoadingOverlayGeometry() {
        if (!loadingLabel || !loadingProgress) return;
        const int overlayWidth = qMin(260, qMax(150, width() - 40));
        const int labelHeight = 24;
        const int barHeight = 8;
        const int gap = 9;
        const int totalHeight = labelHeight + gap + barHeight;
        const int left = (width() - overlayWidth) / 2;
        const int top = (height() - totalHeight) / 2;
        loadingLabel->setGeometry(left, top, overlayWidth, labelHeight);
        loadingProgress->setGeometry(left, top + labelHeight + gap, overlayWidth, barHeight);
    }
    void initializeGL() override {
        initializeOpenGLFunctions();
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glDisable(GL_BLEND);
        glDepthMask(GL_TRUE);
    }
    void resizeGL(int w,int h) override { glViewport(0,0,w,h); }
    void paintGL() override {
        glClearColor(0.10f,0.13f,0.17f,1); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        if (loading.load(std::memory_order_acquire)) {
            // Индикатор и подпись выводятся дочерними Qt-виджетами поверх OpenGL.
            return;
        }
        if(batches.isEmpty()){QPainter p(this);p.setPen(QColor("#b8c9df"));p.drawText(rect(),Qt::AlignCenter,status.isEmpty()?"Выберите подвижную единицу":status);return;}
        if(!program){
            program=new QOpenGLShaderProgram;
            program->addShaderFromSourceCode(QOpenGLShader::Vertex,
                "attribute highp vec3 pos; attribute highp vec2 texCoord; attribute highp vec3 normal; attribute lowp vec4 vertexColor; uniform mat4 mvp; uniform mat3 normalMatrix; varying highp vec2 uv; varying highp vec3 n; varying lowp vec4 vColor; void main(){gl_Position=mvp*vec4(pos,1.0);uv=texCoord;n=normalize(normalMatrix*normal);vColor=vertexColor;}");
            program->addShaderFromSourceCode(QOpenGLShader::Fragment,
                "uniform sampler2D diffuseTex; uniform int useTexture; uniform vec4 baseColorFactor; uniform int alphaMode; uniform float alphaCutoff; varying highp vec2 uv; varying highp vec3 n; varying lowp vec4 vColor; void main(){vec4 texel=useTexture==1?texture2D(diffuseTex,uv):vec4(1.0); vec4 c=texel*baseColorFactor*vColor; if(alphaMode==1 && c.a<alphaCutoff) discard; if(alphaMode==2 && c.a<0.999) discard; if(alphaMode==3 && c.a>=0.999) discard; if(alphaMode==3 && c.a<=0.001) discard; float ndl=max(dot(normalize(n),normalize(vec3(0.3,0.8,0.5))),0.0); float light=0.62+0.38*ndl; gl_FragColor=vec4(c.rgb*light,(alphaMode==2)?1.0:c.a);}");
            program->link();
        }
        if(!uploadedTextures) {
            textureIds.fill(0,textureImages.size());
            for(int i=0;i<textureImages.size();++i) if(!textureImages[i].isNull()) {
                GLuint id=0; glGenTextures(1,&id); glBindTexture(GL_TEXTURE_2D,id);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
                QImage img=textureImages[i].convertToFormat(QImage::Format_RGBA8888);
                glPixelStorei(GL_UNPACK_ALIGNMENT,1);
                glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,img.width(),img.height(),0,GL_RGBA,GL_UNSIGNED_BYTE,img.constBits());
                glGenerateMipmap(GL_TEXTURE_2D); textureIds[i]=id;
            }
            uploadedTextures=true;
        }
        QMatrix4x4 proj,view,model;
        proj.perspective(35.0f,float(width())/qMax(1,height()),0.01f,10000.0f);
        view.translate(pan.x(),pan.y(),-radius*2.8f/zoom);
        model.translate(-center); model.rotate(yaw,0,1,0); model.rotate(pitch,1,0,0);
        QMatrix4x4 mvp=proj*view*model;
        program->bind(); program->setUniformValue("mvp",mvp);
        program->setUniformValue("diffuseTex",0);
        int posLoc=program->attributeLocation("pos"), uvLoc=program->attributeLocation("texCoord");
        int normalLoc=program->attributeLocation("normal"), colorLoc=program->attributeLocation("vertexColor");
        program->setUniformValue("normalMatrix", model.normalMatrix());
        // Для BLEND-материалов выполняем два под-прохода.
        // 1) Пиксели с alpha≈1 рисуем как opaque и записываем глубину.
        // 2) Только реально полупрозрачные пиксели рисуем с blending и без записи
        //    глубины. Это не даёт задней стенке корпуса просвечивать через пиксели,
        //    которые в самой текстуре полностью непрозрачны.
        auto drawBatchData = [&](const DrawBatch &batch, const QVector<Vertex> &drawData,
                                 int shaderAlphaMode, bool blendEnabled) {
            if (drawData.isEmpty()) return;
            if (blendEnabled) {
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                glDepthMask(GL_FALSE);
            } else {
                glDisable(GL_BLEND);
                glDepthMask(GL_TRUE);
            }
            if (!gFaceCullingEnabled.load(std::memory_order_relaxed) || batch.doubleSided)
                glDisable(GL_CULL_FACE);
            else
                glEnable(GL_CULL_FACE);

            const GLuint tex = (batch.texture >= 0 && batch.texture < textureIds.size())
                ? textureIds[batch.texture] : 0;
            program->setUniformValue("useTexture", tex ? 1 : 0);
            program->setUniformValue("baseColorFactor", batch.baseColorFactor);
            program->setUniformValue("alphaMode", shaderAlphaMode);
            program->setUniformValue("alphaCutoff", batch.alphaCutoff);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, tex);
            if (!vertexBuffer) glGenBuffers(1, &vertexBuffer);
            glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
            glBufferData(GL_ARRAY_BUFFER, GLsizeiptr(drawData.size() * sizeof(Vertex)),
                         drawData.constData(), GL_STREAM_DRAW);
            program->enableAttributeArray(posLoc);
            glVertexAttribPointer(GLuint(posLoc), 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(0));
            program->enableAttributeArray(uvLoc);
            glVertexAttribPointer(GLuint(uvLoc), 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(3 * sizeof(float)));
            program->enableAttributeArray(normalLoc);
            glVertexAttribPointer(GLuint(normalLoc), 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(5 * sizeof(float)));
            program->enableAttributeArray(colorLoc);
            glVertexAttribPointer(GLuint(colorLoc), 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(8 * sizeof(float)));
            glDrawArrays(GL_TRIANGLES, 0, drawData.size());
            program->disableAttributeArray(posLoc);
            program->disableAttributeArray(uvLoc);
            program->disableAttributeArray(normalLoc);
            program->disableAttributeArray(colorLoc);
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        };

        // Сначала обычные OPAQUE/MASK материалы.
        for (const DrawBatch &batch : batches) {
            if (batch.alphaMode == QStringLiteral("BLEND"))
                continue;
            drawBatchData(batch, batch.data,
                          batch.alphaMode == QStringLiteral("MASK") ? 1 : 0, false);
        }

        // Затем opaque-часть BLEND-материалов: она должна участвовать в Z-buffer.
        for (const DrawBatch &batch : batches) {
            if (batch.alphaMode != QStringLiteral("BLEND"))
                continue;
            drawBatchData(batch, batch.data, 2, false);
        }

        // Для оставшихся fractional-alpha фрагментов сортируем треугольники
        // глобально между всеми материалами, а не только целые меши.
        struct TransparentTriangle {
            float depth = 0.0f;
            int batchIndex = -1;
            int firstVertex = 0;
        };
        QVector<TransparentTriangle> transparentTriangles;
        for (int batchIndex = 0; batchIndex < batches.size(); ++batchIndex) {
            const DrawBatch &batch = batches[batchIndex];
            if (batch.alphaMode != QStringLiteral("BLEND"))
                continue;
            for (int first = 0; first + 2 < batch.data.size(); first += 3) {
                QVector3D triangleCenter;
                for (int k = 0; k < 3; ++k) {
                    const Vertex &v = batch.data[first + k];
                    triangleCenter += QVector3D(v.x, v.y, v.z);
                }
                triangleCenter /= 3.0f;
                const float depth = (view * model * QVector4D(triangleCenter, 1.0f)).z();
                transparentTriangles.append({depth, batchIndex, first});
            }
        }
        std::stable_sort(transparentTriangles.begin(), transparentTriangles.end(),
            [](const TransparentTriangle &a, const TransparentTriangle &b) {
                return a.depth < b.depth; // Камера смотрит вдоль -Z: дальние поверхности первыми.
            });

        int runBatch = -1;
        QVector<Vertex> runVertices;
        auto flushTransparentRun = [&]() {
            if (runBatch >= 0 && !runVertices.isEmpty())
                drawBatchData(batches[runBatch], runVertices, 3, true);
            runVertices.clear();
        };
        for (const TransparentTriangle &triangle : transparentTriangles) {
            if (runBatch != triangle.batchIndex) {
                flushTransparentRun();
                runBatch = triangle.batchIndex;
            }
            const QVector<Vertex> &source = batches[triangle.batchIndex].data;
            runVertices.append(source[triangle.firstVertex]);
            runVertices.append(source[triangle.firstVertex + 1]);
            runVertices.append(source[triangle.firstVertex + 2]);
        }
        flushTransparentRun();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_CULL_FACE);
        program->release();
    }
    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() == Qt::MiddleButton) {
            // Нажатие колеса возвращает камеру к центру модели и исходному ракурсу.
            yaw = 90.0f;
            pitch = 0.0f;
            zoom = defaultCameraZoom; // Сброс к приближению из launcher_settings.xml.
            pan = QVector2D();
            update();
            e->accept();
            return;
        }
        last = e->pos();
    }
    void mouseMoveEvent(QMouseEvent *e) override {
        const QPoint d = e->pos() - last;
        last = e->pos();
        if (e->buttons() & Qt::LeftButton) {
            // Инвертированы обе оси вращения камеры.
            yaw -= d.x() * 0.6f;
            pitch = qBound(-89.0f, pitch - d.y() * 0.5f, 89.0f);
        } else if (e->buttons() & Qt::RightButton) {
            pan += QVector2D(d.x(), -d.y()) * (radius * 0.002f / zoom);
        }
        update();
    }
    void wheelEvent(QWheelEvent *e) override {zoom=qBound(0.2f,zoom*(e->angleDelta().y()>0?1.15f:0.87f),8.0f);update();}
    void mouseDoubleClickEvent(QMouseEvent *) override {yaw=90;pitch=0;zoom=defaultCameraZoom;pan={};update();}
private:
    QVector<DrawBatch> batches;
    QVector<QImage> textureImages;
    QVector<GLuint> textureIds;
    QVector3D center; QVector2D pan;
    float radius=10,zoom=2.0f,yaw=90,pitch=0;
    float defaultCameraZoom=2.0f;
    QPoint last; QString status,modelLabel;
    QOpenGLShaderProgram *program=nullptr;
    GLuint vertexBuffer=0;
    QTemporaryDir textureTemp;
    QLabel *loadingLabel = nullptr;
    QProgressBar *loadingProgress = nullptr;
    bool uploadedTextures=false;
    bool thumbnailMode=false;
    mutable QRecursiveMutex loadMutex;
    std::atomic<quint64> loadGeneration{0};
    std::atomic<bool> loading{false};
    QFutureSynchronizer<void> loadTasks;
};

// Получение физических графических адаптеров Windows через DXGI.
static QStringList detectGraphicsAdapters()
{
    QStringList adapters;
#ifdef Q_OS_WIN
    IDXGIFactory1 *factory = nullptr;
    if (SUCCEEDED(CreateDXGIFactory1(__uuidof(IDXGIFactory1),
                                     reinterpret_cast<void **>(&factory)))) {
        for (UINT index = 0; ; ++index) {
            IDXGIAdapter1 *adapter = nullptr;
            if (factory->EnumAdapters1(index, &adapter) == DXGI_ERROR_NOT_FOUND)
                break;
            if (!adapter)
                continue;

            DXGI_ADAPTER_DESC1 desc{};
            if (SUCCEEDED(adapter->GetDesc1(&desc)) &&
                !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)) {
                const QString name = QString::fromWCharArray(desc.Description).trimmed();
                if (!name.isEmpty() && !adapters.contains(name, Qt::CaseInsensitive))
                    adapters.append(name);
            }
            adapter->Release();
        }
        factory->Release();
    }
#endif
    return adapters;
}

class GraphicsComboBox : public QComboBox
{
public:
    explicit GraphicsComboBox(QWidget *parent = nullptr) : QComboBox(parent)
    {
        setFixedWidth(500);
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QComboBox::paintEvent(event);
        // Единая стрелка для всех выпадающих списков настроек.
        // Нативную стрелку скрываем в stylesheet, чтобы не было наложения.
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        QColor arrowColor = palette().color(QPalette::ButtonText);
        if (!arrowColor.isValid()) arrowColor = palette().color(QPalette::Text);
        QPen pen(arrowColor, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter.setPen(pen);
        const qreal cx = width() - 15.0;
        const qreal cy = height() / 2.0;
        QPainterPath chevron;
        chevron.moveTo(cx - 4.0, cy - 1.5);
        chevron.lineTo(cx, cy + 2.5);
        chevron.lineTo(cx + 4.0, cy - 1.5);
        painter.drawPath(chevron);
    }
};

// Специальный вариант только для выпадающих списков на странице «Главное».
// Рисует тот же шеврон, что GraphicsComboBox, но исключает системную стрелку
// из комплексной отрисовки Qt, чтобы две стрелки не накладывались друг на друга.
class MainSettingsComboBox : public GraphicsComboBox
{
public:
    explicit MainSettingsComboBox(QWidget *parent = nullptr) : GraphicsComboBox(parent) {}

protected:
    void paintEvent(QPaintEvent *) override
    {
        QStylePainter painter(this);
        QStyleOptionComboBox option;
        initStyleOption(&option);
        option.subControls &= ~QStyle::SC_ComboBoxArrow;
        painter.drawComplexControl(QStyle::CC_ComboBox, option);
        painter.drawControl(QStyle::CE_ComboBoxLabel, option);

        painter.setRenderHint(QPainter::Antialiasing, true);
        QColor arrowColor = palette().color(QPalette::ButtonText);
        if (!arrowColor.isValid()) arrowColor = palette().color(QPalette::Text);
        painter.setPen(QPen(arrowColor, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        const qreal cx = width() - 15.0;
        const qreal cy = height() / 2.0;
        QPainterPath chevron;
        chevron.moveTo(cx - 4.0, cy - 1.5);
        chevron.lineTo(cx, cy + 2.5);
        chevron.lineTo(cx + 4.0, cy - 1.5);
        painter.drawPath(chevron);
    }
};

// Кнопка выбора журнала: рисуем стрелку тем же шевроном, что и в настройках.
// Системный menu-indicator скрыт, чтобы стрелки не дублировались.
class JournalMenuButton : public QToolButton
{
public:
    explicit JournalMenuButton(QWidget *parent = nullptr) : QToolButton(parent) {}

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QToolButton::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        QColor arrowColor = palette().color(QPalette::ButtonText);
        if (!arrowColor.isValid()) arrowColor = palette().color(QPalette::Text);
        painter.setPen(QPen(arrowColor, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        const qreal cx = width() - 15.0;
        const qreal cy = height() / 2.0;
        QPainterPath chevron;
        chevron.moveTo(cx - 4.0, cy - 1.5);
        chevron.lineTo(cx, cy + 2.5);
        chevron.lineTo(cx + 4.0, cy - 1.5);
        painter.drawPath(chevron);
    }
};

class GraphicsCheckBox : public QCheckBox
{
public:
    explicit GraphicsCheckBox(const QString &text, QWidget *parent = nullptr)
        : QCheckBox(text, parent)
    {
        setObjectName("graphicsCheckBox");
        setAttribute(Qt::WA_StyledBackground, true);
        setAutoFillBackground(false);
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QCheckBox::paintEvent(event);
        if (!isChecked())
            return;

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        QPen pen(QColor("#63bdff"), 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter.setPen(pen);

        // Галочка поверх индикатора: не заменяем её синей заливкой.
        const qreal cy = (height() - 16.0) / 2.0;
        QPainterPath mark;
        mark.moveTo(4.0, cy + 8.0);
        mark.lineTo(7.0, cy + 11.0);
        mark.lineTo(13.0, cy + 4.5);
        painter.drawPath(mark);
    }
};

class GraphicsSpinBox : public QSpinBox
{
public:
    explicit GraphicsSpinBox(QWidget *parent = nullptr) : QSpinBox(parent) { setFixedWidth(500); }

protected:
    void mousePressEvent(QMouseEvent *event) override
    {
        // Обрабатываем правую область самостоятельно, чтобы верхняя и нижняя
        // стрелки всегда вызывали разные действия независимо от стиля Qt.
        const int arrowAreaWidth = 42;
        if (event->button() == Qt::LeftButton &&
            event->position().x() >= width() - arrowAreaWidth) {
            if (event->position().y() < height() / 2.0)
                stepUp();
            else
                stepDown();
            event->accept();
            return;
        }
        QSpinBox::mousePressEvent(event);
    }

    void paintEvent(QPaintEvent *event) override
    {
        QSpinBox::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        QColor arrowColor = palette().color(QPalette::ButtonText);
        if (!arrowColor.isValid()) arrowColor = palette().color(QPalette::Text);
        painter.setBrush(arrowColor);
        const qreal cx = width() - 14.0;
        const qreal cy = height() / 2.0;
        // Разносим стрелки дальше друг от друга по вертикали,
        // сохраняя отдельные зоны нажатия для увеличения и уменьшения.
        QPolygonF up;
        up << QPointF(cx - 4, cy - 5) << QPointF(cx + 4, cy - 5) << QPointF(cx, cy - 10);
        QPolygonF down;
        down << QPointF(cx - 4, cy + 5) << QPointF(cx + 4, cy + 5) << QPointF(cx, cy + 10);
        painter.drawPolygon(up);
        painter.drawPolygon(down);
    }
};


class GraphicsDoubleSpinBox : public QDoubleSpinBox
{
public:
    explicit GraphicsDoubleSpinBox(QWidget *parent = nullptr) : QDoubleSpinBox(parent) {
        // Ширина совпадает с выпадающими списками конфигурации свободной поездки.
        setFixedWidth(500);
        setButtonSymbols(QAbstractSpinBox::UpDownArrows);
        setAccelerated(false);
        setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        setKeyboardTracking(true);
        setFrame(true);
        setStyleSheet(
            "QDoubleSpinBox { padding:5px 34px 5px 8px; }"
            "QDoubleSpinBox::up-button { subcontrol-origin:border; subcontrol-position:top right; width:30px; height:50%; margin:0; border:0; background:transparent; border-top-right-radius:5px; }"
            "QDoubleSpinBox::down-button { subcontrol-origin:border; subcontrol-position:bottom right; width:30px; height:50%; margin:0; border:0; background:transparent; border-bottom-right-radius:5px; }"
            "QDoubleSpinBox::up-button:hover, QDoubleSpinBox::down-button:hover, QDoubleSpinBox::up-button:pressed, QDoubleSpinBox::down-button:pressed { background:transparent; border:0; }"
        );
    }
protected:
    void mousePressEvent(QMouseEvent *event) override {
        const int arrowAreaWidth = 42;
        if (event->button() == Qt::LeftButton && event->position().x() >= width() - arrowAreaWidth) {
            if (event->position().y() < height() / 2.0) stepUp(); else stepDown();
            event->accept();
            return;
        }
        QDoubleSpinBox::mousePressEvent(event);
    }
    void paintEvent(QPaintEvent *event) override {
        QDoubleSpinBox::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        QColor arrowColor = palette().color(QPalette::ButtonText);
        if (!arrowColor.isValid()) arrowColor = palette().color(QPalette::Text);
        painter.setBrush(arrowColor);
        const qreal cx = width() - 14.0, cy = height() / 2.0;
        QPolygonF up; up << QPointF(cx - 4, cy - 5) << QPointF(cx + 4, cy - 5) << QPointF(cx, cy - 10);
        QPolygonF down; down << QPointF(cx - 4, cy + 5) << QPointF(cx + 4, cy + 5) << QPointF(cx, cy + 10);
        painter.drawPolygon(up);
        painter.drawPolygon(down);
    }
};

class GraphicsTimeEdit : public QTimeEdit
{
public:
    explicit GraphicsTimeEdit(const QTime &time, QWidget *parent = nullptr) : QTimeEdit(time, parent) {
        // Та же реализация, что у GraphicsSpinBox в настройках.
        setFixedWidth(140);
        setButtonSymbols(QAbstractSpinBox::UpDownArrows);
        setAccelerated(false);
        setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        setFrame(true);
        setStyleSheet(
            "QTimeEdit { padding:5px 34px 5px 8px; }"
            "QTimeEdit::up-button { subcontrol-origin:border; subcontrol-position:top right; width:30px; height:50%; margin:0; border:0; background:transparent; border-top-right-radius:5px; }"
            "QTimeEdit::down-button { subcontrol-origin:border; subcontrol-position:bottom right; width:30px; height:50%; margin:0; border:0; background:transparent; border-bottom-right-radius:5px; }"
            "QTimeEdit::up-button:hover, QTimeEdit::down-button:hover, QTimeEdit::up-button:pressed, QTimeEdit::down-button:pressed { background:transparent; border:0; }"
        );
    }
protected:
    void mousePressEvent(QMouseEvent *event) override {
        const int arrowAreaWidth = 42;
        if (event->button() == Qt::LeftButton && event->position().x() >= width() - arrowAreaWidth) {
            if (event->position().y() < height() / 2.0) stepUp(); else stepDown();
            event->accept();
            return;
        }
        QTimeEdit::mousePressEvent(event);
    }
    void paintEvent(QPaintEvent *event) override {
        QTimeEdit::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        QColor arrowColor = palette().color(QPalette::ButtonText);
        if (!arrowColor.isValid()) arrowColor = palette().color(QPalette::Text);
        painter.setBrush(arrowColor);
        const qreal cx = width() - 14.0, cy = height() / 2.0;
        QPolygonF up; up << QPointF(cx - 4, cy - 5) << QPointF(cx + 4, cy - 5) << QPointF(cx, cy - 10);
        QPolygonF down; down << QPointF(cx - 4, cy + 5) << QPointF(cx + 4, cy + 5) << QPointF(cx, cy + 10);
        painter.drawPolygon(up);
        painter.drawPolygon(down);
    }
};

class GraphicsDateEdit : public QDateEdit
{
public:
    explicit GraphicsDateEdit(const QDate &date, QWidget *parent = nullptr) : QDateEdit(date, parent) { setFixedWidth(500); }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QStylePainter painter(this);
        QStyleOptionSpinBox option;
        initStyleOption(&option);
        option.subControls &= ~QStyle::SC_SpinBoxUp;
        option.subControls &= ~QStyle::SC_SpinBoxDown;
        painter.drawComplexControl(QStyle::CC_SpinBox, option);

        painter.setRenderHint(QPainter::Antialiasing, true);
        QColor arrowColor = palette().color(QPalette::ButtonText);
        if (!arrowColor.isValid()) arrowColor = palette().color(QPalette::Text);
        painter.setPen(QPen(arrowColor, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        const qreal cx = width() - 15.0;
        const qreal cy = height() / 2.0;
        QPainterPath chevron;
        chevron.moveTo(cx - 4.0, cy - 1.5);
        chevron.lineTo(cx, cy + 2.5);
        chevron.lineTo(cx + 4.0, cy - 1.5);
        painter.drawPath(chevron);
    }
};

static QLabel *heading(const QString &text)
{
    auto *label = new QLabel(text);
    QFont font = label->font();
    font.setPointSize(45);
    font.setBold(true);
    label->setFont(font);
    label->setStyleSheet("background: transparent; border: none; padding: 0px;");
    return label;
}

static QFrame *makePanel()
{
    auto *panel = new QFrame;
    panel->setObjectName("panel");
    return panel;
}

static QIcon makeMenuIcon(int index)
{
    QPixmap pixmap(24, 24);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(QColor("#9bbce5"), 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    switch (index) {
    case 0: // Главная — домик с поездом
        // Контур крыши и стен домика.
        p.drawPolyline(QPolygonF() << QPointF(2.8, 10.2)
                                  << QPointF(12.0, 3.0)
                                  << QPointF(21.2, 10.2));
        p.drawLine(QPointF(5.0, 9.0), QPointF(5.0, 20.5));
        p.drawLine(QPointF(19.0, 9.0), QPointF(19.0, 20.5));
        p.drawLine(QPointF(5.0, 20.5), QPointF(19.0, 20.5));
        // Небольшой локомотив в проёме дома.
        p.drawRoundedRect(QRectF(8.0, 12.0, 8.0, 5.2), 1.2, 1.2);
        p.drawLine(QPointF(9.5, 12.0), QPointF(9.5, 10.8));
        p.drawLine(QPointF(9.5, 10.8), QPointF(13.2, 10.8));
        p.drawLine(QPointF(13.2, 10.8), QPointF(14.5, 12.0));
        p.drawEllipse(QRectF(9.0, 16.0, 2.8, 2.8));
        p.drawEllipse(QRectF(13.0, 16.0, 2.8, 2.8));
        break;
    case 1:
        p.drawEllipse(QRectF(3, 3, 18, 18));
        p.drawEllipse(QRectF(8, 3, 8, 18));
        p.drawLine(QPointF(4, 9), QPointF(20, 9));
        p.drawLine(QPointF(4, 15), QPointF(20, 15));
        break;
    case 2:
        p.drawLine(QPointF(12, 3), QPointF(12, 15));
        p.drawLine(QPointF(7.5, 10.5), QPointF(12, 15));
        p.drawLine(QPointF(16.5, 10.5), QPointF(12, 15));
        p.drawRoundedRect(QRectF(4, 16, 16, 5), 1.5, 1.5);
        p.drawLine(QPointF(8, 18.5), QPointF(16, 18.5));
        break;
    case 3: // Скриншоты — пейзаж в рамке (вариант 2)
        p.drawRoundedRect(QRectF(3, 4, 18, 16), 2, 2);
        p.drawEllipse(QRectF(15.0, 7.0, 2.8, 2.8));
        p.drawPolyline(QPolygonF() << QPointF(5.0, 17.0)
                                  << QPointF(9.0, 12.5)
                                  << QPointF(12.0, 15.0)
                                  << QPointF(15.0, 11.5)
                                  << QPointF(19.0, 17.0));
        break;
    case 4: // Настройки — шестерёнка
    {
        QPainterPath gear;
        gear.addEllipse(QRectF(7.0, 7.0, 10.0, 10.0));
        for (int a = 0; a < 8; ++a) {
            const qreal angle = a * M_PI / 4.0;
            const QPointF inner1(12.0 + 5.0 * std::cos(angle - 0.16), 12.0 + 5.0 * std::sin(angle - 0.16));
            const QPointF outer1(12.0 + 8.5 * std::cos(angle - 0.16), 12.0 + 8.5 * std::sin(angle - 0.16));
            const QPointF outer2(12.0 + 8.5 * std::cos(angle + 0.16), 12.0 + 8.5 * std::sin(angle + 0.16));
            const QPointF inner2(12.0 + 5.0 * std::cos(angle + 0.16), 12.0 + 5.0 * std::sin(angle + 0.16));
            gear.moveTo(inner1); gear.lineTo(outer1); gear.lineTo(outer2); gear.lineTo(inner2);
        }
        p.drawPath(gear);
        p.drawEllipse(QRectF(9.5, 9.5, 5.0, 5.0));
        break;
    }
    case 5: // Конфигуратор поездов — поезд с гаечным ключом (вариант 2)
        // Контур передней части локомотива.
        p.drawRoundedRect(QRectF(2.8, 5.0, 15.0, 13.0), 3.0, 3.0);
        p.drawLine(QPointF(5.5, 5.0), QPointF(7.0, 2.8));
        p.drawLine(QPointF(7.0, 2.8), QPointF(13.5, 2.8));
        p.drawLine(QPointF(13.5, 2.8), QPointF(15.2, 5.0));
        p.drawLine(QPointF(5.0, 10.0), QPointF(16.0, 10.0));
        p.drawEllipse(QRectF(5.0, 12.0, 2.8, 2.8));
        p.drawEllipse(QRectF(12.5, 12.0, 2.8, 2.8));
        p.drawLine(QPointF(5.0, 19.5), QPointF(16.5, 19.5));
        // Гаечный ключ поверх правой нижней части локомотива.
        p.setPen(QPen(QColor("#9bbce5"), 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawLine(QPointF(13.8, 17.0), QPointF(19.0, 11.8));
        p.drawArc(QRectF(16.0, 5.0, 7.0, 7.0), 35 * 16, 290 * 16);
        p.drawLine(QPointF(17.5, 6.5), QPointF(19.8, 8.8));
        break;
    case 6: // Дополнения — контурная деталь пазла
    {
        QPainterPath puzzle;
        puzzle.moveTo(4, 4);
        puzzle.lineTo(9, 4);
        puzzle.cubicTo(8, 1, 15, 1, 14, 4);
        puzzle.lineTo(20, 4);
        puzzle.lineTo(20, 9);
        puzzle.cubicTo(23, 8, 23, 15, 20, 14);
        puzzle.lineTo(20, 20);
        puzzle.lineTo(14, 20);
        puzzle.cubicTo(15, 23, 8, 23, 9, 20);
        puzzle.lineTo(4, 20);
        puzzle.lineTo(4, 14);
        puzzle.cubicTo(1, 15, 1, 8, 4, 9);
        puzzle.closeSubpath();
        p.drawPath(puzzle);
        break;
    }
    case 7: // Журнал
        p.drawRoundedRect(QRectF(5, 3, 14, 18), 2, 2);
        p.drawLine(QPointF(8, 8), QPointF(16, 8));
        p.drawLine(QPointF(8, 12), QPointF(16, 12));
        p.drawLine(QPointF(8, 16), QPointF(14, 16));
        break;
    case 8: // Инструменты — гаечный ключ
    {
        // Рукоятка ключа расположена по диагонали, зев хорошо читается в малом размере.
        QPainterPath wrench;
        wrench.moveTo(14.2, 4.0);
        wrench.cubicTo(16.0, 2.8, 18.4, 3.0, 20.0, 4.6);
        wrench.lineTo(16.6, 8.0);
        wrench.lineTo(19.0, 10.4);
        wrench.lineTo(22.4, 7.0);
        wrench.cubicTo(23.3, 9.5, 22.7, 12.0, 20.8, 13.7);
        wrench.cubicTo(19.2, 15.1, 17.0, 15.4, 15.0, 14.5);
        wrench.lineTo(7.2, 22.0);
        wrench.cubicTo(6.0, 23.1, 4.2, 23.0, 3.2, 21.9);
        wrench.cubicTo(2.1, 20.8, 2.2, 19.0, 3.3, 17.9);
        wrench.lineTo(11.0, 10.2);
        wrench.cubicTo(10.2, 8.0, 10.8, 5.8, 12.4, 4.3);
        wrench.cubicTo(12.9, 3.9, 13.5, 3.8, 14.2, 4.0);
        wrench.closeSubpath();
        p.drawPath(wrench);
        break;
    }
    }
    p.end();
    return QIcon(pixmap);
}


static QIcon makeHomeTabIcon(int index)
{
    QPixmap pixmap(24, 24);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(QColor("#9bbce5"), 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    switch (index) {
    case 0: // Сценарии — лист с маршрутной линией
        p.drawRoundedRect(QRectF(5, 3, 14, 18), 2, 2);
        p.drawLine(QPointF(8, 7), QPointF(16, 7));
        p.drawLine(QPointF(8, 11), QPointF(13, 11));
        p.drawEllipse(QRectF(8, 14, 3, 3));
        p.drawLine(QPointF(11, 15.5), QPointF(16, 15.5));
        p.drawEllipse(QRectF(15, 14, 3, 3));
        break;
    case 1: // Поезда — локомотив
        p.drawRoundedRect(QRectF(3, 8, 14, 8), 1.5, 1.5);
        p.drawRect(QRectF(17, 11, 4, 5));
        p.drawLine(QPointF(6, 8), QPointF(6, 5));
        p.drawLine(QPointF(6, 5), QPointF(12, 5));
        p.drawLine(QPointF(12, 5), QPointF(14, 8));
        p.drawLine(QPointF(5, 18), QPointF(20, 18));
        p.drawEllipse(QRectF(6, 14, 4, 4));
        p.drawEllipse(QRectF(15, 14, 4, 4));
        p.drawLine(QPointF(9, 11), QPointF(13, 11));
        break;
    case 2: // Дополнения — модуль/пазл
        p.drawRoundedRect(QRectF(4, 4, 16, 16), 2, 2);
        p.drawLine(QPointF(12, 4), QPointF(12, 9));
        p.drawLine(QPointF(4, 12), QPointF(9, 12));
        p.drawLine(QPointF(15, 12), QPointF(20, 12));
        p.drawLine(QPointF(12, 15), QPointF(12, 20));
        p.drawEllipse(QRectF(9.5, 9.5, 5, 5));
        break;
    case 3: // Журнал — документ с текстовыми строками
        p.drawRoundedRect(QRectF(5, 3, 14, 18), 2, 2);
        p.drawLine(QPointF(8, 8), QPointF(16, 8));
        p.drawLine(QPointF(8, 12), QPointF(16, 12));
        p.drawLine(QPointF(8, 16), QPointF(14, 16));
        break;
    }
    p.end();
    return QIcon(pixmap);
}

static QIcon makeSettingsIcon(int index)
{
    QPixmap pixmap(24, 24);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    QPen pen(QColor("#9bbce5"), 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    switch (index) {
    case 0:
        p.drawRoundedRect(QRectF(3.5, 4, 7, 7), 1.5, 1.5);
        p.drawRoundedRect(QRectF(13.5, 4, 7, 7), 1.5, 1.5);
        p.drawRoundedRect(QRectF(3.5, 14, 7, 7), 1.5, 1.5);
        p.drawRoundedRect(QRectF(13.5, 14, 7, 7), 1.5, 1.5);
        break;
    case 1:
        p.drawEllipse(QRectF(3, 3, 18, 18));
        p.drawLine(QPointF(12, 4), QPointF(12, 20));
        p.drawLine(QPointF(4, 12), QPointF(20, 12));
        break;
    case 2:
        p.drawEllipse(QRectF(4, 4, 16, 16));
        p.drawLine(QPointF(7, 17), QPointF(17, 7));
        break;
    case 3: // Видео — монитор с кнопкой воспроизведения (monitor-play)
        p.drawRoundedRect(QRectF(2.5, 3.5, 19, 14), 2, 2);
        p.drawLine(QPointF(12, 17.5), QPointF(12, 21));
        p.drawLine(QPointF(8, 21), QPointF(16, 21));
        p.drawPolygon(QPolygonF() << QPointF(10, 7) << QPointF(10, 14)
                                  << QPointF(15.5, 10.5));
        break;
    case 4: // Графика — горизонтальные ползунки (sliders-horizontal)
        p.drawLine(QPointF(3, 6), QPointF(21, 6));
        p.drawLine(QPointF(3, 12), QPointF(21, 12));
        p.drawLine(QPointF(3, 18), QPointF(21, 18));
        p.drawRoundedRect(QRectF(7, 3.5, 4, 5), 1.5, 1.5);
        p.drawRoundedRect(QRectF(14, 9.5, 4, 5), 1.5, 1.5);
        p.drawRoundedRect(QRectF(5, 15.5, 4, 5), 1.5, 1.5);
        break;
    case 5: // Интерфейс — компоновка панелей (panels-top-left)
        p.drawRoundedRect(QRectF(3, 3, 18, 18), 2, 2);
        p.drawLine(QPointF(3, 9), QPointF(21, 9));
        p.drawLine(QPointF(10, 9), QPointF(10, 21));
        p.drawLine(QPointF(10, 15), QPointF(21, 15));
        break;
    case 6: // Сеть — соединённые узлы (network)
        p.drawLine(QPointF(6, 6), QPointF(18, 6));
        p.drawLine(QPointF(6, 6), QPointF(12, 18));
        p.drawLine(QPointF(18, 6), QPointF(12, 18));
        p.drawEllipse(QRectF(3.5, 3.5, 5, 5));
        p.drawEllipse(QRectF(15.5, 3.5, 5, 5));
        p.drawEllipse(QRectF(9.5, 15.5, 5, 5));
        break;
    }
    p.end();
    return QIcon(pixmap);
}

class ResponsiveConsistListWidget : public QListWidget
{
public:
    using QListWidget::QListWidget;

    void updateCardWidths()
    {
        // Карточки остаются фиксированной ширины и идут цепочкой слева направо.
        // Вертикально центрируем ряд карточек в доступной высоте ленты.
        constexpr int cardHeight = 148;
        const int verticalOffset = qMax(0, (height() - cardHeight) / 2);
        setGridSize(QSize(231, cardHeight));
        setViewportMargins(0, verticalOffset, 0, 0);
    }

protected:
    void resizeEvent(QResizeEvent *event) override
    {
        QListWidget::resizeEvent(event);
        updateCardWidths();
    }
};

// Чтение версии продукта из ресурсов версии simulator.exe (Windows).
static QString simulatorProductVersion(const QString &executablePath)
{
#ifdef Q_OS_WIN
    const std::wstring nativePath = QDir::toNativeSeparators(executablePath).toStdWString();
    DWORD ignored = 0;
    const DWORD size = GetFileVersionInfoSizeW(nativePath.c_str(), &ignored);
    if (size == 0)
        return QStringLiteral("не определена");

    QByteArray data(static_cast<int>(size), '\0');
    if (!GetFileVersionInfoW(nativePath.c_str(), 0, size, data.data()))
        return QStringLiteral("не определена");

    VS_FIXEDFILEINFO *info = nullptr;
    UINT infoSize = 0;
    if (!VerQueryValueW(data.data(), L"\\", reinterpret_cast<void **>(&info), &infoSize) ||
        !info || infoSize < sizeof(VS_FIXEDFILEINFO))
        return QStringLiteral("не определена");

    const DWORD ms = info->dwProductVersionMS;
    const DWORD ls = info->dwProductVersionLS;
    return QStringLiteral("%1.%2.%3.%4")
        .arg(HIWORD(ms)).arg(LOWORD(ms)).arg(HIWORD(ls)).arg(LOWORD(ls));
#else
    Q_UNUSED(executablePath);
    return QStringLiteral("не определена");
#endif
}


class ScaledScreenshotLabel : public QLabel
{
public:
    explicit ScaledScreenshotLabel(const QPixmap &pixmap, QWidget *parent = nullptr)
        : QLabel(parent), sourcePixmap(pixmap)
    {
        setAlignment(Qt::AlignCenter);
        setMinimumSize(320, 240);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setFocusPolicy(Qt::StrongFocus);
    }
    void setWheelHandler(std::function<void(int)> handler) { wheelHandler = std::move(handler); }
    void setSourcePixmap(const QPixmap &pixmap)
    {
        sourcePixmap = pixmap;
        update();
    }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), palette().color(QPalette::Window));
        if (sourcePixmap.isNull()) return;
        const QSize scaledSize = sourcePixmap.size().scaled(size(), Qt::KeepAspectRatio);
        const QRect target(QPoint((width() - scaledSize.width()) / 2,
                                  (height() - scaledSize.height()) / 2), scaledSize);
        painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
        painter.drawPixmap(target, sourcePixmap);
    }
    void wheelEvent(QWheelEvent *event) override
    {
        if (wheelHandler && event->angleDelta().y() != 0) {
            wheelHandler(event->angleDelta().y() > 0 ? -1 : 1);
            event->accept();
            return;
        }
        QLabel::wheelEvent(event);
    }
private:
    QPixmap sourcePixmap;
    std::function<void(int)> wheelHandler;
};

// Чтение и сохранение пользовательских серверов мультиплеера.
// Контейнер Local (127.0.0.1) является системным: не показываем и никогда не изменяем его.
struct SavedMultiplayerServer { QString name; QString host; QString port; };
static bool isLocalMultiplayerServer(const QDomElement &serverElement)
{
    const QString name = serverElement.firstChildElement(QStringLiteral("Name")).text().trimmed();
    const QString host = serverElement.firstChildElement(QStringLiteral("HostAddr")).text().trimmed();
    return name.compare(QStringLiteral("Local"), Qt::CaseInsensitive) == 0 && host == QStringLiteral("127.0.0.1");
}
static QList<SavedMultiplayerServer> loadSavedMultiplayerServers(const QString &path)
{
    QList<SavedMultiplayerServer> result;
    QFile file(path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) return result;
    QDomDocument document;
    if (!document.setContent(&file)) return result;
    const QDomElement root = document.documentElement();
    for (QDomElement element = root.firstChildElement(QStringLiteral("Server"));
         !element.isNull(); element = element.nextSiblingElement(QStringLiteral("Server"))) {
        if (isLocalMultiplayerServer(element)) continue;
        SavedMultiplayerServer server;
        server.name = element.firstChildElement(QStringLiteral("Name")).text().trimmed();
        server.host = element.firstChildElement(QStringLiteral("HostAddr")).text().trimmed();
        server.port = element.firstChildElement(QStringLiteral("port")).text().trimmed();
        if (!server.name.isEmpty() && !server.host.isEmpty() && !server.port.isEmpty()) result.append(server);
    }
    return result;
}
static bool saveMultiplayerServers(const QString &path, const QList<SavedMultiplayerServer> &servers)
{
    QDomDocument document;
    QFile input(path);
    if (input.exists()) {
        if (!input.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
        if (!document.setContent(&input)) return false;
        input.close();
    } else {
        document.appendChild(document.createProcessingInstruction(
            QStringLiteral("xml"), QStringLiteral("version=\"1.0\" encoding=\"UTF-8\"")));
        document.appendChild(document.createElement(QStringLiteral("Config")));
    }

    QDomElement root = document.documentElement();
    if (root.isNull()) {
        root = document.createElement(QStringLiteral("Config"));
        document.appendChild(root);
    }

    // Удаляем только пользовательские контейнеры Server. Local и любые другие
    // элементы/комментарии конфигурации остаются нетронутыми.
    for (QDomElement element = root.firstChildElement(QStringLiteral("Server")); !element.isNull();) {
        QDomElement next = element.nextSiblingElement(QStringLiteral("Server"));
        if (!isLocalMultiplayerServer(element)) root.removeChild(element);
        element = next;
    }

    for (const auto &server : servers) {
        if (server.name.trimmed().isEmpty() || server.host.trimmed().isEmpty() || server.port.trimmed().isEmpty()) continue;
        QDomElement element = document.createElement(QStringLiteral("Server"));
        QDomElement name = document.createElement(QStringLiteral("Name"));
        name.appendChild(document.createTextNode(server.name));
        element.appendChild(name);
        QDomElement host = document.createElement(QStringLiteral("HostAddr"));
        host.appendChild(document.createTextNode(server.host));
        element.appendChild(host);
        QDomElement port = document.createElement(QStringLiteral("port"));
        port.appendChild(document.createTextNode(server.port));
        element.appendChild(port);
        root.appendChild(element);
    }

    QSaveFile output(path);
    if (!output.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream stream(&output);
    stream.setEncoding(QStringConverter::Utf8);
    document.save(stream, 4);
    stream.flush();
    return output.commit();
}

int main(int argc, char *argv[])
{
    // В статической сборке Qt ресурсы должны быть явно зарегистрированы:
    // иначе QRC-объект может не попасть в итоговый EXE при линковке.
    Q_INIT_RESOURCE(rrs_launcher);

    QApplication app(argc, argv);
    LauncherLiveTranslationFilter liveTranslationFilter;
    app.installEventFilter(&liveTranslationFilter);
    app.setWindowIcon(QIcon(":/icons/rrs_launcher.png"));
    app.setApplicationName("RRS Launcher");

    // Единый стиль кнопок действий в редакторах сценариев и поездов.
    const QString scenarioActionButtonStyle = QStringLiteral(R"(
        QPushButton#scenarioActionButton {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #35465a,stop:1 #293746);
            color:#eaf2fb;
            border:1px solid #607b98;
            border-radius:7px;
            padding:7px 13px;
            font-weight:600;
        }
        QPushButton#scenarioActionButton:hover {
            background:#3b536b;
            border-color:#83b7e5;
        }
        QPushButton#scenarioActionButton:pressed {
            background:#24384c;
        }
        QPushButton#scenarioActionButton:disabled {
            color:#8292a3;
            background:#27313d;
            border-color:#465565;
        }
    )");

    // Лаунчер размещается в <папка симулятора>/bin/RRSLauncher.exe.
    // Корень симулятора всегда определяется относительно расположения EXE.
    const QString launcherBinDirectory = QCoreApplication::applicationDirPath();
    const QString simulatorRoot = QDir(launcherBinDirectory).absoluteFilePath("..");

    QPalette launcherPalette = app.palette();
    // Подсказки в полях и редактируемых списках делаем примерно вдвое менее контрастными.
    launcherPalette.setColor(QPalette::PlaceholderText, QColor(128, 135, 145));
    app.setPalette(launcherPalette);

    app.setStyleSheet(R"(
        QWidget { background:#1b222c; color:#e7edf5; font-size:10pt; }
        QMainWindow, QDialog { background:#1b222c; }
        QFrame#panel, QTabWidget::pane {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #263241,stop:1 #202a36);
            border:1px solid #465c73; border-radius:9px;
        }
        QFrame#panel { padding:2px; }
        QLabel { background:transparent; color:#e7edf5; }
        QLabel#muted { color:#9fb1c6; }
        QListWidget, QTreeWidget, QTableWidget {
            background:#1d2733; color:#dce6f2; border:1px solid #40546a;
            border-radius:7px; outline:0; padding:3px;
            alternate-background-color:#222e3b;
        }
        QListWidget::item, QTreeWidget::item { padding:7px 9px; border-radius:5px; border-bottom:1px solid rgba(111,139,166,28); }
        QListWidget::item:hover, QTreeWidget::item:hover { background:#2b3b4e; color:#ffffff; }
        QListWidget::item:selected, QTreeWidget::item:selected { background:#245d91; color:#ffffff; border:1px solid #438cc7; }
        QListWidget::item:focus, QPushButton:focus, QToolButton:focus, QTabBar::tab:focus { outline:0; }
        QPushButton, QToolButton {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #35465a,stop:1 #293746);
            color:#eaf2fb; border:1px solid #607b98; border-radius:7px;
            padding:8px 14px; min-height:18px;
        }
        QPushButton:hover, QToolButton:hover { background:#3b5874; border-color:#83b5df; }
        QPushButton:pressed, QToolButton:pressed { background:#24496b; border-color:#6aa8d9; }
        QPushButton:disabled { color:#738397; background:#28313b; border-color:#39495a; }
        QPushButton#primary { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #2589d5,stop:1 #1764a7); border-color:#4da5e8; color:white; font-weight:bold; }
        QPushButton#primary:hover { background:#329be8; border-color:#8bcaff; }
        QPushButton#primary:pressed { background:#15568e; }
        QPushButton#documentationOpenButton { background:#287fbd; color:#ffffff; border:1px solid #4d9ed5; border-radius:7px; padding:8px 18px; font-weight:700; }
        QPushButton#documentationOpenButton:hover { background:#43a5e8; color:#ffffff; border:1px solid #9bd4ff; }
        QPushButton#documentationOpenButton:pressed { background:#1b6398; border-color:#6bb7ed; }
        QPushButton#documentationOpenButton:disabled { background:#354454; color:#8999a8; border-color:#526170; }
        QPushButton#navButton { background:transparent; border:1px solid transparent; border-radius:7px; padding:9px 15px; min-height:18px; font-weight:600; }
        QPushButton#navButton:hover { background:#2b3b4e; border:1px solid #4b6680; padding:9px 15px; font-weight:600; }
        QPushButton#navButton:pressed { background:#24496b; border:1px solid #6aa8d9; padding:9px 15px; font-weight:600; }
        QPushButton#navButton:checked { background:#294c6b; border:1px solid #5aa3dc; color:white; padding:9px 15px; font-weight:600; }
        QPushButton#danger { color:#ffb9b2; border-color:#a65b5b; }
        QPushButton#danger:hover { background:#59363d; border-color:#d47a7a; }
        QTabWidget::pane { border:1px solid #40546a; border-radius:9px; top:-1px; }
        QTabBar { qproperty-drawBase:0; }
        QTabBar::tab { background:#202b38; color:#aebfd2; border:1px solid #3b5065; border-radius:7px; padding:10px 17px; margin-right:6px; min-width:105px; }
        QTabBar::tab:hover { background:#2d4054; color:#ffffff; border-color:#6c91b5; }
        QTabBar::tab:selected { background:#294f72; color:white; border:1px solid #5da7df; }
        QLineEdit, QTextEdit, QPlainTextEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit, QTimeEdit {
            background:#202c39; color:#e7edf5; border:1px solid #607991;
            border-radius:6px; padding:7px 10px; selection-background-color:#286da6;
            min-height:20px;
        }
        QLineEdit:hover, QTextEdit:hover, QPlainTextEdit:hover, QComboBox:hover, QSpinBox:hover, QDoubleSpinBox:hover, QDateEdit:hover, QTimeEdit:hover { border-color:#83b5df; }
        QLineEdit:focus, QTextEdit:focus, QPlainTextEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus, QDateEdit:focus, QTimeEdit:focus { border:1px solid #69aee5; }
        QComboBox, QDateEdit, QTimeEdit { padding-right:34px; }
        QSpinBox, QDoubleSpinBox { padding-right:36px; }
        QComboBox::drop-down, QDateEdit::drop-down, QTimeEdit::drop-down {
            subcontrol-origin:padding; subcontrol-position:top right; width:30px;
            border:0; background:transparent; border-top-right-radius:6px; border-bottom-right-radius:6px;
        }
        QComboBox::down-arrow, QDateEdit::down-arrow, QTimeEdit::down-arrow { width:9px; height:9px; }
        QSpinBox::up-button, QDoubleSpinBox::up-button, QSpinBox::down-button, QDoubleSpinBox::down-button {
            subcontrol-origin:border; width:28px; height:50%; margin:0; border:0; background:transparent;
        }
        QSpinBox::up-button, QDoubleSpinBox::up-button { subcontrol-position:top right; }
        QSpinBox::down-button, QDoubleSpinBox::down-button { subcontrol-position:bottom right; }
        QComboBox QLineEdit { background:transparent; color:#e7edf5; border:0; padding:0 2px; min-height:18px; }
        QComboBox QAbstractItemView {
            background:#202c39; color:#e7edf5; border:1px solid #607991; outline:0;
            selection-background-color:#294f72; selection-color:#ffffff; padding:4px;
        }
        QComboBox QAbstractItemView::item { min-height:28px; padding:6px 10px; }
        QComboBox QAbstractItemView::item:hover { background:#30465c; color:#ffffff; }
        QComboBox QAbstractItemView {
            background:#202c39; color:#e7edf5; border:1px solid #526b84; outline:0;
            selection-background-color:#294f72; selection-color:#ffffff; padding:4px;
        }
        QComboBox QAbstractItemView::item { min-height:26px; padding:5px 9px; }
        QComboBox QAbstractItemView::item:hover { background:#30465c; color:#ffffff; }
        QCheckBox { spacing:8px; color:#dce6f2; background:transparent; }
        QCheckBox::indicator { width:16px; height:16px; border:1px solid #718ba5; border-radius:4px; background:#202c39; }
        QCheckBox::indicator:checked { background:#2478bb; border:1px solid #75baf0; }
        QMenu { background:#243140; color:#e7edf5; border:1px solid #526b84; border-radius:7px; padding:4px; }
        QMenu::item { padding:8px 24px; border-radius:4px; }
        QMenu::item:selected { background:#315574; }
        QGroupBox { background:#253241; border:1px solid #4b6279; border-radius:8px; margin-top:12px; padding:12px; }
        QGroupBox::title { subcontrol-origin:margin; left:12px; padding:0 5px; color:#dce8f5; }
        QScrollBar:vertical { background:#1d2733; width:11px; margin:3px; border-radius:5px; }
        QScrollBar::handle:vertical { background:#526b84; border-radius:5px; min-height:26px; }
        QScrollBar::handle:vertical:hover { background:#7298bc; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }
        QScrollBar:horizontal { background:#1d2733; height:11px; margin:3px; border-radius:5px; }
        QScrollBar::handle:horizontal { background:#526b84; border-radius:5px; min-width:26px; }
        QToolTip { background:#263748; color:#f0f6fc; border:1px solid #6b8ba9; padding:5px 8px; border-radius:5px; }
        QStatusBar { background:#18212b; color:#9fb1c6; border-top:1px solid #34485c; }
    )");

    // Размеры главного окна читаются из секции Hidden_launcher_settings файла launcher_settings.xml.
    // Если файл или отдельные параметры отсутствуют/некорректны, сохраняем
    // прежние значения по умолчанию.
    const QString windowConfigPath = QDir(simulatorRoot).filePath("cfg/launcher/launcher_settings.xml");
    QString windowConfigXml;
    QFile windowConfigFile(windowConfigPath);
    if (windowConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        windowConfigXml = QString::fromUtf8(windowConfigFile.readAll());
        windowConfigFile.close();
    }
    auto readWindowDimension = [&windowConfigXml](const QString &tag, int fallback) {
        bool ok = false;
        const int value = ConfigXml::readXmlSectionValue(windowConfigXml, "Hidden_launcher_settings", tag,
                                               QString::number(fallback)).toInt(&ok);
        return ok && value > 0 ? value : fallback;
    };
    const int minimumWidth = readWindowDimension("MinimalSizeWidth", 1400);
    const int minimumHeight = readWindowDimension("MinimalSizeHeight", 800);
    const int startWidth = qMax(minimumWidth, readWindowDimension("StartSizeWidth", 1920));
    const int startHeight = qMax(minimumHeight, readWindowDimension("StartSizeHeight", 1080));
    // Отображение официального сервера и кнопки входа управляется секцией Hidden_launcher_settings.
    // При отсутствии параметров сохраняем прежнее поведение: оба элемента видимы.
    const auto readWindowBool = [&windowConfigXml](const QString &tag, bool fallback) {
        const QString value = ConfigXml::readXmlSectionValue(
            windowConfigXml, "Hidden_launcher_settings", tag, fallback ? "true" : "false")
                                  .trimmed().toLower();
        if (value == "true" || value == "1" || value == "yes" || value == "on")
            return true;
        if (value == "false" || value == "0" || value == "no" || value == "off")
            return false;
        return fallback;
    };
    const bool showOfficialServer = readWindowBool("ShowOfficialServer", true);
    const bool showLoginButton = readWindowBool("ShowLoginButton", true);

    QMainWindow window;
    window.setProperty("rrsSourceTitle", QStringLiteral("Russian Railway Simulator Launcher"));
    window.setWindowTitle(launcherTranslation(window.property("rrsSourceTitle").toString(), gLauncherEnglish));
    window.setMinimumSize(minimumWidth, minimumHeight);
    window.resize(startWidth, startHeight);

    auto *root = new QWidget;
    auto *mainLayout = new QVBoxLayout(root);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setSpacing(10);

    auto *accountPanel = makePanel();
    auto *accountLayout = new QHBoxLayout(accountPanel);
    accountLayout->setContentsMargins(10, 6, 12, 6);
    accountLayout->setSpacing(6);

    auto *mainMenuGroup = new QButtonGroup(&window);
    mainMenuGroup->setExclusive(true);
    const QStringList mainMenuTitles = {"Главная", "Мультиплеер", "Журналы", "Документация", "Поезда", "Инструменты", "Дополнения", "Загрузки", "Скриншоты", "Настройки"};
    // Индексы иконок соответствуют прежней таблице рисунков makeMenuIcon().
    const QList<int> mainMenuIconIndices = {0, 1, 7, 3, 5, 8, 6, 2, 3, 4};
    QList<QPushButton*> mainMenuButtons;
    for (int i = 0; i < mainMenuTitles.size(); ++i) {
        auto *button = new QPushButton(mainMenuTitles[i]);
        button->setObjectName("navButton");
        button->setIcon(makeMenuIcon(mainMenuIconIndices[i]));
        button->setIconSize(QSize(21, 21));
        button->setMinimumHeight(42);
        button->setCheckable(true);
        button->setCursor(Qt::PointingHandCursor);
        // Главная навигация не должна получать отдельную рамку фокуса:
        // активная вкладка обозначается только состоянием :checked.
        button->setFocusPolicy(Qt::NoFocus);
        mainMenuGroup->addButton(button);
        accountLayout->addWidget(button);
        mainMenuButtons.append(button);
    }
    mainMenuButtons.first()->setChecked(true);
    accountLayout->addStretch(1);

    auto *accountStack = new QStackedWidget;
    accountStack->setFixedHeight(40);
    accountStack->setFixedWidth(92);
    auto *loginButton = new QPushButton("Войти");
    loginButton->setObjectName("primary");
    loginButton->setFixedHeight(38);
    loginButton->setMinimumWidth(0);
    accountStack->addWidget(loginButton);

    auto *profile = new QWidget;
    auto *profileLayout = new QHBoxLayout(profile);
    profileLayout->setContentsMargins(8, 0, 8, 0);
    auto *avatar = new QLabel("●");
    avatar->setAlignment(Qt::AlignCenter);
    avatar->setFixedSize(28, 28);
    avatar->setStyleSheet("background:#354b68; border-radius:14px;");
    auto *nickname = new QLabel("Никнейм");
    QFont nicknameFont = nickname->font();
    nicknameFont.setBold(true);
    nickname->setFont(nicknameFont);
    profileLayout->addWidget(avatar);
    profileLayout->addWidget(nickname);
    accountStack->addWidget(profile);
    accountStack->setVisible(showLoginButton);
    accountLayout->addWidget(accountStack);
    mainLayout->addWidget(accountPanel);

    auto *pages = new QStackedWidget;
    mainLayout->addWidget(pages, 1);

    // Главная страница симулятора
    auto *buildsPage = new QWidget;
    auto *buildsLayout = new QVBoxLayout(buildsPage);
    buildsLayout->setContentsMargins(4, 4, 4, 4);
    buildsLayout->setSpacing(14);

    auto *workspace = makePanel();
    auto *workLayout = new QVBoxLayout(workspace);
    workLayout->setContentsMargins(14, 12, 14, 14);
    workLayout->setSpacing(12);

    // Блок запуска сервера размещается справа в строке выбора маршрута.
    auto *launchGroup = new QWidget;
    auto *launchGroupLayout = new QHBoxLayout(launchGroup);
    launchGroupLayout->setContentsMargins(0, 0, 0, 0);
    launchGroupLayout->setSpacing(0);
    auto *launch = new QPushButton("Запустить сервер");
    launch->setObjectName("launchMain");
    launch->setFixedSize(190, 62);
    auto *more = new QToolButton;
    more->setObjectName("launchArrow");
    more->setText(QString());
    more->setToolButtonStyle(Qt::ToolButtonTextOnly);
    more->setPopupMode(QToolButton::InstantPopup);
    more->setFixedSize(34, 62);
    more->setStyleSheet("QToolButton#launchArrow { background:#2878c7; color:white; border:1px solid #398bd9; border-left:0; border-top-right-radius:6px; border-bottom-right-radius:6px; border-top-left-radius:0; border-bottom-left-radius:0; padding:0; text-align:right; } QToolButton#launchArrow::menu-indicator { subcontrol-origin: padding; subcontrol-position: right bottom; right:8px; bottom:5px; } QToolButton#launchArrow:hover { background:#398bd9; border-color:#62a7e8; } QToolButton#launchArrow:pressed { background:#2166a8; border-color:#398bd9; }");
    launch->setStyleSheet("QPushButton#launchMain { background:#2878c7; color:white; border:1px solid #398bd9; border-right:0; border-top-left-radius:6px; border-bottom-left-radius:6px; border-top-right-radius:0; border-bottom-right-radius:0; font-weight:bold; font-size:14px; padding:6px 12px; } QPushButton#launchMain:hover { background:#398bd9; border-color:#62a7e8; } QPushButton#launchMain:pressed { background:#2166a8; border-color:#398bd9; }");
    auto *launchMenu = new QMenu(more);
    QAction *launchViewerAction = launchMenu->addAction("Запустить Viewer");
    QAction *launchRouteMapAction = launchMenu->addAction("Запустить карту маршрута");
    more->setMenu(launchMenu);
    launchGroupLayout->addWidget(launch);
    launchGroupLayout->addWidget(more);
    // Выбор маршрута симулятора. Названия берём из description.xml
    // (узел Config/Route/Title), а при отсутствии файла используем имя папки.
    const QString routesDirectory = QDir(simulatorRoot).filePath("routes");
    const QFileInfoList routeDirectories = QDir(routesDirectory).entryInfoList(
        QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name | QDir::IgnoreCase);

    auto *routeSelectionPanel = makePanel();
    auto *routeSelectionLayout = new QHBoxLayout(routeSelectionPanel);
    routeSelectionLayout->setContentsMargins(12, 10, 12, 10);
    routeSelectionLayout->setSpacing(10);
    auto *routeSelectionLabel = new QLabel("Маршрут:");
    routeSelectionLabel->setStyleSheet("background:transparent; font-weight:600;");
    auto *routeSelector = new MainSettingsComboBox;
    routeSelector->setObjectName("mainRouteSelector");
    routeSelector->setMinimumHeight(42);
    routeSelector->setFixedWidth(500);
    routeSelector->addItem("Выберите маршрут...", QString());
    for (const QFileInfo &routeInfo : routeDirectories) {
        QString routeTitle = routeInfo.fileName();
        QString descriptionPath = QDir(routeInfo.absoluteFilePath()).filePath("description.xml");
        if (!QFileInfo::exists(descriptionPath))
            descriptionPath = QDir(routeInfo.absoluteFilePath()).filePath("description");
        QFile descriptionFile(descriptionPath);
        if (descriptionFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QXmlStreamReader routeXml(&descriptionFile);
            bool inRoute = false;
            while (!routeXml.atEnd()) {
                routeXml.readNext();
                if (routeXml.isStartElement()) {
                    if (routeXml.name() == QStringLiteral("Route")) inRoute = true;
                    else if (inRoute && routeXml.name() == QStringLiteral("Title")) {
                        const QString title = routeXml.readElementText().trimmed();
                        if (!title.isEmpty()) routeTitle = title;
                    }
                } else if (routeXml.isEndElement() && routeXml.name() == QStringLiteral("Route")) {
                    inRoute = false;
                }
            }
        }
        routeSelector->addItem(routeTitle, routeInfo.absoluteFilePath());
    }
    if (routeDirectories.isEmpty()) {
        routeSelector->setItemText(0, "В каталоге routes нет маршрутов");
        routeSelector->setEnabled(false);
    }

    auto *scenarioDate = new GraphicsDateEdit(QDate::currentDate());
    scenarioDate->setCalendarPopup(true);
    scenarioDate->setDisplayFormat("dd.MM.yyyy");
    scenarioDate->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    scenarioDate->setMinimumHeight(32);
    scenarioDate->setFixedWidth(140);
    auto *scenarioTime = new GraphicsTimeEdit(QTime::currentTime());
    scenarioTime->setObjectName("scenarioTime");
    scenarioTime->setDisplayFormat("HH:mm:ss");
    scenarioTime->setTime(QTime::currentTime());
    scenarioTime->setMinimumHeight(32);
    scenarioTime->setMinimumWidth(105);
    auto *scenarioSystemTime = new GraphicsCheckBox("Системное время");
    scenarioSystemTime->setStyleSheet(R"(
        QCheckBox { background:transparent; color:#e7edf5; spacing:8px; }
        QCheckBox::indicator { width:16px; height:16px; border:1px solid #718ba5; border-radius:4px; background:#202c39; }
        QCheckBox::indicator:checked { background:#202c39; border:1px solid #75baf0; }
        QCheckBox::indicator:checked:hover { background:#30465c; border:1px solid #b5dcff; }
        QCheckBox::indicator:unchecked:hover { border:1px solid #9bcdf4; background:#30465c; }
    )");
    scenarioSystemTime->setTristate(false);
    scenarioSystemTime->setCheckable(true);
    scenarioSystemTime->setChecked(true);
    scenarioSystemTime->setCursor(Qt::PointingHandCursor);
    auto updateScenarioDateTimeEnabled = [scenarioDate, scenarioTime](bool useSystemTime) {
        scenarioDate->setEnabled(!useSystemTime);
        scenarioTime->setEnabled(!useSystemTime);
    };
    QObject::connect(scenarioSystemTime, &QCheckBox::toggled, &window,
        updateScenarioDateTimeEnabled);
    // Применяем состояние и при инициализации, и при каждом нажатии галочки.
    updateScenarioDateTimeEnabled(scenarioSystemTime->isChecked());

    auto *startDateLabel = new QLabel("Дата старта:");
    startDateLabel->setStyleSheet("background:transparent; font-weight:600;");
    auto *startTimeLabel = new QLabel("Время:");
    startTimeLabel->setStyleSheet("background:transparent; font-weight:600;");
    routeSelectionLayout->addWidget(routeSelectionLabel);
    routeSelectionLayout->addWidget(routeSelector);
    routeSelectionLayout->addStretch(1);
    routeSelectionLayout->addWidget(launchGroup, 0, Qt::AlignRight | Qt::AlignVCenter);
    workLayout->addWidget(routeSelectionPanel);

    auto *sectionPages = new QStackedWidget;
    sectionPages->setStyleSheet("QStackedWidget { background:transparent; border:0; }");
    auto *scenarioPage = new QWidget;
    scenarioPage->setStyleSheet("QWidget { background:transparent; }");
    auto *scenarioLayout = new QVBoxLayout(scenarioPage);
    scenarioLayout->setContentsMargins(0, 4, 0, 4);
    scenarioLayout->setSpacing(12);

    // Горизонтальная компоновка: выбор сценария слева, генератор справа.
    auto *scenarioEditorColumn = new QHBoxLayout;
    scenarioEditorColumn->setContentsMargins(0, 6, 0, 6);
    scenarioEditorColumn->setSpacing(12);

    auto *scenarioFormPanel = makePanel();
    scenarioFormPanel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    auto *scenarioFormLayout = new QVBoxLayout(scenarioFormPanel);
    scenarioFormLayout->setContentsMargins(14, 9, 14, 9);
    scenarioFormLayout->setSpacing(6);
    auto *scenarioFormTitle = heading("Генерация свободной поездки");
    scenarioFormTitle->setStyleSheet("background:transparent;");
    scenarioFormLayout->addWidget(scenarioFormTitle);

    // Все параметры свободной поездки располагаются вертикально, друг под другом.
    auto *scenarioForm = new QFormLayout;
    scenarioForm->setHorizontalSpacing(12);
    scenarioForm->setVerticalSpacing(6);
    scenarioForm->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    scenarioForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    auto makeScenarioCombo = [](const QStringList &items) {
        auto *combo = new MainSettingsComboBox;
        combo->addItems(items);
        combo->setMinimumHeight(29);
        combo->setFixedWidth(500);
        combo->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        return combo;
    };
    auto *scenarioTrain = makeScenarioCombo({"Выберите поезд..."});
    // Каталог поездов свободной поездки перечитывается после установки дополнений.
    // В качестве данных хранится полный путь к XML-конфигурации.
    auto refreshScenarioTrainCombo = [scenarioTrain, simulatorRoot]() {
        const QString previousPath = scenarioTrain->currentData().toString();
        const QSignalBlocker blocker(scenarioTrain);
        scenarioTrain->clear();
        scenarioTrain->addItem("Выберите поезд...", QString());

        const QString generatorTrainsDirectory = QDir(simulatorRoot).filePath("cfg/trains");
        const QFileInfoList generatorTrainFiles = QDir(generatorTrainsDirectory).entryInfoList(
            {"*.xml"}, QDir::Files, QDir::Name | QDir::IgnoreCase);
        for (const QFileInfo &trainInfo : generatorTrainFiles) {
            QFile trainFile(trainInfo.absoluteFilePath());
            if (!trainFile.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
            QXmlStreamReader trainXml(&trainFile);
            QString trainTitle;
            bool inCommon = false;
            while (!trainXml.atEnd()) {
                trainXml.readNext();
                if (trainXml.isStartElement() && trainXml.name() == QStringLiteral("Common"))
                    inCommon = true;
                else if (trainXml.isStartElement() && inCommon && trainXml.name() == QStringLiteral("Title"))
                    trainTitle = trainXml.readElementText().trimmed();
                else if (trainXml.isEndElement() && trainXml.name() == QStringLiteral("Common"))
                    inCommon = false;
            }
            if (trainXml.hasError()) continue;
            if (trainTitle.isEmpty()) trainTitle = trainInfo.completeBaseName();
            scenarioTrain->addItem(trainTitle, trainInfo.absoluteFilePath());
        }

        const int previousIndex = previousPath.isEmpty() ? 0 : scenarioTrain->findData(previousPath);
        scenarioTrain->setCurrentIndex(previousIndex >= 0 ? previousIndex : 0);
    };
    refreshScenarioTrainCombo();
    auto *scenarioStartPoint = makeScenarioCombo({QString()});
    auto *scenarioStartDirection = makeScenarioCombo({"Прямое", "Обратное"});
    // По умолчанию движение задано в прямом направлении.
    scenarioStartDirection->setCurrentIndex(0);
    auto *scenarioTrajectory = makeScenarioCombo({QString()});

    // Для длинных списков точек и траекторий разрешаем ввод текста.
    // Completer ищет совпадения по любой части названия, без учёта регистра;
    // новые значения в список не добавляются.
    auto enableScenarioComboSearch = [scenarioStartPoint, &liveTranslationFilter](QComboBox *combo) {
        combo->setEditable(true);
        combo->setInsertPolicy(QComboBox::NoInsert);
        combo->setDuplicatesEnabled(false);
        if (QLineEdit *edit = combo->lineEdit()) {
            edit->setClearButtonEnabled(false);
            const QString hint = combo == scenarioStartPoint
                ? QStringLiteral("Выберите точку старта...")
                : QStringLiteral("Выберите стартовую траекторию...");
            edit->setProperty("rrsFocusPlaceholder", hint);
            edit->setPlaceholderText(hint);
            edit->installEventFilter(&liveTranslationFilter);
            edit->clear();
        }
        if (QCompleter *completer = combo->completer()) {
            completer->setCaseSensitivity(Qt::CaseInsensitive);
            completer->setFilterMode(Qt::MatchContains);
            completer->setCompletionMode(QCompleter::PopupCompletion);
        }
    };
    enableScenarioComboSearch(scenarioStartPoint);
    enableScenarioComboSearch(scenarioTrajectory);
    auto *scenarioTrajectoryDirection = makeScenarioCombo({"Выберите направление...", "Прямое", "Обратное"});
    auto *scenarioCoordinate = new GraphicsDoubleSpinBox;
    scenarioCoordinate->setObjectName("scenarioCoordinate");
    scenarioCoordinate->setRange(-1000000000.0, 1000000000.0);
    scenarioCoordinate->setDecimals(3);
    scenarioCoordinate->setValue(0.0);
    scenarioCoordinate->setSingleStep(1.0);
    scenarioCoordinate->setMinimumHeight(29);
    scenarioCoordinate->setProperty("coordinateConfirmed", false);
    QObject::connect(scenarioCoordinate, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
        scenarioCoordinate, [scenarioCoordinate](double) { scenarioCoordinate->setProperty("coordinateConfirmed", true); });
    auto addScenarioFormRow = [scenarioForm](const QString &caption, QWidget *field) {
        auto *label = new QLabel(caption);
        label->setMinimumWidth(300); // увеличиваем только левую колонку: поля смещаются вправо
        label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        label->setStyleSheet("background:transparent;");
        scenarioForm->addRow(label, field);
        // Выравниваем только сами поля по правому краю их колонки.
        // Названия параметров остаются на прежнем месте слева.
        scenarioForm->setAlignment(field, Qt::AlignRight | Qt::AlignVCenter);
    };
    addScenarioFormRow("Поезд:", scenarioTrain);
    addScenarioFormRow("Направление движения:", scenarioStartDirection);
    addScenarioFormRow("Точка старта:", scenarioStartPoint);
    addScenarioFormRow("Стартовая траектория:", scenarioTrajectory);
    addScenarioFormRow("Направление на стартовой траектории:", scenarioTrajectoryDirection);
    addScenarioFormRow("Координата:", scenarioCoordinate);
    auto *generatorBodyLayout = new QVBoxLayout;
    generatorBodyLayout->setSpacing(10);
    auto *configurationColumn = new QVBoxLayout;
    configurationColumn->setSpacing(8);
    configurationColumn->addLayout(scenarioForm);
    generatorBodyLayout->addLayout(configurationColumn, 0);

    auto *addedTrainsPanel = makePanel();
    addedTrainsPanel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    addedTrainsPanel->setMinimumWidth(250);
    auto *addedTrainsLayout = new QVBoxLayout(addedTrainsPanel);
    addedTrainsLayout->setContentsMargins(10, 8, 10, 8);
    addedTrainsLayout->setSpacing(7);
    auto *addedTrainsTitle = heading("Добавленные поезда");
    addedTrainsTitle->setStyleSheet("background:transparent;");
    addedTrainsLayout->addWidget(addedTrainsTitle);

    auto *addedTrainsList = new QListWidget;
    addedTrainsList->setMinimumHeight(90);
    addedTrainsList->setStyleSheet(R"(
        QListWidget { background:#303640; border:1px solid #465363; border-radius:6px; }
        QListWidget::item { background:transparent; color:#b8c9df; padding:2px 4px; margin:2px; border:0; border-radius:5px; }
        QListWidget::item:hover { background:rgba(155,188,229,24); }
        QListWidget::item:selected { background:#285b8e; color:white; }
    )");
    addedTrainsLayout->addWidget(addedTrainsList, 1);

    auto *startDateTimeRow = new QHBoxLayout;
    startDateTimeRow->setSpacing(8);
    startDateLabel->setStyleSheet("background:transparent; font-weight:600;");
    startTimeLabel->setStyleSheet("background:transparent; font-weight:600;");
    startDateTimeRow->addWidget(startDateLabel);
    startDateTimeRow->addWidget(scenarioDate);
    startDateTimeRow->addWidget(startTimeLabel);
    startDateTimeRow->addWidget(scenarioTime);
    startDateTimeRow->addWidget(scenarioSystemTime);
    startDateTimeRow->addStretch(1);
    addedTrainsLayout->addLayout(startDateTimeRow);

    // До выбора маршрута блокируем все параметры генератора, включая дату,
    // время и системное время. Уведомление появляется при попытке взаимодействия.
    auto *routeSelectionGuard = new RouteSelectionGuard(routeSelector, &window);
    const QList<QWidget *> routeDependentControls = {
        scenarioTrain, scenarioStartDirection, scenarioStartPoint, scenarioTrajectory,
        scenarioTrajectoryDirection, scenarioCoordinate, scenarioDate, scenarioTime,
        scenarioSystemTime
    };
    for (QWidget *control : routeDependentControls) {
        control->installEventFilter(routeSelectionGuard);
        // Элементы остаются визуально в обычном активном стиле; блокируется
        // только взаимодействие через RouteSelectionGuard до выбора маршрута.
        control->setProperty("routeDependentControl", true);
    }
    // Редакторы внутри полей даты, времени и координаты тоже должны быть защищены.
    for (QWidget *control : routeDependentControls) {
        const auto children = control->findChildren<QWidget *>();
        for (QWidget *child : children)
            child->installEventFilter(routeSelectionGuard);
    }

    auto *addedTrainButtons = new QHBoxLayout;
    addedTrainButtons->setSpacing(8);
    auto *addConfiguredTrainButton = new QPushButton("＋ Добавить");
    auto *removeConfiguredTrainButton = new QPushButton("− Удалить");
    for (auto *button : {addConfiguredTrainButton, removeConfiguredTrainButton}) {
        button->setObjectName("scenarioActionButton");
        button->setStyleSheet(scenarioActionButtonStyle);
        button->setMinimumHeight(32);
        button->setCursor(Qt::PointingHandCursor);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        addedTrainButtons->addWidget(button);
    }
    removeConfiguredTrainButton->setEnabled(false);
    // Порядок сверху вниз: поля, кнопки, список добавленных поездов.
    addedTrainButtons->setAlignment(Qt::AlignLeft);
    configurationColumn->addLayout(addedTrainButtons);
    configurationColumn->addWidget(addedTrainsPanel, 1);

    scenarioFormLayout->addLayout(generatorBodyLayout);
    scenarioEditorColumn->addWidget(scenarioFormPanel, 0);

    QObject::connect(addConfiguredTrainButton, &QPushButton::clicked, &window,
        [scenarioTrain, scenarioStartPoint, scenarioTrajectory, scenarioTrajectoryDirection, scenarioCoordinate,
         addedTrainsList, removeConfiguredTrainButton]() {
            if (scenarioTrain->currentIndex() <= 0) {
                QMessageBox::information(nullptr, "Добавление поезда", "Сначала выберите поезд в поле «Поезд».");
                return;
            }

            if (scenarioTrajectory->currentIndex() <= 0) {
                QMessageBox::information(nullptr, "Добавление поезда", "Выберите стартовую траекторию или точку старта.");
                return;
            }
            const QString trajectory = scenarioTrajectory->currentText();
            // Сначала проверяем занятость траектории: повторное нажатие «Добавить»
            // должно сразу сообщать о конфликте, не требуя повторного подтверждения координаты.
            for (int i = 0; i < addedTrainsList->count(); ++i) {
                const QListWidgetItem *existingItem = addedTrainsList->item(i);
                if (existingItem && existingItem->data(Qt::UserRole + 1).toString() == trajectory) {
                    QMessageBox::information(nullptr, "Добавление поезда",
                        QString("Стартовая траектория «%1» уже занята другим поездом.").arg(trajectory));
                    return;
                }
            }

            if (scenarioTrajectoryDirection->currentIndex() <= 0) {
                QMessageBox::information(nullptr, "Добавление поезда", "Выберите направление на стартовой траектории.");
                return;
            }
            if (!scenarioCoordinate->property("coordinateConfirmed").toBool()) {
                QMessageBox::information(nullptr, "Добавление поезда", "Укажите координату старта.");
                return;
            }

            const bool usesStartPoint = scenarioStartPoint->currentIndex() > 0;
            const QString startPointName = usesStartPoint ? scenarioStartPoint->currentText() : QString();
            const QString trajectoryDirection = scenarioTrajectoryDirection->currentText();
            const QString coordinate = QLocale().toString(scenarioCoordinate->value(), 'f', 3);

            auto *configuredTrainItem = new QListWidgetItem;
            configuredTrainItem->setData(Qt::UserRole, scenarioTrain->currentData());
            configuredTrainItem->setData(Qt::UserRole + 1, trajectory);
            configuredTrainItem->setData(Qt::UserRole + 2, trajectoryDirection);
            configuredTrainItem->setData(Qt::UserRole + 3, scenarioCoordinate->value());
            configuredTrainItem->setData(Qt::UserRole + 4, usesStartPoint);
            configuredTrainItem->setData(Qt::UserRole + 5, startPointName);
            addedTrainsList->addItem(configuredTrainItem);

            // Имя поезда слева, сохранённые параметры движения справа.
            auto *rowWidget = new QWidget(addedTrainsList);
            rowWidget->setMinimumHeight(40);
            rowWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            rowWidget->setStyleSheet("background:transparent;");
            auto *rowLayout = new QHBoxLayout(rowWidget);
            rowLayout->setContentsMargins(8, 0, 8, 0);
            rowLayout->setSpacing(12);
            rowLayout->setAlignment(Qt::AlignVCenter);

            auto *trainNameLabel = new QLabel(scenarioTrain->currentText(), rowWidget);
            trainNameLabel->setFont(addedTrainsList->font());
            trainNameLabel->setStyleSheet("background:transparent; color:#e7edf5;");
            trainNameLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            trainNameLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

            const QString leadingLocation = usesStartPoint ? startPointName : trajectory;
            auto *trainDetailsLabel = new QLabel(
                QString("%1  ·  %2  ·  %3").arg(leadingLocation, trajectoryDirection, coordinate), rowWidget);
            trainDetailsLabel->setFont(addedTrainsList->font());
            trainDetailsLabel->setStyleSheet("background:transparent; color:#c0ccda;");
            trainDetailsLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
            trainDetailsLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

            rowLayout->addWidget(trainNameLabel, 1);
            rowLayout->addWidget(trainDetailsLabel, 0);
            configuredTrainItem->setSizeHint(QSize(0, 42));
            addedTrainsList->setItemWidget(configuredTrainItem, rowWidget);

            addedTrainsList->setCurrentItem(configuredTrainItem);
            removeConfiguredTrainButton->setEnabled(true);
            // Сохранённая координата остаётся подтверждённой для следующего поезда.
            // Повторный ввод не требуется, если пользователь не менял её значение.
        });
    QObject::connect(removeConfiguredTrainButton, &QPushButton::clicked, &window,
        [addedTrainsList, removeConfiguredTrainButton]() {
            const int row = addedTrainsList->currentRow();
            if (row < 0) return;
            delete addedTrainsList->takeItem(row);
            removeConfiguredTrainButton->setEnabled(addedTrainsList->count() > 0);
        });
    QObject::connect(addedTrainsList, &QListWidget::currentRowChanged, &window,
        [removeConfiguredTrainButton](int row) {
            removeConfiguredTrainButton->setEnabled(row >= 0);
        });

    // Нижняя плашка под генератором: выбор сценария и описание.
    // Она намеренно компактнее основной зоны генерации свободной поездки.
    auto *scenarioInfoPanel = makePanel();
    scenarioInfoPanel->setMinimumHeight(190);
    scenarioInfoPanel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    auto *scenarioInfoLayout = new QVBoxLayout(scenarioInfoPanel);
    scenarioInfoLayout->setContentsMargins(16, 12, 16, 12);
    scenarioInfoLayout->setSpacing(22);

    // Сначала список сценариев, ниже — описание выбранного сценария.
    auto *scenarioSelectionColumn = new QVBoxLayout;
    scenarioSelectionColumn->setSpacing(6);
    auto *scenarioListTitle = heading("Выбор сценария");
    scenarioListTitle->setStyleSheet("background:transparent;");
    scenarioSelectionColumn->addWidget(scenarioListTitle);

    auto *scenarios = new QListWidget;
    scenarios->setMinimumHeight(100);
    scenarios->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scenarios->setStyleSheet(R"(
        QListWidget { background:#303640; border:1px solid #465363; border-radius:6px; }
        QListWidget::item { background:transparent; color:#b8c9df; padding:3px 10px; margin:1px; border:0; border-radius:5px; }
        QListWidget::item:hover { background:rgba(155,188,229,24); }
        QListWidget::item:selected { background:#354b68; color:white; }
    )");
    // Сценарии загружаются после выбора маршрута. По умолчанию ничего не выбрано.
    scenarios->setSelectionMode(QAbstractItemView::SingleSelection);
    scenarios->setCurrentRow(-1);
    scenarioSelectionColumn->addWidget(scenarios, 1);
    // Верхняя область со списком занимает примерно половину высоты плашки.
    scenarioInfoLayout->addLayout(scenarioSelectionColumn, 1);

    auto *scenarioDescriptionWidget = new QWidget;
    auto *scenarioDescriptionColumn = new QVBoxLayout(scenarioDescriptionWidget);
    scenarioDescriptionColumn->setContentsMargins(0, 0, 0, 0);
    scenarioDescriptionColumn->setSpacing(6);
    auto *detailsTitle = heading("Описание");
    detailsTitle->setStyleSheet("background:transparent;");
    scenarioDescriptionColumn->addWidget(detailsTitle);

    auto *detailsText = new QLabel;
    detailsText->setWordWrap(true);
    detailsText->setObjectName("muted");
    detailsText->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    detailsText->setStyleSheet("background:transparent;");
    scenarioDescriptionColumn->addWidget(detailsText, 1);
    // Блок описания всегда занимает своё место, даже если сценарий не выбран.
    scenarioInfoLayout->addWidget(scenarioDescriptionWidget, 1);

    // Выбор сценария располагается первым, слева; генератор — справа.
    scenarioEditorColumn->insertWidget(0, scenarioInfoPanel, 1);

    // Обе колонки делят доступную ширину поровну.
    scenarioEditorColumn->setStretch(0, 1);
    scenarioEditorColumn->setStretch(1, 1);
    scenarioLayout->addLayout(scenarioEditorColumn, 1);
    sectionPages->addWidget(scenarioPage);

    auto makeTabPage = [](const QString &title, const QString &message) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(8, 8, 8, 8);
        auto *label = new QLabel(message);
        label->setAlignment(Qt::AlignCenter);
        label->setObjectName("muted");
        label->setWordWrap(true);
        layout->addWidget(label, 1);
        return page;
    };
    auto *trainsPage = new QWidget;
    trainsPage->setObjectName("trainsPage");
    trainsPage->setStyleSheet("QWidget#trainsPage { background:transparent; }");
    auto *trainsRoot = new QVBoxLayout(trainsPage);
    trainsRoot->setContentsMargins(4, 4, 4, 4);
    trainsRoot->setSpacing(10);

    auto makeTrainPanel = [](const QString &title, QLabel **headerOut = nullptr) {
        auto *panel = makePanel();
        auto *layout = new QVBoxLayout(panel);
        layout->setContentsMargins(10, 8, 10, 8);
        layout->setSpacing(6);
        auto *header = heading(title);
        header->setStyleSheet("background:transparent;");
        layout->addWidget(header);
        if (headerOut) *headerOut = header;
        return qMakePair(panel, layout);
    };
    auto makeTrainSearch = [](const QString &placeholder) {
        auto *edit = new QLineEdit;
        edit->setPlaceholderText(placeholder);
        edit->setMinimumHeight(32);
        edit->setStyleSheet("QLineEdit { background:#292e36; color:#e7eaf0; border:1px solid #4b5563; border-radius:5px; padding:5px 8px; } QLineEdit:focus { border-color:#6b9acb; }");
        return edit;
    };
    auto makeTrainList = [] {
        auto *list = new QListWidget;
        list->setStyleSheet(R"(
            QListWidget { background:#303640; border:1px solid #465363; border-radius:6px; }
            QListWidget::item { background:transparent; color:#b8c9df; padding:3px 8px; margin:1px; border:0; border-radius:5px; }
            QListWidget::item:hover { background:rgba(155,188,229,24); }
            QListWidget::item:selected { background:#285b8e; color:white; }
        )");
        return list;
    };

    auto *upperTrains = new QHBoxLayout;
    upperTrains->setSpacing(10);

    auto [createdTrainsPanel, createdTrainsLayout] = makeTrainPanel("Созданные поезда");
    auto *createdTrainSearch = makeTrainSearch("Поиск по поездам...");
    auto *createdTrains = makeTrainList();
    // Сортируем список по отображаемому названию поезда, а не по имени XML-файла.
    // Сортировка автоматически применяется также к новым и переименованным поездам.
    createdTrains->setSortingEnabled(true);
    createdTrains->sortItems(Qt::AscendingOrder);
    createdTrainsLayout->addWidget(createdTrainSearch);
    createdTrainsLayout->addWidget(createdTrains, 1);
    createdTrainsPanel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    upperTrains->addWidget(createdTrainsPanel, 1);

    auto [unitsPanel, unitsLayout] = makeTrainPanel("Подвижные единицы");
    auto *unitSearch = makeTrainSearch("Поиск по единицам...");
    auto *units = makeTrainList();
    unitsLayout->addWidget(unitSearch);
    unitsLayout->addWidget(units, 1);
    unitsPanel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    upperTrains->addWidget(unitsPanel, 1);

    QLabel *unitDetailsTitle = nullptr;
    auto [unitDetailsPanel, unitDetailsLayout] = makeTrainPanel("ВЛ80с-1274", &unitDetailsTitle);
    // Начальное приближение основного просмотрщика берётся из Hidden_launcher_settings
    // файла cfg/launcher/launcher_settings.xml. Миниатюры состава используют собственный масштаб.
    float defaultCameraZoom = 2.0f;
    const QString cameraConfigPath = QDir(simulatorRoot).filePath("cfg/launcher/launcher_settings.xml");
    QFile cameraConfigFile(cameraConfigPath);
    if (cameraConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        const QString cameraConfigXml = QString::fromUtf8(cameraConfigFile.readAll());
        bool zoomOk = false;
        const float configuredZoom = ConfigXml::readXmlSectionValue(
            cameraConfigXml, "Hidden_launcher_settings", "DefaultCameraZoom", "2.0").toFloat(&zoomOk);
        if (zoomOk && std::isfinite(configuredZoom) && configuredZoom >= 0.2f && configuredZoom <= 8.0f)
            defaultCameraZoom = configuredZoom;
        cameraConfigFile.close();
    }
    auto *unitPreviewStack = new QStackedWidget;
    auto *unitPreview = new GltfPreviewWidget(nullptr, defaultCameraZoom);
    unitPreviewStack->addWidget(unitPreview);

    // Галерея хранится отдельно для каждого конфига подвижной единицы:
    // cfg/launcher/preview_gallery/<имя конфига без .xml>/
    auto *unitGalleryWidget = new QWidget;
    auto *unitGalleryLayout = new QHBoxLayout(unitGalleryWidget);
    unitGalleryLayout->setContentsMargins(4, 4, 4, 4);
    unitGalleryLayout->setSpacing(6);
    unitPreviewStack->addWidget(unitGalleryWidget);
    unitDetailsLayout->addWidget(unitPreviewStack, 1);

    // Галерея создаётся заново для каждой выбранной единицы. Это исключает
    // повторное использование виджетов и соединений от предыдущего просмотра.
    auto galleryPage = std::make_shared<QWidget *>(unitGalleryWidget);
    auto showUnitGallery = [galleryPage, unitPreviewStack, simulatorRoot]
                           (const QString &configName) {
        QWidget *oldPage = *galleryPage;
        if (oldPage) {
            unitPreviewStack->setCurrentIndex(0);
            unitPreviewStack->removeWidget(oldPage);
            oldPage->deleteLater();
            *galleryPage = nullptr;
        }

        auto *page = new QWidget;
        *galleryPage = page;
        auto *layout = new QHBoxLayout(page);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(6);
        unitPreviewStack->addWidget(page);

        const QString galleryDirectory = QDir(simulatorRoot).filePath(
            QStringLiteral("cfg/launcher/preview_gallery/") + configName);
        const QStringList imageFilters = {
            QStringLiteral("*.png"), QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"),
            QStringLiteral("*.webp"), QStringLiteral("*.bmp")
        };
        QDir galleryDir(galleryDirectory);
        const QFileInfoList imageFiles = galleryDir.entryInfoList(
            imageFilters, QDir::Files, QDir::Name | QDir::IgnoreCase);

        if (imageFiles.isEmpty()) {
            auto *emptyLabel = new QLabel(
                QStringLiteral("Изображения выбранной подвижной единицы отсутствуют"), page);
            emptyLabel->setAlignment(Qt::AlignCenter);
            emptyLabel->setWordWrap(true);
            emptyLabel->setStyleSheet("color:#aebdce; padding:20px;");
            layout->addWidget(emptyLabel, 1);
            unitPreviewStack->setCurrentWidget(page);
            return;
        }

        QStringList imagePaths;
        for (const QFileInfo &info : imageFiles)
            imagePaths.append(info.absoluteFilePath());

        auto *previousButton = new QToolButton(page);
        auto *nextButton = new QToolButton(page);
        previousButton->setArrowType(Qt::LeftArrow);
        nextButton->setArrowType(Qt::RightArrow);
        for (QToolButton *button : {previousButton, nextButton}) {
            button->setCursor(Qt::PointingHandCursor);
            button->setToolButtonStyle(Qt::ToolButtonIconOnly);
            button->setFixedSize(34, 48);
            button->setContentsMargins(0, 0, 0, 0);
            button->setStyleSheet(
                "QToolButton { color:#f1f5fa; background:rgba(25,36,49,105); "
                "border:1px solid rgba(151,174,197,135); border-radius:6px; "
                "padding:0px; margin:0px; }"
                "QToolButton:hover { background:rgba(67,91,117,165); "
                "border-color:rgba(190,216,240,210); }"
                "QToolButton:pressed { background:rgba(25,36,49,205); }"
                "QToolButton:disabled { color:rgba(210,222,235,100); "
                "background:rgba(25,36,49,55); border-color:rgba(151,174,197,65); }");
        }

        // Все элементы управления являются дочерними элементами изображения.
        // Поэтому они рисуются поверх него и не перекрывают область отрисовки.
        auto *imageLabel = new GalleryPixmapLabel(page);
        auto *counterLabel = new QLabel(imageLabel);
        counterLabel->setAlignment(Qt::AlignCenter);
        counterLabel->setStyleSheet(
            "QLabel { color:#e7edf5; background:rgba(20,30,42,190); "
            "border-radius:5px; padding:3px 10px; }");
        counterLabel->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        counterLabel->setParent(imageLabel);
        previousButton->setParent(imageLabel);
        nextButton->setParent(imageLabel);

        auto positionGalleryOverlay = [=]() {
            const QRect area = imageLabel->rect();
            previousButton->setGeometry(
                8, qMax(0, (area.height() - 48) / 2), 34, 48);
            nextButton->setGeometry(
                qMax(0, area.width() - 42),
                qMax(0, (area.height() - 48) / 2), 34, 48);
            counterLabel->adjustSize();
            counterLabel->move(
                qMax(0, (area.width() - counterLabel->width()) / 2),
                qMax(0, area.height() - counterLabel->height() - 5));
            previousButton->raise();
            nextButton->raise();
            counterLabel->raise();
        };

        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        layout->addWidget(imageLabel, 1);
        auto *resizeFilter = new GalleryOverlayResizeFilter(positionGalleryOverlay, imageLabel);
        imageLabel->installEventFilter(resizeFilter);
        positionGalleryOverlay();

        auto currentIndex = std::make_shared<int>(0);
        auto updateImage = [=]() {
            const int count = imagePaths.size();
            if (count <= 0) return;
            *currentIndex = (*currentIndex % count + count) % count;
            QPixmap pixmap(imagePaths.at(*currentIndex));
            imageLabel->setSourcePixmap(pixmap);
            counterLabel->setText(QStringLiteral("%1 / %2")
                                  .arg(*currentIndex + 1).arg(count));
            previousButton->setEnabled(count > 1);
            nextButton->setEnabled(count > 1);
        };
        imageLabel->setWheelCallback([currentIndex, updateImage](int direction) {
            *currentIndex += direction;
            updateImage();
        });
        QObject::connect(previousButton, &QToolButton::clicked,
                         page, [currentIndex, updateImage]() {
            --(*currentIndex);
            updateImage();
        });
        QObject::connect(nextButton, &QToolButton::clicked,
                         page, [currentIndex, updateImage]() {
            ++(*currentIndex);
            updateImage();
        });
        updateImage();
        unitPreviewStack->setCurrentWidget(page);
    };
    auto *unitSpecs = new QLabel;
    unitSpecs->setTextFormat(Qt::RichText);
    unitSpecs->setWordWrap(true);
    // Контрастная плашка характеристик: не используем palette(mid),
    // поскольку в некоторых темах этот цвет почти совпадает с фоном панели.
    unitSpecs->setStyleSheet("QLabel { background:rgba(48,61,78,150); color:palette(text); border:1px solid #60758d; border-radius:6px; padding:8px; }");
    auto setUnitSpecs = [unitSpecs](const QString &mass, const QString &payloadMass,
                                   const QString &length, const QString &axes,
                                   const QString &couplings, const QString &wheelDiameter) {
        const QString cellStyle = "padding:3px 10px 3px 0; vertical-align:top;";
        auto cell = [&cellStyle](const QString &label, const QString &value) {
            return QString("<td style=\"%1\">%2: %3</td>")
                .arg(cellStyle, label.toHtmlEscaped(), value.toHtmlEscaped());
        };
        unitSpecs->setText(QString("<table width=\"100%\" cellspacing=\"0\" cellpadding=\"0\">")
            + "<tr>" + cell("Масса", mass) + cell("Масса груза", payloadMass) + "</tr>"
            + "<tr>" + cell("Длина", length) + cell("Количество осей", axes) + "</tr>"
            + "<tr>" + cell("Тип автосцепок", couplings) + cell("Диаметр колёс", wheelDiameter) + "</tr></table>");
    };
    // Характеристики слева; справа по центру — галочки и вертикальная колонка кнопок.
    auto *unitSpecsOptionsRow = new QHBoxLayout;
    unitSpecsOptionsRow->setSpacing(18);
    unitSpecs->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    unitSpecsOptionsRow->addWidget(unitSpecs, 1);

    auto *unitControlsColumn = new QVBoxLayout;
    unitControlsColumn->setSpacing(0);
    unitControlsColumn->addStretch(1);

    auto *unitControlsRow = new QHBoxLayout;
    unitControlsRow->setSpacing(16);

    auto *unitOptionsColumn = new QVBoxLayout;
    unitOptionsColumn->setSpacing(12);
    auto *emptyLoadCheck = new GraphicsCheckBox("Порожний");
    auto *reverseOrientationCheck = new GraphicsCheckBox("Обратная ориентация");
    auto *brakeShoesCheck = new GraphicsCheckBox("На башмаках");
    for (auto *check : {emptyLoadCheck, reverseOrientationCheck, brakeShoesCheck}) {
        // Используем тот же стиль индикатора, что и на вкладке «Настройки»:
        // стандартная галочка Qt без собственной заливки/иконки.
        check->setStyleSheet(R"(
            QCheckBox { background:transparent; color:#e7edf5; spacing:8px; }
            QCheckBox::indicator {
                width:16px; height:16px;
                border:1px solid #718ba5;
                border-radius:4px;
                background:#202c39;
            }
            QCheckBox::indicator:checked {
                background:#202c39;
                border:1px solid #75baf0;
            }
            QCheckBox::indicator:unchecked:hover {
                border:1px solid #9bcdf4;
                background:#30465c;
            }
        )");
        check->setCursor(Qt::PointingHandCursor);
        unitOptionsColumn->addWidget(check);
    }
    unitControlsRow->addLayout(unitOptionsColumn);

    auto *unitActionsColumn = new QVBoxLayout;
    unitActionsColumn->setSpacing(8);
    auto *addUnitButton = new QPushButton("＋  Добавить");
    auto *removeUnitButton = new QPushButton("▤  Удалить");
    for (auto *button : {addUnitButton, removeUnitButton}) {
        button->setObjectName("scenarioActionButton");
        button->setStyleSheet(scenarioActionButtonStyle);
        button->setMinimumWidth(132);
        button->setMinimumHeight(36);
        button->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
        button->setCursor(Qt::PointingHandCursor);
        unitActionsColumn->addWidget(button);
    }
    unitControlsRow->addLayout(unitActionsColumn);
    unitControlsColumn->addLayout(unitControlsRow);
    unitControlsColumn->addStretch(1);

    unitSpecsOptionsRow->addLayout(unitControlsColumn);
    unitDetailsLayout->addLayout(unitSpecsOptionsRow);

    unitDetailsPanel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    upperTrains->addWidget(unitDetailsPanel, 2);
    trainsRoot->addLayout(upperTrains, 6);

    auto *lowerTrains = new QHBoxLayout;
    lowerTrains->setSpacing(10);
    auto [consistPanel, consistLayout] = makeTrainPanel("Состав поезда");
    auto *consistStrip = new ResponsiveConsistListWidget;
    consistStrip->setViewMode(QListView::IconMode);
    consistStrip->setFlow(QListView::LeftToRight);
    consistStrip->setWrapping(false);
    consistStrip->setMovement(QListView::Static);
    consistStrip->setResizeMode(QListView::Adjust);
    consistStrip->setIconSize(QSize(132, 88));
    consistStrip->setGridSize(QSize(231, 148));
    consistStrip->setSpacing(6);
    consistStrip->setWordWrap(true);
    consistStrip->setTextElideMode(Qt::ElideRight);
    consistStrip->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    consistStrip->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    consistStrip->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    consistStrip->horizontalScrollBar()->setSingleStep(40);
    consistStrip->horizontalScrollBar()->setPageStep(240);
    consistStrip->setStyleSheet(R"(
        QListWidget {
            background:#20262e;
            border:1px solid #465363;
            border-radius:6px;
        }
        QListWidget::item {
            background:#303d4e;
            color:#e7eaf0;
            border:1px solid #52657d;
            border-radius:6px;
            padding:0px;
            margin:0px;
        }
        QListWidget::item:selected { background:#354b68; }
        QScrollBar:horizontal {
            background:#1b2530;
            height:12px;
            margin:3px 8px 3px 8px;
            border-radius:6px;
        }
        QScrollBar::handle:horizontal {
            background:#526b84;
            min-width:36px;
            border-radius:5px;
        }
        QScrollBar::handle:horizontal:hover { background:#7298bc; }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            width:0px;
            background:transparent;
        }
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {
            background:transparent;
        }
    )");
    auto makeConsistPhotoPlaceholder = [] {
        QPixmap photo(627, 264);
        photo.fill(QColor("#202a35"));
        QPainter painter(&photo);
        painter.setRenderHint(QPainter::Antialiasing);
        QLinearGradient gradient(0, 0, 0, photo.height());
        gradient.setColorAt(0.0, QColor("#394b60"));
        gradient.setColorAt(1.0, QColor("#202a35"));
        painter.fillRect(photo.rect(), gradient);
        painter.setPen(QPen(QColor("#7892ad"), 3));
        painter.drawRoundedRect(QRect(42, 42, 543, 180), 24, 24);
        painter.setPen(QColor("#b8c9df"));
        QFont font = painter.font();
        font.setBold(true);
        font.setPointSize(45);
        painter.setFont(font);
        painter.drawText(photo.rect(), Qt::AlignCenter, "ФОТО\nПОДВИЖНОЙ ЕДИНИЦЫ");
        return QIcon(photo);
    };
    const QIcon consistPhotoPlaceholder = makeConsistPhotoPlaceholder();
    auto addConsistUnit = [consistStrip, consistPhotoPlaceholder, simulatorRoot, trainsPage](QVariantMap vehicle, int insertAfterRow = -1) {
        // IsOrientationForward=0 означает обратную ориентацию:
        // отражаем только изображение карточки по горизонтали, не меняя общую миниатюру в кэше.
        const bool mirrorThumbnail = vehicle.value("IsOrientationForward", "1").toString() == "0";
        auto setThumbnailPixmap = [](QLabel *label, const QPixmap &source) {
            if (!label || source.isNull()) return;
            // Карточка стала шире в 1,5 раза. Масштабируем исходную миниатюру
            // до заполнения широкого окна и симметрично обрезаем верх/низ.
            // Так вагон занимает большую часть карточки, а ось изображения
            // остаётся строго по центру.
            const QSize targetSize(627, 264);
            QPixmap filled = source.scaled(targetSize, Qt::KeepAspectRatioByExpanding,
                                           Qt::SmoothTransformation);
            const int cropX = qMax(0, (filled.width() - targetSize.width()) / 2);
            const int cropY = qMax(0, (filled.height() - targetSize.height()) / 2);
            QPixmap cropped = filled.copy(cropX, cropY, targetSize.width(), targetSize.height());
            const bool mirror = label->property("mirrorHorizontal").toBool();
            label->setText(QString());
            // Храним миниатюру в 3x-разрешении, но отображаем в прежнем
            // логическом размере 209x88 через devicePixelRatio.
            cropped.setDevicePixelRatio(3.0);
            label->setPixmap(mirror
                ? cropped.transformed(QTransform().scale(-1.0, 1.0), Qt::SmoothTransformation)
                : cropped);
            // Скрываем индикатор загрузки для этой конкретной карточки.
            // Это работает и для карточек, ожидающих общую миниатюру из pending.
            QWidget *container = label->parentWidget();
            while (container && !container->objectName().startsWith("thumbnailContainer"))
                container = container->parentWidget();
            if (container) {
                if (auto *overlay = container->findChild<QWidget*>("thumbnailLoadingOverlay"))
                    overlay->hide();
            }
        };
        const QString unitName = vehicle.value("ModuleConfig").toString();
        const QString configFolder = vehicle.value("ModuleConfigDir").toString();
        const int count = qMax(1, vehicle.value("Count", 1).toInt());
        vehicle["Count"] = 1;

        // Находим XML конфигурацию и путь основной GLTF-модели так же,
        // как это делается для большого 3D-просмотра выбранной единицы.
        const QString vehiclesDirectory = QDir(simulatorRoot).filePath("cfg/vehicles");
        QString configPath = QDir(vehiclesDirectory).filePath(
            QDir(configFolder).filePath(unitName + ".xml"));
        if (!QFileInfo::exists(configPath)) {
            QDirIterator it(vehiclesDirectory, {unitName + ".xml"}, QDir::Files,
                            QDirIterator::Subdirectories);
            while (it.hasNext()) {
                const QString candidate = it.next();
                if (configFolder.isEmpty() || QFileInfo(candidate).dir().dirName() == configFolder) {
                    configPath = candidate;
                    break;
                }
            }
        }

        const QString modelsRoot = QDir(simulatorRoot).filePath("data/models");
        const QString ktxPath = QDir(simulatorRoot).filePath("bin/ktx.exe");
        const QString thumbnailKey = persistentThumbnailCachePath(
            simulatorRoot, unitName, configPath, modelsRoot, ktxPath);

        for (int i = 0; i < count; ++i) {
            auto *item = new QListWidgetItem;
            item->setSizeHint(QSize(231, 148));
            item->setToolTip(QString("%1\\nПорожний: %2\\nОбратная ориентация: %3\\nНа башмаках: %4")
                .arg(unitName)
                .arg(vehicle.value("PayloadCoeff", "1").toString() == "0" ? "да" : "нет")
                .arg(vehicle.value("IsOrientationForward", "1").toString() == "0" ? "да" : "нет")
                .arg(vehicle.value("IsBrakeShoes", "0").toString() == "1" ? "да" : "нет"));
            item->setData(Qt::UserRole, vehicle);
            // Новую единицу вставляем сразу после выбранной карточки.
            // При отсутствии выделения сохраняем прежнее поведение — в конец состава.
            const int insertRow = insertAfterRow >= 0
                ? qBound(0, insertAfterRow + 1, consistStrip->count())
                : consistStrip->count();
            consistStrip->insertItem(insertRow, item);

            auto *card = new QWidget;
            card->setFixedSize(231, 148);
            card->setAttribute(Qt::WA_TranslucentBackground, true);
            auto *cardLayout = new QVBoxLayout(card);
            // Оставляем заметный нижний резерв, чтобы подпись располагалась
            // выше нижней границы плитки даже при плотной ленте.
            cardLayout->setContentsMargins(5, 2, 5, 24);
            cardLayout->setSpacing(0);
            cardLayout->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

            {
                // Карточки теперь берутся из cfg/launcher/cards напрямую.
                // Имя файла должно совпадать с именем XML-конфига подвижной единицы
                // (без расширения); поддерживаем распространённые форматы изображений.
                auto *thumbnailContainer = new QWidget(card);
                thumbnailContainer->setObjectName("thumbnailContainer");
                thumbnailContainer->setFixedSize(209, 88);
                auto *thumbnailLayout = new QVBoxLayout(thumbnailContainer);
                thumbnailLayout->setContentsMargins(0, 0, 0, 0);
                thumbnailLayout->setSpacing(0);

                auto *thumbnailImage = new QLabel(thumbnailContainer);
                thumbnailImage->setFixedSize(209, 88);
                thumbnailImage->setAlignment(Qt::AlignCenter);
                thumbnailImage->setStyleSheet("background:transparent; border:0;");
                thumbnailImage->setProperty("mirrorHorizontal", mirrorThumbnail);

                const QString cardsDirectory = QDir(simulatorRoot).filePath(
                    QStringLiteral("cfg/launcher/cards"));
                const QStringList imageExtensions = {
                    QStringLiteral("png"), QStringLiteral("jpg"), QStringLiteral("jpeg"),
                    QStringLiteral("webp"), QStringLiteral("bmp"), QStringLiteral("gif")
                };
                QString cardImagePath;
                for (const QString &extension : imageExtensions) {
                    const QString candidate = QDir(cardsDirectory).filePath(
                        unitName + QLatin1Char('.') + extension);
                    if (QFileInfo::exists(candidate) && QFileInfo(candidate).isFile()) {
                        cardImagePath = candidate;
                        break;
                    }
                }

                QPixmap cardPixmap;
                if (!cardImagePath.isEmpty() && cardPixmap.load(cardImagePath)) {
                    // Храним/показываем изображение в 3x-разрешении при прежнем
                    // логическом размере области карточки 209x88.
                    const QSize targetSize(627, 264);
                    QPixmap filled = cardPixmap.scaled(targetSize,
                        Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
                    const int cropX = qMax(0, (filled.width() - targetSize.width()) / 2);
                    const int cropY = qMax(0, (filled.height() - targetSize.height()) / 2);
                    QPixmap cropped = filled.copy(cropX, cropY,
                        targetSize.width(), targetSize.height());
                    cropped.setDevicePixelRatio(3.0);
                    if (mirrorThumbnail)
                        cropped = cropped.transformed(QTransform().scale(-1.0, 1.0),
                                                      Qt::SmoothTransformation);
                    thumbnailImage->setPixmap(cropped);
                } else {
                    thumbnailImage->setText(QStringLiteral("Нет изображения подвижной единицы"));
                    thumbnailImage->setWordWrap(true);
                    thumbnailImage->setStyleSheet(
                        "color:#aebdce; background:transparent; border:0; font-size:11px;");
                }

                thumbnailLayout->addWidget(thumbnailImage);
                cardLayout->addWidget(thumbnailContainer, 0, Qt::AlignHCenter);
            }

            auto *nameLabel = new QLabel(card);
            nameLabel->setFixedWidth(209);
            nameLabel->setFixedHeight(24);
            nameLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            nameLabel->setWordWrap(false);
            nameLabel->setText(QFontMetrics(nameLabel->font()).elidedText(
                unitName, Qt::ElideMiddle, nameLabel->width() - 8));
            nameLabel->setToolTip(unitName);
            nameLabel->setStyleSheet("background:transparent; color:#e7eaf0; border:0; padding:0 2px;");
            cardLayout->addWidget(nameLabel, 0, Qt::AlignHCenter);
            consistStrip->setItemWidget(item, card);
        }
        consistStrip->updateCardWidths();
    };
    consistLayout->addWidget(consistStrip, 1);
    lowerTrains->addWidget(consistPanel, 76);

    auto [consistInfoPanel, consistInfoLayout] = makeTrainPanel("Информация о составе");
    auto *consistInfo = new QLabel("Тип состава: —\nКоличество единиц: 0\nОбщая длина: —\nОбщая масса: —");
    consistInfo->setWordWrap(true);
    consistInfo->setStyleSheet("QLabel { background:transparent; padding:8px; }");
    consistInfoLayout->addWidget(consistInfo, 1);
    lowerTrains->addWidget(consistInfoPanel, 24);
    // Компактная зона ленты: ограничиваем только контейнеры панели.
    // Размеры карточек и миниатюр подвижных единиц не меняем.
    consistPanel->setMaximumHeight(194);
    consistInfoPanel->setMaximumHeight(194);
    trainsRoot->addLayout(lowerTrains, 0);

    auto *trainActionsPanel = makePanel();
    auto *trainActions = new QHBoxLayout(trainActionsPanel);
    trainActions->setContentsMargins(10, 6, 10, 6);
    trainActions->setSpacing(12);
    trainActions->addStretch(1);
    auto *assembleTrainButton = new QPushButton("⛓  Собрать новый поезд");
    auto *editTrainButton = new QPushButton("✓  Сохранить изменения поезда");
    auto *renameTrainButton = new QPushButton("✎  Изменить параметры поезда");
    auto *deleteTrainButton = new QPushButton("▤  Удалить поезд");
    for (auto *button : {assembleTrainButton, editTrainButton, renameTrainButton, deleteTrainButton}) {
        button->setObjectName("scenarioActionButton");
        button->setStyleSheet(scenarioActionButtonStyle);
        button->setMinimumWidth(175);
        button->setMinimumHeight(36);
        button->setCursor(Qt::PointingHandCursor);
        trainActions->addWidget(button);
    }
    trainActions->addStretch(1);
    trainsRoot->addWidget(trainActionsPanel);

    // Каталог поездов читается из cfg/trains. Файлы симулятора не изменяются.
    const QString trainsDirectory = QDir(simulatorRoot).filePath("cfg/trains");
    QDir trainDir(trainsDirectory);
    const QStringList trainFiles = trainDir.entryList({"*.xml"}, QDir::Files, QDir::Name);
    for (const QString &fileName : trainFiles) {
        QFile file(trainDir.filePath(fileName));
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
        QXmlStreamReader xml(&file);
        QString title, description, currentElement;
        double chargingPressure = 0.5, initMainResPressure = 0.9;
        bool noAir = false;
        QVariantList consistBlocks;
        QVariantMap currentVehicle;
        bool inCommon = false, inVehicle = false;
        while (!xml.atEnd()) {
            xml.readNext();
            if (xml.isStartElement()) {
                currentElement = xml.name().toString();
                if (currentElement == "Common") inCommon = true;
                if (currentElement == "Vehicle") {
                    inVehicle = true; currentVehicle.clear();
                    currentVehicle["Count"] = 1;
                    currentVehicle["PayloadCoeff"] = "1";
                    currentVehicle["IsOrientationForward"] = "1";
                    currentVehicle["IsBrakeShoes"] = "0";
                }
            } else if (xml.isCharacters() && !xml.isWhitespace()) {
                const QString value = xml.text().toString().trimmed();
                if (inCommon && currentElement == "Title") title = value;
                else if (inCommon && currentElement == "Description") description = value;
                else if (inCommon && currentElement == "ChargingPressure") chargingPressure = value.toDouble();
                else if (inCommon && currentElement == "InitMainResPressure") initMainResPressure = value.toDouble();
                else if (inCommon && currentElement == "NoAir") noAir = (value == "1" || value.compare("true", Qt::CaseInsensitive) == 0);
                else if (inVehicle) currentVehicle[currentElement] = value;
            } else if (xml.isEndElement()) {
                const QString ended = xml.name().toString();
                if (ended == "Vehicle") {
                    if (!currentVehicle.value("ModuleConfig").toString().isEmpty()) {
                        currentVehicle["Count"] = qMax(1, currentVehicle.value("Count", 1).toInt());
                        consistBlocks << currentVehicle;
                    }
                    inVehicle = false;
                } else if (ended == "Common") inCommon = false;
                currentElement.clear();
            }
        }
        if (xml.hasError() || title.isEmpty()) continue;
        auto *item = new QListWidgetItem(title);
        QVariantMap data;
        data["name"] = title; data["description"] = description;
        data["chargingPressure"] = chargingPressure;
        data["initMainResPressure"] = initMainResPressure;
        data["noAir"] = noAir;
        data["sourceFile"] = trainDir.filePath(fileName);
        data["fileName"] = QFileInfo(fileName).completeBaseName();
        item->setData(Qt::UserRole, data);
        item->setData(Qt::UserRole + 1, consistBlocks);
        createdTrains->addItem(item);
    }
    if (createdTrains->count() == 0) {
        // При отсутствии конфигураций оставляем список пустым без служебной надписи.
    }

    // Каталог подвижных единиц читается из cfg/vehicles рекурсивно.
    // Название для отображения берётся из имени XML-конфига; файлы симулятора не изменяются.
    const QString vehiclesDirectory = QDir(simulatorRoot).filePath("cfg/vehicles");
    QDirIterator vehicleIt(vehiclesDirectory, {"*.xml"}, QDir::Files, QDirIterator::Subdirectories);
    while (vehicleIt.hasNext()) {
        const QString configPath = vehicleIt.next();
        // В каталог не попадают конфиги устройств, тормозов и прочих модулей.
        if (!isVehicleConfigFile(configPath)) continue;
        const QFileInfo configInfo(configPath);
        const QString configName = configInfo.completeBaseName();
        if (configName.isEmpty()) continue;
        auto *unitItem = new QListWidgetItem(configName);
        QVariantMap unitData;
        unitData["configPath"] = configPath;
        unitData["configName"] = configName;
        unitData["folder"] = configInfo.dir().dirName();
        unitItem->setData(Qt::UserRole, unitData);
        units->addItem(unitItem);
    }

    auto updateConsistInfo = [consistStrip, consistInfo, createdTrains, simulatorRoot] {
        auto *trainItem = createdTrains->currentItem();
        const QVariantMap trainData = trainItem ? trainItem->data(Qt::UserRole).toMap() : QVariantMap();
        const QString trainName = trainData.value("name", trainItem ? trainItem->text() : QString("—")).toString();
        const QString chargingPressure = trainItem
            ? QString::number(trainData.value("chargingPressure", 0.5).toDouble(), 'f', 2) : QString("—");
        const QString initialPressure = trainItem
            ? QString::number(trainData.value("initMainResPressure", 0.9).toDouble(), 'f', 2) : QString("—");
        const QString airPresence = trainItem
            ? (trainData.value("noAir", false).toBool() ? QString("Нет") : QString("Есть"))
            : QString("—");

        int totalUnits = 0;
        int totalAxes = 0;
        double totalLength = 0.0;
        double totalMassKg = 0.0;
        bool allSpecsFound = true;
        bool allAxisSpecsFound = true;
        const QString vehiclesDirectory = QDir(simulatorRoot).filePath("cfg/vehicles");

        for (int i = 0; i < consistStrip->count(); ++i) {
            const QVariantMap block = consistStrip->item(i)->data(Qt::UserRole).toMap();
            const int count = qMax(1, block.value("Count", 1).toInt());
            totalUnits += count;

            const QString configName = block.value("ModuleConfig").toString();
            const QString configFolder = block.value("ModuleConfigDir").toString();
            QString configPath = QDir(vehiclesDirectory).filePath(
                QDir(configFolder).filePath(configName + ".xml"));

            if (!QFileInfo::exists(configPath)) {
                QDirIterator it(vehiclesDirectory, {configName + ".xml"}, QDir::Files,
                                QDirIterator::Subdirectories);
                while (it.hasNext()) {
                    const QString candidate = it.next();
                    if (QFileInfo(candidate).dir().dirName() == configFolder) {
                        configPath = candidate;
                        break;
                    }
                }
            }

            QFile configFile(configPath);
            if (!configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                allSpecsFound = false;
                continue;
            }

            QXmlStreamReader xml(&configFile);
            double emptyMass = -1.0;
            double payloadMass = 0.0;
            double unitLength = -1.0;
            int unitAxes = -1;
            while (!xml.atEnd()) {
                xml.readNext();
                if (!xml.isStartElement()) continue;
                const QString tag = xml.name().toString();
                if (tag == QStringLiteral("EmptyMass"))
                    emptyMass = xml.readElementText().trimmed().toDouble();
                else if (tag == QStringLiteral("PayloadMass"))
                    payloadMass = xml.readElementText().trimmed().toDouble();
                else if (tag == QStringLiteral("Length"))
                    unitLength = xml.readElementText().trimmed().toDouble();
                else if (tag == QStringLiteral("NumAxis"))
                    unitAxes = xml.readElementText().trimmed().toInt();
            }

            if (xml.hasError() || emptyMass < 0.0 || unitLength < 0.0) {
                allSpecsFound = false;
                continue;
            }

            const bool isEmpty = block.value("PayloadCoeff", "1").toString() == "0";
            const double unitMass = emptyMass + (isEmpty ? 0.0 : payloadMass);
            totalLength += unitLength * count;
            totalMassKg += unitMass * count;
            if (unitAxes >= 0)
                totalAxes += unitAxes * count;
            else
                allAxisSpecsFound = false;
        }

        const QString axesText = allAxisSpecsFound
            ? QString::number(totalAxes)
            : QStringLiteral("нет данных");
        const QString lengthText = allSpecsFound
            ? QString::number(totalLength, 'f', 1) + QStringLiteral(" м")
            : QStringLiteral("нет данных");
        const QString massText = allSpecsFound
            ? QString::number(totalMassKg / 1000.0, 'f', 1) + QStringLiteral(" т")
            : QStringLiteral("нет данных");

        consistInfo->setText(
            QString("Имя поезда: %1\nКоличество подвижных единиц: %2\nКоличество осей: %3\nДлина поезда: %4\nМасса поезда: %5\nЗарядное давление: %6\nНачальное давление: %7\nНаличие воздуха: %8")
                .arg(trainName)
                .arg(totalUnits)
                .arg(axesText)
                .arg(lengthText)
                .arg(massText)
                .arg(chargingPressure)
                .arg(initialPressure)
                .arg(airPresence));
    };
    auto setConsistFromItem = [consistStrip, updateConsistInfo, addConsistUnit](QListWidgetItem *item) {
        if (!item) return;
        consistStrip->clear();
        consistStrip->updateCardWidths();
        const QVariantList savedBlocks = item->data(Qt::UserRole + 1).toList();
        for (const QVariant &block : savedBlocks) addConsistUnit(block.toMap());
        updateConsistInfo();
    };

    createdTrains->setCurrentRow(createdTrains->count() > 0 ? 0 : -1);
    units->setCurrentRow(units->count() > 0 ? 0 : -1);
    
    setUnitSpecs("—", "—", "—", "—", "—", "—");
    updateConsistInfo();

    auto updateUnitPreview = [unitPreview, unitPreviewStack, showUnitGallery,
                              unitDetailsTitle, setUnitSpecs, simulatorRoot](QListWidgetItem *item) {
        if (!item) return;
        const QVariantMap unitData = item->data(Qt::UserRole).toMap();
        const QString configName = unitData.value("configName", item->text()).toString();
        const QString configPath = unitData.value("configPath").toString();
        unitDetailsTitle->setText(configName);

        // Характеристики берём из конфига Vehicle, независимо от наличия 3D-модели.
        QString unitMass = "—";
        QString unitPayloadMass = "—";
        QString unitLength = "—";
        QString unitAxes = "—";
        QString unitCouplings = "—";
        QString unitWheelDiameter = "—";
        QFile vehicleConfigFile(configPath);
        if (vehicleConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QXmlStreamReader vehicleXml(&vehicleConfigFile);
            QString parsedMass;
            QString parsedPayloadMass;
            QString parsedLength;
            QString parsedAxes;
            QString parsedCouplings;
            QString parsedCouplingModule;
            QString parsedWheelDiameter;
            while (!vehicleXml.atEnd()) {
                vehicleXml.readNext();
                if (!vehicleXml.isStartElement()) continue;
                const QString tag = vehicleXml.name().toString();
                if (tag == QStringLiteral("EmptyMass") ||
                    tag == QStringLiteral("PayloadMass") ||
                    tag == QStringLiteral("Length") ||
                    tag == QStringLiteral("NumAxis") ||
                    tag == QStringLiteral("CouplingConfig") ||
                    tag == QStringLiteral("CouplingModule") ||
                    tag == QStringLiteral("WheelDiameter")) {
                    const QString value = vehicleXml.readElementText().trimmed();
                    if (tag == QStringLiteral("EmptyMass")) parsedMass = value;
                    else if (tag == QStringLiteral("PayloadMass")) parsedPayloadMass = value;
                    else if (tag == QStringLiteral("Length")) parsedLength = value;
                    else if (tag == QStringLiteral("NumAxis")) parsedAxes = value;
                    else if (tag == QStringLiteral("CouplingConfig")) parsedCouplings = value;
                    else if (tag == QStringLiteral("CouplingModule")) parsedCouplingModule = value;
                    else if (tag == QStringLiteral("WheelDiameter")) parsedWheelDiameter = value;
                }
            }
            if (!vehicleXml.hasError()) {
                bool ok = false;
                const double massKg = parsedMass.toDouble(&ok);
                if (ok) unitMass = QString::number(massKg / 1000.0, 'f', 1) + " т";
                const double payloadKg = parsedPayloadMass.toDouble(&ok);
                if (ok) unitPayloadMass = QString::number(payloadKg / 1000.0, 'f', 1) + " т";
                const double lengthMeters = parsedLength.toDouble(&ok);
                if (ok) unitLength = QString::number(lengthMeters, 'f', 1) + " м";
                const int axesCount = parsedAxes.toInt(&ok);
                if (ok) unitAxes = QString::number(axesCount);
                if (!parsedCouplingModule.isEmpty() && !parsedCouplings.isEmpty())
                    unitCouplings = parsedCouplingModule + " / " + parsedCouplings;
                else if (!parsedCouplingModule.isEmpty()) unitCouplings = parsedCouplingModule;
                else if (!parsedCouplings.isEmpty()) unitCouplings = parsedCouplings;
                const double wheelMeters = parsedWheelDiameter.toDouble(&ok);
                if (ok) unitWheelDiameter = QString::number(wheelMeters, 'f', 3) + " м";
            }
        }
        setUnitSpecs(unitMass, unitPayloadMass, unitLength,
                     unitAxes, unitCouplings, unitWheelDiameter);

        // Загружаем все активные блоки Model, кроме четырёх служебных исключений.
        // Смещения и повороты каждого элемента берутся из его XML-блока.
        const QString overviewConfigPath = QDir(simulatorRoot).filePath(
            "cfg/launcher/launcher_settings.xml");
        QString overviewMode = QStringLiteral("3d");
        QFile overviewConfigFile(overviewConfigPath);
        if (overviewConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            const QString overviewXml = QString::fromUtf8(overviewConfigFile.readAll());
            overviewMode = ConfigXml::readXmlSectionValue(
                overviewXml, "Launcher_settings", "UnitOverviewMode", "3d").trimmed().toLower();
        }

        if (overviewMode == QStringLiteral("gallery")) {
            showUnitGallery(QFileInfo(configPath).completeBaseName());
            unitPreviewStack->setCurrentIndex(1);
        } else {
            unitPreviewStack->setCurrentIndex(0);
            const QString modelsRoot = QDir(simulatorRoot).filePath("data/models");
            unitPreview->loadConfigSceneAsync(configPath, modelsRoot,
                QDir(simulatorRoot).filePath("bin/ktx.exe"));
        }
    };
    auto updateConsistUnitPreview = [updateUnitPreview, simulatorRoot, emptyLoadCheck,
                                     reverseOrientationCheck, brakeShoesCheck](QListWidgetItem *item) {
        if (!item) return;
        const QVariantMap block = item->data(Qt::UserRole).toMap();
        const QString configName = block.value("ModuleConfig").toString();
        const QString configFolder = block.value("ModuleConfigDir").toString();
        const QString vehiclesDirectory = QDir(simulatorRoot).filePath("cfg/vehicles");

        QString configPath = QDir(vehiclesDirectory).filePath(
            QDir(configFolder).filePath(configName + ".xml"));
        if (!QFileInfo::exists(configPath)) {
            // Резервный поиск учитывает конфиги, расположенные во вложенных каталогах.
            QDirIterator it(vehiclesDirectory, {configName + ".xml"}, QDir::Files,
                            QDirIterator::Subdirectories);
            while (it.hasNext()) {
                const QString candidate = it.next();
                if (QFileInfo(candidate).dir().dirName() == configFolder) {
                    configPath = candidate;
                    break;
                }
            }
        }

        QListWidgetItem previewItem(configName);
        QVariantMap previewData;
        previewData["configName"] = configName;
        previewData["configPath"] = configPath;
        previewItem.setData(Qt::UserRole, previewData);
        updateUnitPreview(&previewItem);

        const QSignalBlocker emptyBlocker(emptyLoadCheck);
        const QSignalBlocker orientationBlocker(reverseOrientationCheck);
        const QSignalBlocker shoesBlocker(brakeShoesCheck);
        emptyLoadCheck->setChecked(block.value("PayloadCoeff", "1").toString() == "0");
        reverseOrientationCheck->setChecked(block.value("IsOrientationForward", "1").toString() == "0");
        brakeShoesCheck->setChecked(block.value("IsBrakeShoes", "0").toString() == "1");
    };
    QObject::connect(consistStrip, &QListWidget::itemClicked, trainsPage,
        [updateConsistUnitPreview](QListWidgetItem *item) {
            if (item) updateConsistUnitPreview(item);
        });

    QObject::connect(units, &QListWidget::currentItemChanged, trainsPage, [updateUnitPreview](QListWidgetItem *current) { updateUnitPreview(current); });
    updateUnitPreview(units->currentItem());
    QObject::connect(unitSearch, &QLineEdit::textChanged, trainsPage, [units](const QString &text) {
        for (int i = 0; i < units->count(); ++i) units->item(i)->setHidden(!units->item(i)->text().contains(text, Qt::CaseInsensitive));
    });
    QObject::connect(createdTrainSearch, &QLineEdit::textChanged, trainsPage, [createdTrains](const QString &text) {
        for (int i = 0; i < createdTrains->count(); ++i) createdTrains->item(i)->setHidden(!createdTrains->item(i)->text().contains(text, Qt::CaseInsensitive));
    });
    auto *loadedTrain = new QListWidgetItem *(createdTrains->currentItem());
    auto *consistDirty = new bool(false);

    // Перечитывает каталоги симулятора и обновляет живые списки интерфейса
    // после установки/удаления ядра или дополнения без перезапуска приложения.
    auto refreshSimulatorContent = [simulatorRoot, createdTrains, units, routeSelector,
                                    createdTrainSearch, unitSearch, loadedTrain,
                                    consistStrip, consistInfo, updateConsistInfo,
                                    refreshScenarioTrainCombo]() {
        // Главная страница использует отдельный список поездов для свободной поездки.
        // Синхронизируем его с cfg/trains вместе с каталогом на вкладке «Поезда».
        refreshScenarioTrainCombo();
        const QString trainFilter = createdTrainSearch->text();
        const QString unitFilter = unitSearch->text();
        *loadedTrain = nullptr;
        consistStrip->clear();

        createdTrains->clear();
        const QString trainsDirectory = QDir(simulatorRoot).filePath("cfg/trains");
        QDir trainDir(trainsDirectory);
        const QStringList trainFiles = trainDir.entryList({"*.xml"}, QDir::Files, QDir::Name);
        for (const QString &fileName : trainFiles) {
            QFile file(trainDir.filePath(fileName));
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) continue;
            QXmlStreamReader xml(&file);
            QString title, description, currentElement;
            double chargingPressure = 0.5, initMainResPressure = 0.9;
            bool noAir = false, inCommon = false, inVehicle = false;
            QVariantList consistBlocks;
            QVariantMap currentVehicle;
            while (!xml.atEnd()) {
                xml.readNext();
                if (xml.isStartElement()) {
                    currentElement = xml.name().toString();
                    if (currentElement == "Common") inCommon = true;
                    if (currentElement == "Vehicle") {
                        inVehicle = true; currentVehicle.clear();
                        currentVehicle["Count"] = 1;
                        currentVehicle["PayloadCoeff"] = "1";
                        currentVehicle["IsOrientationForward"] = "1";
                        currentVehicle["IsBrakeShoes"] = "0";
                    }
                } else if (xml.isCharacters() && !xml.isWhitespace()) {
                    const QString value = xml.text().toString().trimmed();
                    if (inCommon && currentElement == "Title") title = value;
                    else if (inCommon && currentElement == "Description") description = value;
                    else if (inCommon && currentElement == "ChargingPressure") chargingPressure = value.toDouble();
                    else if (inCommon && currentElement == "InitMainResPressure") initMainResPressure = value.toDouble();
                    else if (inCommon && currentElement == "NoAir") noAir = (value == "1" || value.compare("true", Qt::CaseInsensitive) == 0);
                    else if (inVehicle) currentVehicle[currentElement] = value;
                } else if (xml.isEndElement()) {
                    const QString ended = xml.name().toString();
                    if (ended == "Vehicle") {
                        if (!currentVehicle.value("ModuleConfig").toString().isEmpty()) {
                            currentVehicle["Count"] = qMax(1, currentVehicle.value("Count", 1).toInt());
                            consistBlocks << currentVehicle;
                        }
                        inVehicle = false;
                    } else if (ended == "Common") inCommon = false;
                    currentElement.clear();
                }
            }
            if (xml.hasError() || title.isEmpty()) continue;
            auto *item = new QListWidgetItem(title);
            QVariantMap data;
            data["name"] = title; data["description"] = description;
            data["chargingPressure"] = chargingPressure;
            data["initMainResPressure"] = initMainResPressure;
            data["noAir"] = noAir;
            data["sourceFile"] = trainDir.filePath(fileName);
            data["fileName"] = QFileInfo(fileName).completeBaseName();
            item->setData(Qt::UserRole, data);
            item->setData(Qt::UserRole + 1, consistBlocks);
            createdTrains->addItem(item);
            item->setHidden(!item->text().contains(trainFilter, Qt::CaseInsensitive));
        }
        if (createdTrains->count() > 0) {
            createdTrains->setCurrentRow(0);
        }

        units->clear();
        const QString vehiclesDirectory = QDir(simulatorRoot).filePath("cfg/vehicles");
        QDirIterator vehicleIt(vehiclesDirectory, {"*.xml"}, QDir::Files, QDirIterator::Subdirectories);
        while (vehicleIt.hasNext()) {
            const QString configPath = vehicleIt.next();
            if (!isVehicleConfigFile(configPath)) continue;
            const QFileInfo info(configPath);
            const QString configName = info.completeBaseName();
            if (configName.isEmpty()) continue;
            auto *item = new QListWidgetItem(configName);
            QVariantMap data;
            data["configPath"] = configPath;
            data["configName"] = configName;
            data["folder"] = info.dir().dirName();
            item->setData(Qt::UserRole, data);
            item->setHidden(!configName.contains(unitFilter, Qt::CaseInsensitive));
            units->addItem(item);
        }
        if (units->count() > 0) units->setCurrentRow(0);

        // Обновляем каталог маршрутов; изменение индекса запускает штатную
        // перезагрузку сценариев и путевых точек через существующие сигналы.
        const QString previousRoute = routeSelector->currentData().toString();
        routeSelector->clear();
        routeSelector->addItem("Выберите маршрут...", QString());
        const QString routesDirectory = QDir(simulatorRoot).filePath("routes");
        const QFileInfoList routeDirs = QDir(routesDirectory).entryInfoList(
            QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name | QDir::IgnoreCase);
        for (const QFileInfo &route : routeDirs) {
            QString title = route.fileName();
            QString descriptionPath = QDir(route.absoluteFilePath()).filePath("description.xml");
            if (!QFileInfo::exists(descriptionPath)) descriptionPath = QDir(route.absoluteFilePath()).filePath("description");
            QFile description(descriptionPath);
            if (description.open(QIODevice::ReadOnly | QIODevice::Text)) {
                QXmlStreamReader xml(&description);
                bool inRoute = false;
                while (!xml.atEnd()) {
                    xml.readNext();
                    if (xml.isStartElement()) {
                        if (xml.name() == QStringLiteral("Route")) inRoute = true;
                        else if (inRoute && xml.name() == QStringLiteral("Title")) {
                            const QString value = xml.readElementText().trimmed();
                            if (!value.isEmpty()) title = value;
                        }
                    } else if (xml.isEndElement() && xml.name() == QStringLiteral("Route")) inRoute = false;
                }
            }
            routeSelector->addItem(title, route.absoluteFilePath());
        }
        routeSelector->setEnabled(!routeDirs.isEmpty());
        if (routeDirs.isEmpty()) routeSelector->setItemText(0, "В каталоге routes нет маршрутов");
        const int previousIndex = routeSelector->findData(previousRoute);
        routeSelector->setCurrentIndex(previousIndex >= 0 ? previousIndex : 0);
        if (createdTrains->currentItem() && createdTrains->currentItem()->flags().testFlag(Qt::ItemIsSelectable))
            updateConsistInfo();
        else
            consistInfo->setText("Выберите поезд для просмотра состава.");
    };
    QObject::connect(addUnitButton, &QPushButton::clicked, trainsPage,
        [units, consistStrip, consistDirty, addConsistUnit, emptyLoadCheck, reverseOrientationCheck, brakeShoesCheck, updateConsistInfo] {
            auto *selected = units->currentItem();
            if (!selected) { QMessageBox::information(nullptr, "Добавление единицы", "Выберите подвижную единицу в каталоге."); return; }
            const QVariantMap unitData = selected->data(Qt::UserRole).toMap();
            const QString configName = unitData.value("configName", selected->text()).toString();
            QVariantMap block;
            block["ModuleConfigDir"] = unitData.value("folder");
            block["ModuleConfig"] = configName;
            block["IsOrientationForward"] = reverseOrientationCheck->isChecked() ? "0" : "1";
            block["PayloadCoeff"] = emptyLoadCheck->isChecked() ? "0" : "1";
            block["Count"] = 1;
            block["IsBrakeShoes"] = brakeShoesCheck->isChecked() ? "1" : "0";
            const int selectedConsistRow = consistStrip->currentRow();
            addConsistUnit(block, selectedConsistRow);
            consistStrip->updateCardWidths();
            *consistDirty = true;
            updateConsistInfo();
        });
    QObject::connect(removeUnitButton, &QPushButton::clicked, trainsPage, [consistStrip, consistDirty, updateConsistInfo] {
        auto *selected = consistStrip->currentItem();
        if (!selected) { QMessageBox::information(nullptr, "Удаление единицы", "Выберите единицу в ленте состава."); return; }
        delete consistStrip->takeItem(consistStrip->row(selected));
        consistStrip->updateCardWidths();
        *consistDirty = true;
        updateConsistInfo();
    });
    auto showTrainDialog = [trainsPage](const QString &title, const QString &initialName,
                                        const QString &initialFileName, const QString &initialDescription,
                                        double initialChargingPressure, double initialInitMainResPressure,
                                        bool initialNoAir, QString *nameOut, QString *fileNameOut,
                                        QString *descriptionOut, double *chargingPressureOut,
                                        double *initMainResPressureOut, bool *noAirOut,
                                        const QString &acceptText) {
        QDialog dialog(trainsPage);
        dialog.setWindowTitle(title);
        dialog.setModal(true);
        dialog.setMinimumWidth(520);
        auto *layout = new QVBoxLayout(&dialog);
        layout->setContentsMargins(18, 16, 18, 16);
        layout->setSpacing(10);
        auto *form = new QFormLayout;
        form->setSpacing(8);
        auto *nameEdit = new QLineEdit(initialName);
        nameEdit->setPlaceholderText("Введите название поезда...");
        nameEdit->setMinimumHeight(36);
        auto *fileNameEdit = new QLineEdit(initialFileName);
        fileNameEdit->setPlaceholderText("Например: MyPassengerTrain");
        fileNameEdit->setMinimumHeight(36);
        auto *fileNameHint = new QLabel("Только английские буквы A–Z, цифры, дефис и подчёркивание. Без .xml");
        fileNameHint->setWordWrap(true);
        fileNameHint->setStyleSheet("color:#9eabb9; font-size:11px;");
        auto *descriptionEdit = new QTextEdit;
        descriptionEdit->setPlaceholderText("Введите описание поезда...");
        descriptionEdit->setPlainText(initialDescription);
        descriptionEdit->setFixedHeight(58);
        auto *chargingPressureEdit = new QDoubleSpinBox;
        chargingPressureEdit->setRange(0.0, 10.0);
        chargingPressureEdit->setDecimals(2);
        chargingPressureEdit->setSingleStep(0.05);
        chargingPressureEdit->setValue(initialChargingPressure);
        chargingPressureEdit->setMinimumHeight(34);
        auto *initMainResPressureEdit = new QDoubleSpinBox;
        initMainResPressureEdit->setRange(0.0, 10.0);
        initMainResPressureEdit->setDecimals(2);
        initMainResPressureEdit->setSingleStep(0.05);
        initMainResPressureEdit->setValue(initialInitMainResPressure);
        initMainResPressureEdit->setMinimumHeight(34);
        auto *noAirCheck = new GraphicsCheckBox("Поезд без воздуха");
        // Не задаём здесь фиксированные цвета: диалог должен наследовать
        // оформление текущей темы приложения (светлой или тёмной).
        noAirCheck->setCursor(Qt::PointingHandCursor);
        noAirCheck->setChecked(initialNoAir);
        form->addRow("Имя файла (латиница):", fileNameEdit);
        form->addRow("", fileNameHint);
        form->addRow("Название поезда:", nameEdit);
        form->addRow("Зарядное давление:", chargingPressureEdit);
        form->addRow("Начальное давление:", initMainResPressureEdit);
        form->addRow("", noAirCheck);
        form->addRow("Описание:", descriptionEdit);
        layout->addLayout(form);
        auto *buttons = new QHBoxLayout;
        buttons->addStretch();
        auto *accept = new QPushButton(acceptText);
        accept->setObjectName("primary");
        auto *cancel = new QPushButton("Отмена");
        buttons->addWidget(accept);
        buttons->addWidget(cancel);
        layout->addLayout(buttons);
        QObject::connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);
        QObject::connect(accept, &QPushButton::clicked, &dialog, [&dialog, nameEdit, fileNameEdit] {
            if (nameEdit->text().trimmed().isEmpty()) {
                QMessageBox::warning(&dialog, "Название не задано", "Введите название поезда.");
                return;
            }
            const QString fileName = fileNameEdit->text().trimmed();
            if (!isValidTrainFileName(fileName)) {
                QMessageBox::warning(&dialog, "Некорректное имя файла",
                    "Имя файла обязательно должно быть написано латинскими буквами.\n"
                    "Разрешены только A–Z, a–z, цифры, дефис и подчёркивание.\n"
                    "Расширение .xml добавляется автоматически.");
                fileNameEdit->setFocus();
                fileNameEdit->selectAll();
                return;
            }
            dialog.accept();
        });
        if (dialog.exec() != QDialog::Accepted) return false;
        *nameOut = nameEdit->text().trimmed();
        *fileNameOut = fileNameEdit->text().trimmed();
        *descriptionOut = descriptionEdit->toPlainText().trimmed();
        *chargingPressureOut = chargingPressureEdit->value();
        *initMainResPressureOut = initMainResPressureEdit->value();
        *noAirOut = noAirCheck->isChecked();
        return true;
    };

    QObject::connect(assembleTrainButton, &QPushButton::clicked, trainsPage,
        [trainsPage, showTrainDialog, createdTrains, consistStrip, updateConsistInfo, loadedTrain, consistDirty] {
            QString name, fileName, description;
            double chargingPressure = 0.5, initMainResPressure = 0.9;
            bool noAir = false;
            if (!showTrainDialog("Сборка нового поезда", "", "", "", 0.5, 0.9, false,
                                 &name, &fileName, &description, &chargingPressure,
                                 &initMainResPressure, &noAir, "Подготовить поезд")) return;

            // Создаём только временную запись в интерфейсе. XML появится
            // исключительно после нажатия «Сохранить изменения поезда».
            auto *item = new QListWidgetItem(name);
            QVariantMap data;
            data["name"] = name;
            data["fileName"] = fileName;
            data["sourceFile"] = QString();
            data["description"] = description;
            data["chargingPressure"] = chargingPressure;
            data["initMainResPressure"] = initMainResPressure;
            data["noAir"] = noAir;
            item->setData(Qt::UserRole, data);
            item->setData(Qt::UserRole + 1, QVariantList());
            createdTrains->addItem(item);
            *loadedTrain = item;
            *consistDirty = false;
            consistStrip->clear();
            consistStrip->updateCardWidths();
            createdTrains->setCurrentItem(item);
            updateConsistInfo();
        });

    QObject::connect(editTrainButton, &QPushButton::clicked, trainsPage,
        [trainsPage, createdTrains, consistStrip, consistDirty, loadedTrain, updateConsistInfo, trainsDirectory] {
            auto *selected = createdTrains->currentItem();
            if (!selected) {
                QMessageBox::information(trainsPage, "Сохранение состава", "Выберите поезд в списке.");
                return;
            }
            QVariantList blocks;
            for (int i = 0; i < consistStrip->count(); ++i)
                blocks << consistStrip->item(i)->data(Qt::UserRole);
            QVariantMap trainData = selected->data(Qt::UserRole).toMap();
            QString fileName = trainData.value("fileName").toString();
            if (!isValidTrainFileName(fileName)) {
                QMessageBox::warning(trainsPage, "Имя файла не задано",
                    "Откройте «Изменить имя поезда» и укажите имя XML-файла латиницей.");
                return;
            }
            const QString targetPath = QDir(trainsDirectory).filePath(fileName + ".xml");
            const QString oldPath = trainData.value("sourceFile").toString();
            if (QFileInfo::exists(targetPath) && QDir::cleanPath(QFileInfo(targetPath).absoluteFilePath()) != QDir::cleanPath(QFileInfo(oldPath).absoluteFilePath())) {
                QMessageBox::warning(trainsPage, "Файл уже существует",
                    QString("Невозможно сохранить поезд: %1.xml уже существует.").arg(fileName));
                return;
            }
            if (!QDir().mkpath(trainsDirectory)) {
                QMessageBox::critical(trainsPage, "Ошибка сохранения",
                    QString("Не удалось создать или открыть папку конфигураций:\n%1").arg(trainsDirectory));
                return;
            }
            QString error;
            if (!saveTrainConfig(targetPath, trainData.value("name", selected->text()).toString(),
                                 trainData.value("description").toString(),
                                 trainData.value("chargingPressure", 0.5).toDouble(),
                                 trainData.value("initMainResPressure", 0.9).toDouble(),
                                 trainData.value("noAir", false).toBool(), blocks, &error)) {
                QMessageBox::critical(trainsPage, "Ошибка сохранения", error);
                return;
            }
            if (!oldPath.isEmpty() && QDir::cleanPath(QFileInfo(oldPath).absoluteFilePath()) !=
                QDir::cleanPath(QFileInfo(targetPath).absoluteFilePath()) && QFileInfo::exists(oldPath)) {
                if (!QFile::remove(oldPath)) {
                    QMessageBox::warning(trainsPage, "Старый файл не удалён",
                        QString("Новая конфигурация сохранена, но старый файл остался:\n%1").arg(oldPath));
                }
            }
            trainData["sourceFile"] = targetPath;
            selected->setData(Qt::UserRole, trainData);
            selected->setData(Qt::UserRole + 1, blocks);
            *loadedTrain = selected;
            *consistDirty = false;
            updateConsistInfo();
            QMessageBox::information(trainsPage, "Сохранение состава",
                QString("Конфигурация поезда сохранена:\n%1").arg(targetPath));
        });

    QObject::connect(renameTrainButton, &QPushButton::clicked, trainsPage,
        [trainsPage, createdTrains, consistStrip, showTrainDialog, consistDirty,
         loadedTrain, updateConsistInfo, trainsDirectory] {
            auto *selected = createdTrains->currentItem();
            if (!selected) {
                QMessageBox::information(trainsPage, "Изменение поезда", "Выберите поезд в списке.");
                return;
            }
            const QVariantMap currentData = selected->data(Qt::UserRole).toMap();
            QString name, fileName, description;
            double chargingPressure = currentData.value("chargingPressure", 0.5).toDouble();
            double initMainResPressure = currentData.value("initMainResPressure", 0.9).toDouble();
            bool noAir = currentData.value("noAir", false).toBool();
            if (!showTrainDialog("Изменение имени и параметров поезда",
                                 currentData.value("name", selected->text()).toString(),
                                 currentData.value("fileName").toString(),
                                 currentData.value("description").toString(),
                                 chargingPressure, initMainResPressure, noAir,
                                 &name, &fileName, &description, &chargingPressure,
                                 &initMainResPressure, &noAir, "Применить"))
                return;

            if (!isValidTrainFileName(fileName)) {
                QMessageBox::warning(trainsPage, "Некорректное имя файла",
                    "Имя файла обязательно должно быть написано латинскими буквами.");
                return;
            }

            QVariantList blocks;
            for (int i = 0; i < consistStrip->count(); ++i)
                blocks << consistStrip->item(i)->data(Qt::UserRole);

            QVariantMap updatedData = currentData;
            updatedData["name"] = name;
            updatedData["fileName"] = fileName;
            updatedData["description"] = description;
            updatedData["chargingPressure"] = chargingPressure;
            updatedData["initMainResPressure"] = initMainResPressure;
            updatedData["noAir"] = noAir;

            const QString targetPath = QDir(trainsDirectory).filePath(fileName + ".xml");
            const QString oldPath = currentData.value("sourceFile").toString();
            const QString cleanTarget = QDir::cleanPath(QFileInfo(targetPath).absoluteFilePath());
            const QString cleanOld = oldPath.isEmpty() ? QString() :
                QDir::cleanPath(QFileInfo(oldPath).absoluteFilePath());
            if (QFileInfo::exists(targetPath) && cleanTarget != cleanOld) {
                QMessageBox::warning(trainsPage, "Файл уже существует",
                    QString("Невозможно применить изменения: файл %1.xml уже существует.").arg(fileName));
                return;
            }
            if (!QDir().mkpath(trainsDirectory)) {
                QMessageBox::critical(trainsPage, "Ошибка сохранения",
                    QString("Не удалось создать или открыть папку конфигураций:\n%1").arg(trainsDirectory));
                return;
            }

            QString error;
            if (!saveTrainConfig(targetPath, name, description, chargingPressure,
                                 initMainResPressure, noAir, blocks, &error)) {
                QMessageBox::critical(trainsPage, "Ошибка сохранения",
                    QString("Изменения не применены: не удалось сохранить XML-файл.\n\n%1").arg(error));
                return;
            }

            // Если изменилось имя XML-файла, удаляем старый файл только после
            // успешной записи нового.
            if (!oldPath.isEmpty() && cleanOld != cleanTarget && QFileInfo::exists(oldPath)) {
                if (!QFile::remove(oldPath)) {
                    QMessageBox::warning(trainsPage, "Старый файл не удалён",
                        QString("Новая конфигурация сохранена, но старый файл остался:\n%1").arg(oldPath));
                }
            }

            updatedData["sourceFile"] = targetPath;
            {
                const QSignalBlocker blockListSignals(createdTrains);
                selected->setData(Qt::UserRole, updatedData);
                selected->setText(name);
                selected->setData(Qt::UserRole + 1, blocks);
            }
            *loadedTrain = selected;
            *consistDirty = false;
            updateConsistInfo();
            QMessageBox::information(trainsPage, "Изменение поезда",
                QString("Изменения применены и сохранены:\n%1").arg(targetPath));
        });

    QObject::connect(deleteTrainButton, &QPushButton::clicked, trainsPage,
        [trainsPage, createdTrains, consistStrip, consistInfo, loadedTrain, consistDirty, trainsDirectory] {
            auto *selected = createdTrains->currentItem();
            // Если список пуст, в нём может находиться служебный
            // неактивный элемент «Конфигурации поездов пока не найдены».
            // Не принимаем его за выбранный поезд.
            if (!selected || !(selected->flags() & Qt::ItemIsSelectable)) {
                QMessageBox::information(trainsPage, "Удаление поезда", "Поезд не выбран.");
                return;
            }

            const QVariantMap trainData = selected->data(Qt::UserRole).toMap();
            const QString configPath = trainData.value("sourceFile").toString();
            QString confirmText = QString("Удалить поезд «%1»?").arg(selected->text());
            if (!configPath.isEmpty() && QFileInfo::exists(configPath))
                confirmText += QString("\\n\\nТакже будет удалён файл конфигурации:\\n%1").arg(configPath);

            if (QMessageBox::question(trainsPage, "Удаление поезда", confirmText,
                    QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
                return;

            // Удаляем XML только у уже сохранённого поезда. Для новой,
            // ещё не сохранённой заготовки sourceFile пустой.
            if (!configPath.isEmpty() && QFileInfo::exists(configPath)) {
                const QString configDir = QDir::cleanPath(QFileInfo(configPath).absolutePath());
                const QString expectedDir = QDir::cleanPath(QFileInfo(trainsDirectory).absoluteFilePath());
                if (configDir.compare(expectedDir, Qt::CaseInsensitive) != 0) {
                    QMessageBox::critical(trainsPage, "Удаление отменено",
                        QString("Файл конфигурации находится вне папки поездов и не будет удалён:\\n%1").arg(configPath));
                    return;
                }
                if (!QFile::remove(configPath)) {
                    QMessageBox::critical(trainsPage, "Ошибка удаления файла",
                        QString("Не удалось удалить конфигурацию поезда:\\n%1\\n\\nПоезд оставлен в списке.").arg(configPath));
                    return;
                }
            }

            const bool deletingLoadedTrain = (*loadedTrain == selected);
            if (deletingLoadedTrain) {
                *loadedTrain = nullptr;
                *consistDirty = false;
                consistStrip->clear();
                consistStrip->updateCardWidths();
            }
            delete createdTrains->takeItem(createdTrains->row(selected));
            if (createdTrains->count() == 0) {
                *loadedTrain = nullptr;
                *consistDirty = false;
                consistStrip->clear();
                consistStrip->updateCardWidths();
                consistInfo->setText("Тип состава: —\\nКоличество единиц: 0\\nОбщая длина: —\\nОбщая масса: —");
            }
        });

    QObject::connect(createdTrains, &QListWidget::currentItemChanged, trainsPage,
        [trainsPage, createdTrains, consistStrip, consistInfo, loadedTrain, consistDirty,
         updateConsistInfo, addConsistUnit, trainsDirectory]
        (QListWidgetItem *current, QListWidgetItem *) {
            if (!current || current == *loadedTrain) return;
            if (*consistDirty && *loadedTrain) {
                QListWidgetItem *previous = *loadedTrain;
                QMessageBox prompt(trainsPage);
                prompt.setWindowTitle("Несохранённые изменения");
                prompt.setText(QString("В поезде «%1» есть несохранённые изменения. Сохранить их перед переключением?")
                               .arg(previous->text()));
                prompt.setIcon(QMessageBox::Question);
                auto *saveButton = prompt.addButton("Сохранить", QMessageBox::AcceptRole);
                auto *discardButton = prompt.addButton("Оставить без изменений", QMessageBox::DestructiveRole);
                prompt.setDefaultButton(qobject_cast<QPushButton *>(saveButton));
                prompt.exec();

                if (prompt.clickedButton() == saveButton) {
                    QVariantList blocks;
                    for (int i = 0; i < consistStrip->count(); ++i)
                        blocks << consistStrip->item(i)->data(Qt::UserRole);

                    QVariantMap trainData = previous->data(Qt::UserRole).toMap();
                    const QString fileName = trainData.value("fileName").toString();
                    if (!isValidTrainFileName(fileName)) {
                        QMessageBox::warning(trainsPage, "Имя файла не задано",
                            "Невозможно сохранить поезд: укажите корректное имя XML-файла латиницей через «Изменить имя поезда».");
                        createdTrains->setCurrentItem(previous);
                        return;
                    }

                    const QString targetPath = QDir(trainsDirectory).filePath(fileName + ".xml");
                    const QString oldPath = trainData.value("sourceFile").toString();
                    const QString cleanTarget = QDir::cleanPath(QFileInfo(targetPath).absoluteFilePath());
                    const QString cleanOld = oldPath.isEmpty() ? QString() :
                        QDir::cleanPath(QFileInfo(oldPath).absoluteFilePath());
                    if (QFileInfo::exists(targetPath) && cleanTarget != cleanOld) {
                        QMessageBox::warning(trainsPage, "Файл уже существует",
                            QString("Невозможно сохранить поезд: %1.xml уже существует.").arg(fileName));
                        createdTrains->setCurrentItem(previous);
                        return;
                    }
                    if (!QDir().mkpath(trainsDirectory)) {
                        QMessageBox::critical(trainsPage, "Ошибка сохранения",
                            QString("Не удалось создать или открыть папку конфигураций:\n%1").arg(trainsDirectory));
                        createdTrains->setCurrentItem(previous);
                        return;
                    }

                    QString error;
                    if (!saveTrainConfig(targetPath,
                            trainData.value("name", previous->text()).toString(),
                            trainData.value("description").toString(),
                            trainData.value("chargingPressure", 0.5).toDouble(),
                            trainData.value("initMainResPressure", 0.9).toDouble(),
                            trainData.value("noAir", false).toBool(), blocks, &error)) {
                        QMessageBox::critical(trainsPage, "Ошибка сохранения",
                            QString("Не удалось сохранить поезд:\n%1").arg(error));
                        createdTrains->setCurrentItem(previous);
                        return;
                    }

                    // Старый файл удаляем только после успешной записи нового.
                    if (!oldPath.isEmpty() && cleanOld != cleanTarget && QFileInfo::exists(oldPath)) {
                        if (!QFile::remove(oldPath)) {
                            QMessageBox::warning(trainsPage, "Старый файл не удалён",
                                QString("Новая конфигурация сохранена, но старый файл остался:\n%1").arg(oldPath));
                        }
                    }
                    trainData["sourceFile"] = targetPath;
                    previous->setData(Qt::UserRole, trainData);
                    previous->setData(Qt::UserRole + 1, blocks);
                    *consistDirty = false;
                } else if (prompt.clickedButton() == discardButton) {
                    // Не сохраняем изменения: при загрузке следующего поезда
                    // берём последний подтверждённый снимок состава.
                } else {
                    // Закрытие окна эквивалентно отмене переключения.
                    createdTrains->setCurrentItem(previous);
                    return;
                }
            }
            consistStrip->clear();
            consistStrip->updateCardWidths();
            const QVariantList savedBlocks = current->data(Qt::UserRole + 1).toList();
            for (const QVariant &block : savedBlocks) addConsistUnit(block.toMap());
            *loadedTrain = current;
            *consistDirty = false;
            updateConsistInfo();
        });
    if (createdTrains->currentItem()) {
        const QVariantList initialBlocks = createdTrains->currentItem()->data(Qt::UserRole + 1).toList();
        for (const QVariant &block : initialBlocks) addConsistUnit(block.toMap());
        updateConsistInfo();
        *loadedTrain = createdTrains->currentItem();
    }

    

    // Страница дополнений оформлена в точности в стиле страницы «Скриншоты»:
    // та же градиентная заливка панели, контур и скругление.
    // Сохраняем отдельную страницу в прежней позиции, чтобы индексы меню не менялись.
    auto *addonsPage = new QWidget;
    addonsPage->setStyleSheet("QWidget { background:transparent; }");
    auto *addonsLayout = new QVBoxLayout(addonsPage);
    addonsLayout->setContentsMargins(4, 4, 4, 4);
    auto *addonsPanel = makePanel();
    addonsPanel->setObjectName("addonsPanel");
    addonsPanel->setFocusPolicy(Qt::NoFocus);
    addonsPanel->setAttribute(Qt::WA_StyledBackground, true);
    addonsPanel->setStyleSheet(R"(
        QFrame#addonsPanel,
        QFrame#addonsPanel:hover,
        QFrame#addonsPanel:focus,
        QFrame#addonsPanel:pressed {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #263241,stop:1 #202a36);
            border:1px solid #465c73;
            border-radius:9px;
            outline:0;
        }
    )");
    auto *addonsPanelLayout = new QVBoxLayout(addonsPanel);
    addonsPanelLayout->setContentsMargins(16, 14, 16, 16);
    addonsPanelLayout->addWidget(heading("Установленные дополнения"));
    auto *installedAddonsScroll = new QScrollArea;
    installedAddonsScroll->setWidgetResizable(true);
    installedAddonsScroll->setFrameShape(QFrame::NoFrame);
    installedAddonsScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    installedAddonsScroll->setStyleSheet("QScrollArea { background:transparent; border:0; }");
    installedAddonsScroll->viewport()->setStyleSheet("background:transparent; border:0;");
    auto *installedAddonsCards = new QWidget;
    installedAddonsCards->setStyleSheet("QWidget { background:transparent; border:0; }");
    auto *installedAddonsCardsLayout = new QVBoxLayout(installedAddonsCards);
    installedAddonsCardsLayout->setContentsMargins(2, 4, 6, 4);
    installedAddonsCardsLayout->setSpacing(10);
    installedAddonsCardsLayout->addStretch(1);
    installedAddonsScroll->setWidget(installedAddonsCards);
    addonsPanelLayout->addWidget(installedAddonsScroll, 1);
    addonsLayout->addWidget(addonsPanel, 1);
    

    // Раздел журналов: выбор типа журнала через раскрывающийся список.
    auto *journalPage = new QWidget;
    journalPage->setStyleSheet("QWidget { background:transparent; }");
    auto *journalLayout = new QVBoxLayout(journalPage);
    journalLayout->setContentsMargins(8, 8, 8, 8);
    journalLayout->setSpacing(12);

    auto *journalSelectorRow = new QHBoxLayout;
    auto *journalSelector = new JournalMenuButton;
    journalSelector->setText("Журналы логирования");
    journalSelector->setToolButtonStyle(Qt::ToolButtonTextOnly);
    journalSelector->setPopupMode(QToolButton::InstantPopup);
    journalSelector->setMinimumHeight(38);
    journalSelector->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    journalSelector->setStyleSheet("QToolButton { background:#343b46; border:1px solid #4b5563; border-radius:6px; padding:8px 30px 8px 13px; text-align:left; } QToolButton:hover { background:#414b59; border-color:#5b6675; } QToolButton:pressed { background:#3b4655; border-color:#5b6675; } QToolButton::menu-indicator { image:none; width:0px; }");
    auto *journalMenu = new QMenu(journalSelector);
    journalMenu->setStyleSheet(
        "QMenu { background:#343b46; color:#e7eaf0; border:1px solid #586779; "
        "border-radius:6px; padding:4px; } "
        "QMenu::item { background:transparent; padding:7px 12px; border-radius:4px; } "
        "QMenu::item:selected { background:#354b68; color:white; }");
    auto *journalDisplayLabel = new QLabel("Отображать");
    journalDisplayLabel->setAlignment(Qt::AlignVCenter | Qt::AlignRight);
    auto *journalDisplayFilter = new MainSettingsComboBox;
    journalDisplayFilter->setFixedWidth(250);
    journalDisplayFilter->addItem("Всю информацию", QString());
    journalDisplayFilter->addItem("Информационные сообщения", "I");
    journalDisplayFilter->addItem("Предупреждения", "W");
    journalDisplayFilter->addItem("Ошибки", "E");
    journalDisplayFilter->addItem("Критические ошибки", "C");
    journalDisplayFilter->setMinimumHeight(38);
    journalDisplayFilter->setMinimumWidth(250);

    auto *journalContent = new QPlainTextEdit;
    journalContent->setReadOnly(true);
    journalContent->setLineWrapMode(QPlainTextEdit::WidgetWidth);
    journalContent->setPlaceholderText("Содержимое TXT-файла выбранного журнала будет отображаться здесь.");
    journalContent->setPlainText("Содержимое TXT-файла выбранного журнала будет отображаться здесь.");
    journalContent->setStyleSheet(R"(
        QPlainTextEdit {
            background:#1f2329;
            color:#cbd5e1;
            border:1px solid #3a414c;
            border-radius:6px;
            padding:10px;
            selection-background-color:#354b68;
        }
        QPlainTextEdit:focus { border:1px solid #52657d; }
        QScrollBar:vertical { background:#252a31; width:10px; margin:2px; }
        QScrollBar::handle:vertical { background:#4b5665; border-radius:4px; min-height:24px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }
    )");
    journalSelector->setMenu(journalMenu);
    QString journalRawText;
    QString journalSelectedFilePath;
    const auto refreshJournalView = [journalContent, journalDisplayFilter, &journalRawText] {
        const QString prefix = journalDisplayFilter->currentData().toString();
        if (prefix.isEmpty()) {
            journalContent->setPlainText(journalRawText);
            return;
        }
        QStringList visibleLines;
        const QStringList lines = journalRawText.split(QRegularExpression("\\r?\\n"));
        for (const QString &line : lines) {
            if (line.startsWith(prefix))
                visibleLines.append(line);
        }
        journalContent->setPlainText(visibleLines.join("\n"));
    };
    const auto reloadSelectedJournal = [journalContent, &journalRawText, &journalSelectedFilePath, refreshJournalView] {
        if (journalSelectedFilePath.isEmpty())
            return;
        QFile logFile(journalSelectedFilePath);
        if (!logFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            journalRawText = "Не удалось обновить файл журнала: " + QFileInfo(journalSelectedFilePath).fileName()
                + "\n" + logFile.errorString();
            refreshJournalView();
            return;
        }
        QTextStream stream(&logFile);
        journalRawText = stream.readAll();
        refreshJournalView();
    };
    QObject::connect(journalDisplayFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     journalContent, [refreshJournalView](int) { refreshJournalView(); });
    QObject::connect(journalMenu, &QMenu::aboutToShow, journalSelector,
                     [journalMenu, journalSelector, journalContent, simulatorRoot, &journalRawText, &journalSelectedFilePath, refreshJournalView, reloadSelectedJournal] {
        journalMenu->clear();
        const QString logsDirectory = QDir(simulatorRoot).filePath("logs");
        QDir logsDir(logsDirectory);
        QFileInfoList logFiles = logsDir.entryInfoList(
            QDir::Files | QDir::Readable | QDir::NoDotAndDotDot, QDir::Name | QDir::IgnoreCase);
        // Файлы с '~' в имени являются временными/резервными и в списке журналов не показываются.
        for (auto it = logFiles.begin(); it != logFiles.end();) {
            if (it->fileName().contains('~'))
                it = logFiles.erase(it);
            else
                ++it;
        }

        if (logFiles.isEmpty()) {
            QAction *emptyAction = journalMenu->addAction(
                QDir(logsDirectory).exists() ? "В папке logs нет файлов" : "Папка logs не найдена");
            emptyAction->setEnabled(false);
        } else {
            for (const QFileInfo &logInfo : logFiles) {
                const QString filePath = logInfo.absoluteFilePath();
                const QString fileName = logInfo.fileName();
                journalMenu->addAction(fileName, journalSelector,
                    [journalSelector, fileName, filePath, &journalSelectedFilePath, reloadSelectedJournal] {
                        journalSelector->setText(fileName);
                        journalSelectedFilePath = filePath;
                        reloadSelectedJournal();
                    });
            }
        }
        // Подгоняем выпадающий список под фактическую ширину кнопки при каждом открытии.
        journalMenu->setFixedWidth(journalSelector->width());
    });
    journalSelectorRow->addWidget(journalSelector, 1);
    journalSelectorRow->addWidget(journalDisplayLabel);
    journalSelectorRow->addWidget(journalDisplayFilter);
    journalLayout->addLayout(journalSelectorRow);

    journalLayout->addWidget(journalContent, 1);

    workLayout->addWidget(sectionPages, 1);

    buildsLayout->addWidget(workspace, 1);
    pages->addWidget(buildsPage);

    // Страница мультиплеера
    auto *multiplayerPage = new QWidget;
    auto *multiplayerLayout = new QVBoxLayout(multiplayerPage);
    multiplayerLayout->setContentsMargins(4, 4, 4, 4);
    multiplayerLayout->setSpacing(14);

    auto *customPanel = makePanel();
    auto *customLayout = new QVBoxLayout(customPanel);
    customLayout->setContentsMargins(14, 12, 14, 14);
    auto *customHeader = new QHBoxLayout;
    customHeader->addWidget(heading("Доступные серверы"));
    customHeader->addStretch();
    auto *addServer = new QPushButton("＋ Добавить сервер");
    addServer->setObjectName("primary");
    auto *editServer = new QPushButton("Изменить сервер");
    editServer->setEnabled(false);
    auto *deleteServer = new QPushButton("Удалить сервер");
    deleteServer->setObjectName("danger");
    deleteServer->setEnabled(false);
    customHeader->addWidget(addServer);
    customHeader->addWidget(editServer);
    customHeader->addWidget(deleteServer);
    customLayout->addLayout(customHeader);

    auto *serverList = new QListWidget;
    serverList->setSelectionMode(QAbstractItemView::SingleSelection);
    // Список и строки используют фон акцентной панели без отдельной тёмной подложки.
    serverList->setStyleSheet(R"(
        QListWidget { background:transparent; border:0; outline:0; }
        QListWidget::item { background:transparent; border:0; padding:2px; }
        QListWidget::item:selected { background:rgba(115, 157, 205, 45); border-radius:5px; }
    )");
    auto *emptyServers = new QLabel("Доступные серверы не добавлены.");
    emptyServers->setAlignment(Qt::AlignCenter);
    emptyServers->setStyleSheet("background:transparent;");

    // Официальный сервер отображается в общем списке и требует авторизации.
    constexpr int officialServerRole = Qt::UserRole + 1;
    auto *officialItem = new QListWidgetItem;
    officialItem->setData(Qt::UserRole, QString("Официальный сервер RRS"));
    officialItem->setData(officialServerRole, true);
    officialItem->setSizeHint(QSize(0, 58));
    serverList->addItem(officialItem);

    auto *officialServerRow = new QWidget;
    officialServerRow->setAttribute(Qt::WA_StyledBackground, true);
    officialServerRow->setObjectName("serverEntryRow");
    officialServerRow->setStyleSheet(
        "QWidget#serverEntryRow { background:transparent; "
        "border:1px solid #52657d; border-radius:7px; } "
        "QWidget#serverEntryRow QLabel { background:transparent; border:0; }");
    auto *officialServerRowLayout = new QHBoxLayout(officialServerRow);
    officialServerRowLayout->setContentsMargins(10, 5, 10, 5);
    auto *officialInfoLayout = new QVBoxLayout;
    officialInfoLayout->setSpacing(2);
    auto *officialNameLabel = new QLabel("Официальный сервер RRS");
    officialNameLabel->setStyleSheet("font-weight:600;");
    auto *officialAddressLabel = new QLabel("Официальный сервер");
    officialAddressLabel->setObjectName("muted");
    officialInfoLayout->addWidget(officialNameLabel);
    officialInfoLayout->addWidget(officialAddressLabel);
    officialServerRowLayout->addLayout(officialInfoLayout, 1);
    auto *officialStatusLabel = new QLabel("Требуется авторизация");
    officialStatusLabel->setObjectName("muted");
    officialStatusLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    officialServerRowLayout->addWidget(officialStatusLabel);
    serverList->setItemWidget(officialItem, officialServerRow);
    officialItem->setHidden(!showOfficialServer);

    const QString savedServersPath = QDir(simulatorRoot).filePath("cfg/saved-servers.xml");
    auto appendSavedServerToList = [serverList](const SavedMultiplayerServer &server) {
        auto *item = new QListWidgetItem;
        item->setData(Qt::UserRole, server.name);
        item->setData(Qt::UserRole + 1, false);
        item->setData(Qt::UserRole + 2, server.host);
        item->setData(Qt::UserRole + 3, server.port);
        item->setSizeHint(QSize(0, 58)); serverList->addItem(item);
        auto *row = new QWidget; row->setAttribute(Qt::WA_StyledBackground, true);
        row->setObjectName("serverEntryRow");
        row->setStyleSheet("QWidget#serverEntryRow { background:transparent; border:1px solid #52657d; border-radius:7px; } QWidget#serverEntryRow QLabel { background:transparent; border:0; }");
        auto *layout = new QHBoxLayout(row); layout->setContentsMargins(10, 5, 10, 5);
        auto *info = new QVBoxLayout; info->setSpacing(2);
        auto *nameLabel = new QLabel(server.name); nameLabel->setStyleSheet("font-weight:600;");
        auto *addressLabel = new QLabel(QString("%1:%2").arg(server.host, server.port)); addressLabel->setObjectName("muted");
        info->addWidget(nameLabel); info->addWidget(addressLabel); layout->addLayout(info, 1);
        auto *status = new QLabel("Офлайн"); status->setObjectName("serverStatus"); status->setStyleSheet("color:#d9534f;"); status->setMinimumWidth(90); status->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        auto *ping = new QLabel("Ping: —"); ping->setObjectName("serverPing"); ping->setStyleSheet("color:#8b95a5;"); ping->setMinimumWidth(82); ping->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        layout->addWidget(status); layout->addWidget(ping); serverList->setItemWidget(item, row);
    };
    for (const auto &savedServer : loadSavedMultiplayerServers(savedServersPath)) appendSavedServerToList(savedServer);

    // Обновление доступности кнопок после завершения асинхронной проверки сервера.
    auto updateServersCallback = std::make_shared<std::function<void()>>();

    // Проверяем доступность игрового TCP-порта и измеряем время подключения.
    auto checkServerPings = [serverList, &window, updateServersCallback] {
        struct PingState {
            bool icmpFinished = false;
            bool tcpFinished = false;
            bool hasResult = false;
        };

        for (int i = 0; i < serverList->count(); ++i) {
            auto *item = serverList->item(i);
            if (item->data(Qt::UserRole + 1).toBool()) continue;
            QWidget *row = serverList->itemWidget(item);
            if (!row) continue;
            auto *status = row->findChild<QLabel *>("serverStatus");
            auto *ping = row->findChild<QLabel *>("serverPing");
            if (!status || !ping) continue;

            const QString host = item->data(Qt::UserRole + 2).toString();
            bool portOk = false;
            const quint16 port = item->data(Qt::UserRole + 3).toString().toUShort(&portOk);
            if (host.isEmpty()) {
                status->setText("Офлайн"); status->setStyleSheet("color:#d9534f;");
                ping->setText("Ping: —"); ping->setStyleSheet("color:#8b95a5;");
                continue;
            }

            status->setText("Офлайн"); status->setStyleSheet("color:#d9534f;");
            item->setData(Qt::UserRole + 4, false);
            if (*updateServersCallback) (*updateServersCallback)();
            // Не показываем промежуточное многоточие во время проверки.
            // До получения нового результата сохраняем последнее значение Ping;
            // при неудачной проверке finishIfNoResult установит прочерк.
            QPointer<QLabel> statusGuard(status), pingGuard(ping);
            QPointer<QWidget> rowGuard(row);
            // Номер поколения не позволяет запоздавшей проверке перезаписать
            // результат более новой проверки этого же сервера.
            const quint64 checkGeneration = row->property("pingCheckGeneration").toULongLong() + 1;
            row->setProperty("pingCheckGeneration", QVariant::fromValue<qulonglong>(checkGeneration));
            auto isCurrentCheck = [rowGuard, checkGeneration] {
                return rowGuard && rowGuard->property("pingCheckGeneration").toULongLong() == checkGeneration;
            };
            auto state = std::make_shared<PingState>();
            if (!portOk || port == 0) state->tcpFinished = true;

            auto finishIfNoResult = [state, pingGuard, isCurrentCheck] {
                if (isCurrentCheck() && state->icmpFinished && state->tcpFinished && !state->hasResult && pingGuard) {
                    pingGuard->setText("Ping: —");
                    pingGuard->setStyleSheet("color:#8b95a5;");
                }
            };

            // Ping показываем только при доступном игровом TCP-порту.
            // ICMP-проверка удалена: она могла показывать задержку узла,
            // даже когда игровой сервер остановлен.
            state->icmpFinished = true;
            if (!portOk || port == 0) {
                finishIfNoResult();
                continue;
            }

            auto *socket = new QTcpSocket(&window);
            auto tcpTimer = std::make_shared<QElapsedTimer>();
            tcpTimer->start();
            QObject::connect(socket, &QTcpSocket::connected, &window,
                [socket, statusGuard, pingGuard, tcpTimer, state, finishIfNoResult, isCurrentCheck, item, updateServersCallback] {
                    const qint64 elapsedMs = tcpTimer->elapsed();
                    if (isCurrentCheck() && statusGuard) {
                        item->setData(Qt::UserRole + 4, true);
                        statusGuard->setText("Онлайн");
                        statusGuard->setStyleSheet("color:#35b56a; font-weight:600;");
                        if (*updateServersCallback) (*updateServersCallback)();
                    }
                    // Успешное TCP-подключение само по себе является измерением задержки.
                    // Не подавляем его флагом ICMP: даже если ICMP-ответ был получен,
                    // TCP-результат должен гарантированно обновить видимый Ping при Online.
                    state->hasResult = true;
                    if (isCurrentCheck() && pingGuard) {
                        pingGuard->setText(QString("Ping: %1 мс").arg(elapsedMs));
                        pingGuard->setStyleSheet("color:#35b56a; font-weight:600;");
                    }
                    state->tcpFinished = true;
                    finishIfNoResult();
                    socket->disconnectFromHost();
                    socket->deleteLater();
                });
            QObject::connect(socket, &QTcpSocket::errorOccurred, &window,
                [socket, state, finishIfNoResult, item, updateServersCallback](QAbstractSocket::SocketError) {
                    item->setData(Qt::UserRole + 4, false);
                    if (*updateServersCallback) (*updateServersCallback)();
                    state->tcpFinished = true;
                    finishIfNoResult();
                    socket->deleteLater();
                });
            socket->connectToHost(host, port);
            QTimer::singleShot(3000, socket, [socket, state, finishIfNoResult, item, updateServersCallback] {
                if (socket->state() == QAbstractSocket::ConnectingState) {
                    item->setData(Qt::UserRole + 4, false);
                    if (*updateServersCallback) (*updateServersCallback)();
                    socket->abort();
                    state->tcpFinished = true;
                    finishIfNoResult();
                    socket->deleteLater();
                }
            });
        }
    };

    customLayout->addWidget(serverList, 1);
    customLayout->addWidget(emptyServers, 1);

    multiplayerLayout->addWidget(customPanel, 1);

    // Действия с выбранным пользовательским сервером вынесены
    // за пределы панели «Пользовательские серверы».
    auto *serverActions = new QHBoxLayout;
    serverActions->setSpacing(8);
    auto *viewerButton = new QPushButton("▶ Запустить Viewer");
    auto *routeMapButton = new QPushButton("⌖ Запустить карту маршрута");
    viewerButton->setEnabled(false);
    routeMapButton->setEnabled(false);
    serverActions->addWidget(viewerButton, 1);
    serverActions->addWidget(routeMapButton, 1);
    multiplayerLayout->addLayout(serverActions);

    auto *multiplayerViewerProcess = new QProcess(&window);
    auto *multiplayerRouteMapProcess = new QProcess(&window);

    // Реальная авторизация будет подключена вместе с сервисом учётных записей.
    // Пока официальный сервер остаётся недоступен, а пользовательские работают как прежде.
    auto updateServers = [serverList, emptyServers, editServer, deleteServer,
                          viewerButton, routeMapButton,
                          multiplayerViewerProcess, multiplayerRouteMapProcess] {
        const bool hasItems = serverList->count() > 0;
        const int selectedRow = serverList->currentRow();
        const bool hasSelection = selectedRow >= 0;
        const bool isOfficial = hasSelection &&
            serverList->item(selectedRow)->data(Qt::UserRole + 1).toBool();
        const bool isAuthenticated = false;
        const bool selectedServerOnline = hasSelection && !isOfficial &&
            serverList->item(selectedRow)->data(Qt::UserRole + 4).toBool();
        const bool canConnect = hasSelection && (isOfficial ? isAuthenticated : selectedServerOnline);
        serverList->setVisible(hasItems);
        emptyServers->setVisible(!hasItems);
        editServer->setEnabled(hasSelection && !isOfficial);
        deleteServer->setEnabled(hasSelection && !isOfficial);
        viewerButton->setEnabled(canConnect &&
            multiplayerViewerProcess->state() == QProcess::NotRunning);
        routeMapButton->setEnabled(canConnect &&
            multiplayerRouteMapProcess->state() == QProcess::NotRunning);
    };
    *updateServersCallback = updateServers;

    QObject::connect(serverList, &QListWidget::currentRowChanged, &window,
                     [updateServers](int) { updateServers(); });

    const QString multiplayerBinDirectory = QDir(simulatorRoot).filePath("bin");
    QObject::connect(multiplayerViewerProcess, &QProcess::stateChanged, &window,
        [updateServers](QProcess::ProcessState) { updateServers(); });
    QObject::connect(multiplayerRouteMapProcess, &QProcess::stateChanged, &window,
        [updateServers](QProcess::ProcessState) { updateServers(); });
    QObject::connect(multiplayerViewerProcess,
        QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), &window,
        [updateServers](int, QProcess::ExitStatus) { updateServers(); });
    QObject::connect(multiplayerRouteMapProcess,
        QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), &window,
        [updateServers](int, QProcess::ExitStatus) { updateServers(); });

    auto launchMultiplayerCompanion = [&window, serverList, multiplayerBinDirectory](
            QProcess *process, const QString &executableName, const QString &displayName) {
        const int row = serverList->currentRow();
        if (row < 0) return;
        auto *item = serverList->currentItem();
        if (item->data(Qt::UserRole + 1).toBool() || !item->data(Qt::UserRole + 4).toBool()) return;
        if (process->state() != QProcess::NotRunning) {
            QMessageBox::information(&window, displayName, displayName + " уже запущен.");
            return;
        }
        const QString executable = QDir(multiplayerBinDirectory).filePath(executableName);
        if (!QFileInfo::exists(executable)) {
            QMessageBox::warning(&window, "Запуск приложения",
                QString("Не найден файл %1:\n%2").arg(executableName, executable));
            return;
        }
        const QString host = item->data(Qt::UserRole + 2).toString();
        const QString port = item->data(Qt::UserRole + 3).toString();
        process->setWorkingDirectory(multiplayerBinDirectory);
        process->setProgram(executable);
        process->setArguments({"--host-address", host, "--port", port});
        process->start();
        if (!process->waitForStarted(3000)) {
            QMessageBox::warning(&window, "Запуск приложения",
                QString("Не удалось запустить %1:\n%2").arg(displayName, process->errorString()));
        }
    };
    QObject::connect(viewerButton, &QPushButton::clicked, &window,
        [launchMultiplayerCompanion, multiplayerViewerProcess] {
            launchMultiplayerCompanion(multiplayerViewerProcess, "viewer.exe", "Viewer");
        });
    QObject::connect(routeMapButton, &QPushButton::clicked, &window,
        [launchMultiplayerCompanion, multiplayerRouteMapProcess] {
            launchMultiplayerCompanion(multiplayerRouteMapProcess, "route-map.exe", "Карта маршрута");
        });

    QObject::connect(addServer, &QPushButton::clicked, &window, [&window, serverList, updateServers, appendSavedServerToList, savedServersPath, checkServerPings] {
        QDialog dialog(&window);
        dialog.setWindowTitle("Добавить пользовательский сервер");
        dialog.setMinimumWidth(390);
        auto *form = new QFormLayout(&dialog);
        auto *name = new QLineEdit;
        name->setPlaceholderText("Например, Сервер друзей");
        auto *address = new QLineEdit;
        address->setPlaceholderText("IP-адрес или доменное имя");
        auto *port = new QLineEdit(QStringLiteral("1992"));
        port->setPlaceholderText(QStringLiteral("1–65535"));
        port->setValidator(new QIntValidator(1, 65535, port));
        port->setMaxLength(5);
        form->addRow("Название:", name);
        form->addRow("Адрес / IP:", address);
        form->addRow("Порт:", port);
        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
        buttons->button(QDialogButtonBox::Save)->setText(QStringLiteral("Сохранить"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));
        form->addRow(buttons);
        QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, [&dialog, name, address, port] {
            bool portOk = false;
            const int portValue = port->text().toInt(&portOk);
            if (name->text().trimmed().isEmpty() || address->text().trimmed().isEmpty() ||
                !portOk || portValue < 1 || portValue > 65535) {
                QMessageBox::warning(&dialog, "Не заполнены данные", "Укажите название, адрес сервера и корректный порт (1–65535).");
                return;
            }
            dialog.accept();
        });
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        if (dialog.exec() != QDialog::Accepted) return;
        SavedMultiplayerServer newServer{name->text().trimmed(), address->text().trimmed(), port->text().trimmed()};
        auto servers = loadSavedMultiplayerServers(savedServersPath);
        servers.append(newServer);
        if (!saveMultiplayerServers(savedServersPath, servers)) {
            QMessageBox::critical(&window, "Ошибка сохранения", QString("Не удалось сохранить список серверов в %1").arg(savedServersPath));
            return;
        }
        appendSavedServerToList(newServer);
        checkServerPings();
        serverList->setCurrentRow(serverList->count() - 1);
        updateServers();
    });

    QObject::connect(editServer, &QPushButton::clicked, &window,
        [&window, serverList, updateServers, savedServersPath, checkServerPings] {
        const int row = serverList->currentRow();
        if (row < 0 || serverList->item(row)->data(Qt::UserRole + 1).toBool()) return;
        auto *item = serverList->item(row);
        const QString originalName = item->data(Qt::UserRole).toString();
        QDialog dialog(&window);
        dialog.setWindowTitle("Изменить пользовательский сервер");
        dialog.setMinimumWidth(390);
        auto *form = new QFormLayout(&dialog);
        auto *name = new QLineEdit(originalName);
        auto *address = new QLineEdit(item->data(Qt::UserRole + 2).toString());
        auto *port = new QLineEdit(item->data(Qt::UserRole + 3).toString());
        port->setPlaceholderText(QStringLiteral("1–65535"));
        port->setValidator(new QIntValidator(1, 65535, port));
        port->setMaxLength(5);
        form->addRow("Название:", name);
        form->addRow("Адрес / IP:", address);
        form->addRow("Порт:", port);
        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
        buttons->button(QDialogButtonBox::Save)->setText(QStringLiteral("Сохранить"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));
        form->addRow(buttons);
        QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, [&dialog, name, address, port] {
            bool portOk = false;
            const int portValue = port->text().toInt(&portOk);
            if (name->text().trimmed().isEmpty() || address->text().trimmed().isEmpty() ||
                !portOk || portValue < 1 || portValue > 65535) {
                QMessageBox::warning(&dialog, "Не заполнены данные", "Укажите название, адрес сервера и корректный порт (1–65535).");
                return;
            }
            dialog.accept();
        });
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        if (dialog.exec() != QDialog::Accepted) return;

        SavedMultiplayerServer edited{name->text().trimmed(), address->text().trimmed(), port->text().trimmed()};
        QList<SavedMultiplayerServer> servers;
        for (int i = 0; i < serverList->count(); ++i) {
            auto *entry = serverList->item(i);
            if (entry->data(Qt::UserRole + 1).toBool()) continue;
            if (i == row) servers.append(edited);
            else servers.append({entry->data(Qt::UserRole).toString(),
                                 entry->data(Qt::UserRole + 2).toString(),
                                 entry->data(Qt::UserRole + 3).toString()});
        }
        if (!saveMultiplayerServers(savedServersPath, servers)) {
            QMessageBox::critical(&window, "Ошибка сохранения",
                QString("Не удалось сохранить список серверов в %1").arg(savedServersPath));
            return;
        }
        item->setData(Qt::UserRole, edited.name);
        item->setData(Qt::UserRole + 2, edited.host);
        item->setData(Qt::UserRole + 3, edited.port);
        item->setData(Qt::UserRole + 4, false);
        if (auto *rowWidget = serverList->itemWidget(item)) {
            const auto labels = rowWidget->findChildren<QLabel*>();
            if (labels.size() >= 2) {
                labels[0]->setText(edited.name);
                labels[1]->setText(QString("%1:%2").arg(edited.host, edited.port));
            }
            if (auto *status = rowWidget->findChild<QLabel*>("serverStatus")) status->setText("Проверка…");
            if (auto *ping = rowWidget->findChild<QLabel*>("serverPing")) ping->setText("Ping: —");
        }
        checkServerPings();
        updateServers();
    });

    QObject::connect(deleteServer, &QPushButton::clicked, &window, [&window, serverList, updateServers, savedServersPath] {
        const int row = serverList->currentRow();
        if (row < 0 || serverList->item(row)->data(Qt::UserRole + 1).toBool()) return;
        const QString serverName = serverList->item(row)->data(Qt::UserRole).toString();
        const auto answer = QMessageBox::warning(&window, "Удаление сервера",
            QString("Удалить сервер «%1» из списка?").arg(serverName),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (answer != QMessageBox::Yes) return;
        QList<SavedMultiplayerServer> remaining;
        for (int i = 0; i < serverList->count(); ++i) {
            auto *entry = serverList->item(i);
            if (i == row || entry->data(Qt::UserRole + 1).toBool()) continue;
            remaining.append({entry->data(Qt::UserRole).toString(), entry->data(Qt::UserRole + 2).toString(), entry->data(Qt::UserRole + 3).toString()});
        }
        if (!saveMultiplayerServers(savedServersPath, remaining)) {
            QMessageBox::critical(&window, "Ошибка сохранения", QString("Не удалось обновить список серверов в %1").arg(savedServersPath));
            return;
        }
        delete serverList->takeItem(row);
        if (serverList->count() > 0)
            serverList->setCurrentRow(qMin(row, serverList->count() - 1));
        updateServers();
    });
    updateServers();
    auto *serverPingTimer = new QTimer(&window);
    serverPingTimer->setInterval(5000);
    QObject::connect(serverPingTimer, &QTimer::timeout, &window, [pages, multiplayerPage, checkServerPings] {
        if (pages->currentWidget() == multiplayerPage) checkServerPings();
    });
    QObject::connect(pages, &QStackedWidget::currentChanged, &window,
        [pages, multiplayerPage, serverPingTimer, checkServerPings](int) {
            if (pages->currentWidget() == multiplayerPage) {
                checkServerPings();
                if (!serverPingTimer->isActive()) serverPingTimer->start();
            } else serverPingTimer->stop();
        });
    pages->addWidget(multiplayerPage);
    checkServerPings();

    auto makeSectionPage = [](const QString &title, const QString &message) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(4, 4, 4, 4);
        auto *panel = makePanel();
        auto *panelLayout = new QVBoxLayout(panel);
        panelLayout->setContentsMargins(16, 14, 16, 16);
        panelLayout->addWidget(heading(title));
        auto *label = new QLabel(message);
        label->setAlignment(Qt::AlignCenter);
        label->setObjectName("muted");
        label->setWordWrap(true);
        panelLayout->addWidget(label, 1);
        layout->addWidget(panel, 1);
        return page;
    };

    // Галерея скриншотов: миниатюры загружаются из папки screenshots рядом с лаунчером.
    auto *screenshotsPage = new QWidget;
    auto *screenshotsLayout = new QVBoxLayout(screenshotsPage);
    screenshotsLayout->setContentsMargins(4, 4, 4, 4);
    auto *screenshotsPanel = makePanel();
    screenshotsPanel->setObjectName("screenshotsPanel");
    // После глобального repolish при «Применить» курсор может оставаться
    // над страницей скриншотов. Не допускаем отдельного hover/focus-контура
    // у всей панели: её рамка должна быть одинаковой во всех состояниях.
    screenshotsPanel->setFocusPolicy(Qt::NoFocus);
    screenshotsPanel->setAttribute(Qt::WA_StyledBackground, true);
    screenshotsPanel->setStyleSheet(R"(
        QFrame#screenshotsPanel,
        QFrame#screenshotsPanel:hover,
        QFrame#screenshotsPanel:focus,
        QFrame#screenshotsPanel:pressed {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #263241,stop:1 #202a36);
            border:1px solid #465c73;
            border-radius:9px;
            outline:0;
        }
    )");
    auto *screenshotsPanelLayout = new QVBoxLayout(screenshotsPanel);
    screenshotsPanelLayout->setContentsMargins(16, 14, 16, 16);
    // Заголовок и обновление находятся на одной линии, как в остальных разделах.
    auto *screenshotsToolbar = new QHBoxLayout;
    screenshotsToolbar->setContentsMargins(0, 0, 0, 0);
    screenshotsToolbar->setSpacing(10);
    screenshotsToolbar->setAlignment(Qt::AlignTop);
    auto *screenshotsHeading = heading("Скриншоты");
    screenshotsHeading->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    screenshotsToolbar->addWidget(screenshotsHeading, 0, Qt::AlignTop);
    screenshotsToolbar->addStretch(1);
    auto *refreshScreenshotsButton = new QPushButton("Обновить");
    screenshotsToolbar->addWidget(refreshScreenshotsButton, 0, Qt::AlignTop);
    screenshotsPanelLayout->addLayout(screenshotsToolbar);

    auto *screenshotsList = new QListWidget;
    screenshotsList->setViewMode(QListView::IconMode);
    screenshotsList->setFlow(QListView::LeftToRight);
    screenshotsList->setWrapping(true);
    screenshotsList->setResizeMode(QListView::Adjust);
    screenshotsList->setMovement(QListView::Static);
    screenshotsList->setIconSize(QSize(180, 120));
    screenshotsList->setGridSize(QSize(210, 165));
    screenshotsList->setSpacing(8);
    screenshotsList->setUniformItemSizes(true);
    screenshotsList->setSelectionMode(QAbstractItemView::SingleSelection);
    // QListWidget inherits the native QAbstractScrollArea focus frame. When the
    // global application stylesheet is repolished by Settings -> Apply, Qt may
    // redraw that frame around the entire gallery viewport. Disable the native
    // frame/focus and keep the gallery border entirely in our own stylesheet.
    screenshotsList->setObjectName("screenshotsList");
    screenshotsList->setFocusPolicy(Qt::NoFocus);
    screenshotsList->setFrameShape(QFrame::NoFrame);
    screenshotsList->setFrameShadow(QFrame::Plain);
    screenshotsList->setLineWidth(0);
    screenshotsList->setMidLineWidth(0);
    screenshotsList->viewport()->setAutoFillBackground(false);
    screenshotsList->viewport()->setStyleSheet("background:transparent; border:0; outline:0;");
    screenshotsList->setStyleSheet(R"(
        QListWidget#screenshotsList,
        QListWidget#screenshotsList:hover,
        QListWidget#screenshotsList:focus,
        QListWidget#screenshotsList:pressed {
            background:transparent;
            border:0;
            border-radius:0;
            padding:0;
            outline:0;
        }
        QListWidget#screenshotsList::item { background:#2b3949; border:1px solid #52657d; border-radius:7px; padding:6px; color:#edf3fa; }
        QListWidget#screenshotsList::item:selected { background:#315879; border:1px solid #65a9dc; }
        QListWidget#screenshotsList::item:hover { border:1px solid #79b9e8; }
    )");
    screenshotsPanelLayout->addWidget(screenshotsList, 1);
    screenshotsLayout->addWidget(screenshotsPanel, 1);

    auto screenshotsFiles = [simulatorRoot] {
        // Основное расположение — screenshots в выбранной корневой папке RRS.
        // Дополнительные варианты оставлены для разных способов установки Launcher.
        const QDir appDir(QCoreApplication::applicationDirPath());
        const QDir currentDir(QDir::currentPath());
        const QStringList candidates = {
            QDir(simulatorRoot).filePath("screenshots"),
            QDir(simulatorRoot).filePath("Screenshots"),
            QDir(simulatorRoot).filePath("bin/screenshots"),
            appDir.filePath("screenshots"),
            appDir.filePath("../screenshots"),
            appDir.filePath("../../screenshots"),
            currentDir.filePath("screenshots"),
            currentDir.filePath("../screenshots"),
            currentDir.filePath("../../screenshots")
        };
        QStringList supportedFiles;
        QSet<QString> seen;
        for (const QString &candidate : candidates) {
            const QDir dir(candidate);
            if (!dir.exists()) continue;
            const QFileInfoList entries = dir.entryInfoList(QDir::Files | QDir::Readable, QDir::Name | QDir::IgnoreCase);
            for (const QFileInfo &entry : entries) {
                const QString suffix = entry.suffix().toLower();
                if (suffix != "png" && suffix != "jpg" && suffix != "jpeg" &&
                    suffix != "bmp" && suffix != "webp" && suffix != "gif") continue;
                const QString absolutePath = entry.absoluteFilePath();
                if (seen.contains(absolutePath)) continue;
                seen.insert(absolutePath);
                supportedFiles.append(absolutePath);
            }
            // Приоритет у первого найденного каталога с изображениями.
            if (!supportedFiles.isEmpty()) break;
        }
        return supportedFiles;
    };
    auto refreshScreenshots = [screenshotsList, screenshotsFiles] {
        screenshotsList->clear();
        QStringList files = screenshotsFiles();
        std::sort(files.begin(), files.end(), [](const QString &a, const QString &b) {
            return QString::compare(QFileInfo(a).fileName(), QFileInfo(b).fileName(), Qt::CaseInsensitive) < 0;
        });
        for (const QString &imagePath : files) {
            const QFileInfo fileInfo(imagePath);
            QPixmap pixmap(imagePath);
            if (pixmap.isNull()) continue;
            auto *item = new QListWidgetItem(QIcon(pixmap.scaled(180, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation)),
                                             fileInfo.fileName());
            item->setData(Qt::UserRole, imagePath);
            item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            item->setToolTip(fileInfo.fileName());
            screenshotsList->addItem(item);
        }
    };
    QObject::connect(refreshScreenshotsButton, &QPushButton::clicked, &window, refreshScreenshots);
    QObject::connect(screenshotsList, &QListWidget::itemDoubleClicked, &window,
                     [&window, screenshotsList, screenshotsFiles](QListWidgetItem *item) {
        QStringList imagePaths = screenshotsFiles();
        const QString initialPath = item->data(Qt::UserRole).toString();
        if (initialPath.isEmpty() || imagePaths.isEmpty()) return;
        int currentIndex = imagePaths.indexOf(initialPath);
        if (currentIndex < 0) return;

        QDialog preview(&window);
        preview.setWindowTitle(QFileInfo(initialPath).fileName());
        preview.setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowSystemMenuHint
                               | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint
                               | Qt::WindowCloseButtonHint);
        preview.setSizeGripEnabled(true);
        preview.setMinimumSize(520, 360);
        preview.resize(1000, 700);
        auto *previewLayout = new QVBoxLayout(&preview);
        auto *galleryLayout = new QHBoxLayout;
        auto *previousButton = new QToolButton(&preview);
        previousButton->setText("‹");
        previousButton->setToolTip("Предыдущий скриншот");
        previousButton->setFixedWidth(42);
        auto *imageLabel = new ScaledScreenshotLabel(QPixmap(imagePaths.at(currentIndex)));
        auto *nextButton = new QToolButton(&preview);
        nextButton->setText("›");
        nextButton->setToolTip("Следующий скриншот");
        nextButton->setFixedWidth(42);
        galleryLayout->addWidget(previousButton);
        galleryLayout->addWidget(imageLabel, 1);
        galleryLayout->addWidget(nextButton);
        previewLayout->addLayout(galleryLayout, 1);
        auto *counterLabel = new QLabel(&preview);
        counterLabel->setAlignment(Qt::AlignCenter);
        previewLayout->addWidget(counterLabel);
        auto updateImage = [&]() {
            const QString path = imagePaths.at(currentIndex);
            QPixmap pixmap(path);
            if (!pixmap.isNull()) {
                imageLabel->setSourcePixmap(pixmap);
                preview.setWindowTitle(QFileInfo(path).fileName());
            }
            counterLabel->setText(QString("%1 / %2").arg(currentIndex + 1).arg(imagePaths.size()));
        };
        auto moveImage = [&](int delta) {
            currentIndex = (currentIndex + delta + imagePaths.size()) % imagePaths.size();
            updateImage();
        };
        imageLabel->setWheelHandler(moveImage);
        QObject::connect(previousButton, &QToolButton::clicked, &preview, [&]() { moveImage(-1); });
        QObject::connect(nextButton, &QToolButton::clicked, &preview, [&]() { moveImage(1); });
        auto *bottomLayout = new QHBoxLayout;
        bottomLayout->addStretch();
        auto *closeButton = new QPushButton("Закрыть");
        QObject::connect(closeButton, &QPushButton::clicked, &preview, &QDialog::accept);
        bottomLayout->addWidget(closeButton);
        previewLayout->addLayout(bottomLayout);
        updateImage();
        preview.exec();
    });
    refreshScreenshots();

    // Страница настроек: навигация слева, содержимое выбранного раздела справа.
    auto *settingsPage = new QWidget;
    settingsPage->setFocusPolicy(Qt::NoFocus);
    auto *settingsLayout = new QHBoxLayout(settingsPage);
    settingsLayout->setContentsMargins(4, 4, 4, 4);
    settingsLayout->setSpacing(12);

    auto *settingsNavPanel = makePanel();
    settingsNavPanel->setFixedWidth(205);
    auto *settingsNavLayout = new QVBoxLayout(settingsNavPanel);
    settingsNavLayout->setContentsMargins(8, 8, 8, 8);
    settingsNavLayout->setSpacing(8);
    settingsNavLayout->setAlignment(Qt::AlignTop);

    auto *settingsContentPanel = makePanel();
    settingsContentPanel->setObjectName("settingsContentPanel");
    // Контейнер настроек — только фон. Его рамка всегда остаётся штатной и
    // не должна меняться из-за фокуса дочерних элементов после сохранения.
    settingsContentPanel->setFocusPolicy(Qt::NoFocus);
    settingsContentPanel->setAttribute(Qt::WA_StyledBackground, true);
    // Правая рабочая область настроек не должна получать отдельную рамку
    // при фокусе или после применения параметров. Внешняя рамка страницы
    // остаётся у родительского контейнера; здесь оставляем только фон.
    // Правая панель оформлена в той же палитре, что и кнопки навигации настроек:
    // спокойный тёмно-синий фон, тонкая синевато-серая граница и скругление.
    settingsContentPanel->setStyleSheet(R"(
        QFrame#settingsContentPanel {
            background:#253342;
            color:#e7edf5;
            border:1px solid #52657d;
            border-radius:7px;
            outline:0;
        }
        QFrame#settingsContentPanel:hover,
        QFrame#settingsContentPanel:focus,
        QFrame#settingsContentPanel:pressed {
            background:#253342;
            border:1px solid #52657d;
            border-radius:7px;
            outline:0;
        }
    )");
    auto *settingsContentLayout = new QVBoxLayout(settingsContentPanel);
    settingsContentLayout->setContentsMargins(16, 14, 16, 16);

    auto *settingsStack = new QStackedWidget;
    settingsStack->setFrameShape(QFrame::NoFrame);
    settingsStack->setFocusPolicy(Qt::NoFocus);
    settingsStack->setStyleSheet("QStackedWidget, QStackedWidget:focus { background:transparent; border:0; outline:0; }");
    std::function<void()> resetCurrentSettings;
    std::function<void()> applyCurrentSettings;
    std::function<bool()> graphicsHasUnsavedChanges = [] { return false; };
    std::function<bool()> saveGraphicsSettings = [] { return true; };
    std::function<void()> reloadGraphicsSettings = [] {};
    QList<std::function<void()>> resetActions;
    QList<std::function<void()>> applyActions;
    QComboBox *interfaceLanguageCombo = nullptr;
    QComboBox *unitOverviewCombo = nullptr;
    QVBoxLayout *videoBodyLayout = nullptr;
    const QString launcherConfigPath = QDir(simulatorRoot).filePath("cfg/launcher/launcher_settings.xml");
    const QStringList settingsNames = {"Основное", "Язык", "Внешний вид", "Видео", "Графика", "Интерфейс", "Сеть"};
    const QList<QStyle::StandardPixmap> settingsIcons = {
        QStyle::SP_ComputerIcon,
        QStyle::SP_FileDialogInfoView,
        QStyle::SP_FileDialogContentsView,
        QStyle::SP_ComputerIcon,
        QStyle::SP_DesktopIcon,
        QStyle::SP_FileDialogDetailedView,
        QStyle::SP_DriveNetIcon
    };
    const QStringList settingsDescriptions = {
        "Основные параметры лаунчера.",
        "Выбор языка интерфейса.",
        "Настройки оформления и темы лаунчера.",
        "Настройки видеоустройств и параметров окна.",
        "Параметры графики, отображения и освещения.",
        "Настройки отображения и подсказок профиля пути.",
        "Параметры сетевого подключения."
    };
    auto *settingsButtonGroup = new QButtonGroup(settingsPage);
    settingsButtonGroup->setExclusive(true);
    QGroupBox *lightingGroupForGraphicsPage = nullptr;
    QVBoxLayout *graphicsBodyLayoutForLighting = nullptr;
    for (int i = 0; i < settingsNames.size(); ++i) {
        auto *nav = new QPushButton(settingsNames[i]);
        nav->setIcon(makeSettingsIcon(i));
        nav->setIconSize(QSize(18, 18));
        nav->setLayoutDirection(Qt::LeftToRight);
        // Отдельный стиль и objectName для боковой навигации настроек.
        // Применяем его сразу при создании: нельзя ждать смены темы/нажатия
        // «Применить», иначе глобальный QPushButton стиль показывает все
        // кнопки как обычные градиентные кнопки.
        nav->setObjectName("settingsNavButton");
        nav->setCheckable(true);
        nav->setAutoExclusive(false); // эксклюзивность контролирует QButtonGroup
        nav->setStyleSheet(R"(
            QPushButton#settingsNavButton {
                background:transparent;
                color:#eaf2fb;
                border:1px solid transparent;
                border-radius:7px;
                padding:9px 15px;
                min-height:18px;
                text-align:left;
                font-weight:600;
            }
            QPushButton#settingsNavButton:hover {
                background:#2b3b4e;
                border:1px solid #4b6680;
                color:#ffffff;
            }
            QPushButton#settingsNavButton:pressed {
                background:#24496b;
                border:1px solid #6aa8d9;
                color:#ffffff;
            }
            QPushButton#settingsNavButton:checked {
                background:#294c6b;
                border:1px solid #5aa3dc;
                color:#ffffff;
            }
        )");
        nav->setCursor(Qt::PointingHandCursor);
        nav->setMinimumHeight(42);
        nav->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        settingsButtonGroup->addButton(nav, i);
        settingsNavLayout->addWidget(nav, 0, Qt::AlignTop);

        QWidget *section = nullptr;
        if (i == 0) {
            // Основные параметры запуска оформлены в том же стиле, что и панели графики/сети.
            auto *mainSettingsPage = new QWidget;
            mainSettingsPage->setObjectName("mainSettingsPage");
            mainSettingsPage->setStyleSheet(R"(
                QWidget#mainSettingsPage { background:transparent; border:0; }
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
                QCheckBox { background:transparent; color:#e7edf5; spacing:8px; }
                QCheckBox::indicator { width:16px; height:16px; border:1px solid #718ba5; border-radius:4px; background:#202c39; }
                QCheckBox::indicator:checked { background:#202c39; border:1px solid #75baf0; }
                QCheckBox::indicator:unchecked:hover { border:1px solid #9bcdf4; background:#30465c; }
            )");

            auto *mainSettingsLayout = new QVBoxLayout(mainSettingsPage);
            mainSettingsLayout->setContentsMargins(2, 2, 8, 2);
            mainSettingsLayout->setSpacing(18);

            auto *launchParameters = new QGroupBox("Параметры запуска");
            launchParameters->setObjectName("launchParametersPanel");
            launchParameters->setAttribute(Qt::WA_StyledBackground, true);
            launchParameters->setAutoFillBackground(true);
            auto *launchParametersLayout = new QVBoxLayout(launchParameters);
            launchParametersLayout->setContentsMargins(8, 10, 8, 8);
            launchParametersLayout->setSpacing(12);

            auto *autoStartViewer = new GraphicsCheckBox("Автоматический запуск вьювера");
            auto *autoStartRouteMap = new GraphicsCheckBox("Автоматический запуск карты маршрута");
            autoStartViewer->setObjectName("autoStartViewerSetting");
            autoStartRouteMap->setObjectName("autoStartRouteMapSetting");
            const QString launcherXmlPath = QDir(simulatorRoot).filePath("cfg/launcher/launcher_settings.xml");
            QFile launcherConfigFile(launcherXmlPath);
            QString launcherConfigXml;
            if (launcherConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                launcherConfigXml = QString::fromUtf8(launcherConfigFile.readAll());
                launcherConfigFile.close();
            } else {
                // При запуске лаунчера отсутствие launcher_settings.xml допустимо:
                // используем значения по умолчанию и не показываем предупреждение.
                // Файл будет создан при сохранении настроек.
            }
            const QString autoViewerValue = ConfigXml::readXmlSectionValue(launcherConfigXml, "Launcher_settings", "AutoStartViewer", "1");
            const QString autoRouteMapValue = ConfigXml::readXmlSectionValue(launcherConfigXml, "Launcher_settings", "AutoStartRouteMap", "1");
            autoStartViewer->setChecked(autoViewerValue == "1");
            autoStartRouteMap->setChecked(autoRouteMapValue == "1");
            launchParametersLayout->addWidget(autoStartViewer);
            launchParametersLayout->addWidget(autoStartRouteMap);
            mainSettingsLayout->addWidget(launchParameters);
            mainSettingsLayout->addStretch(1);

            resetCurrentSettings = [autoStartViewer, autoStartRouteMap] {
                autoStartViewer->setChecked(true);
                autoStartRouteMap->setChecked(true);
            };
            applyCurrentSettings = [autoStartViewer, autoStartRouteMap, launcherXmlPath, mainSettingsPage] {
                QHash<QString, QString> values;
                values.insert("AutoStartViewer", autoStartViewer->isChecked() ? "1" : "0");
                values.insert("AutoStartRouteMap", autoStartRouteMap->isChecked() ? "1" : "0");
                QString error;
                if (!ConfigXml::writeLauncherSettings(launcherXmlPath, values, &error))
                    QMessageBox::warning(mainSettingsPage, "Настройки Launcher", error);
            };
            section = mainSettingsPage;
        } else if (i == 1) {
            auto *languagePage = new QWidget;
            languagePage->setObjectName("languagePage");
            languagePage->setStyleSheet(R"(
                QWidget#languagePage { background:transparent; border:0; }
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
                QLabel { background:transparent; color:#e7edf5; border:0; }
                QComboBox { background:#202c39; color:#e7edf5; border:1px solid #4b6279; border-radius:5px; padding:5px 8px; }
                QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:0; background:transparent; border-top-right-radius:5px; border-bottom-right-radius:5px; }
                QComboBox::drop-down:hover { background:transparent; }
                \n                QDateEdit { padding:5px 34px 5px 8px; }\n                QDateEdit::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:0; background:transparent; }\n                QDateEdit::down-arrow { image:none; width:0px; height:0px; }
                QComboBox::drop-down:hover { background:transparent; }
                
            )");

            auto *languageLayout = new QVBoxLayout(languagePage);
            languageLayout->setContentsMargins(2, 2, 8, 2);
            languageLayout->setSpacing(18);

            auto *languageGroup = new QGroupBox("Язык лаунчера");
            languageGroup->setObjectName("languagePanel");
            languageGroup->setAttribute(Qt::WA_StyledBackground, true);
            languageGroup->setAutoFillBackground(true);
            auto *languageGroupLayout = new QVBoxLayout(languageGroup);
            languageGroupLayout->setContentsMargins(8, 10, 8, 8);
            languageGroupLayout->setSpacing(10);
            auto *languageRow = new QHBoxLayout;
            languageRow->setSpacing(14);
            auto *languageLabel = new QLabel("Язык интерфейса");
            languageLabel->setAutoFillBackground(false);
            languageLabel->setAttribute(Qt::WA_StyledBackground, false);
            languageLabel->setStyleSheet("background:transparent; color:#e7edf5; border:0; padding:0;");
            auto *languageCombo = new MainSettingsComboBox;
            interfaceLanguageCombo = languageCombo;
            languageCombo->addItems({"Русский", "English"});
            languageCombo->setFixedWidth(500);
            languageCombo->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
            languageCombo->setMinimumHeight(34);
            {
                QFile languageConfigFile(launcherConfigPath);
                QString languageXml;
                if (languageConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    languageXml = QString::fromUtf8(languageConfigFile.readAll());
                    languageConfigFile.close();
                }
                const QString languageCode = ConfigXml::readXmlSectionValue(languageXml, "Launcher_settings", "InterfaceLanguage", "ru");
                languageCombo->setCurrentIndex(languageCode.compare("en", Qt::CaseInsensitive) == 0 ? 1 : 0);
            }
            languageRow->addWidget(languageLabel);
            languageRow->addWidget(languageCombo, 1);
            languageGroupLayout->addLayout(languageRow);
            languageLayout->addWidget(languageGroup);
            languageLayout->addStretch(1);
            resetCurrentSettings = [languageCombo] { languageCombo->setCurrentIndex(0); };
            applyCurrentSettings = [languageCombo, launcherConfigPath, languagePage] {
                QHash<QString, QString> values;
                values.insert("InterfaceLanguage", languageCombo->currentIndex() == 1 ? "en" : "ru");
                QString error;
                if (!ConfigXml::writeLauncherSettings(launcherConfigPath, values, &error))
                    QMessageBox::warning(languagePage, "Launcher settings", error);
            };
            section = languagePage;
        } else if (i == 2) {
            // Раздел оформления лаунчера: панель-заготовка в общем стиле настроек.
            auto *appearancePage = new QWidget;
            appearancePage->setObjectName("appearancePage");
            appearancePage->setStyleSheet(R"(
                QWidget#appearancePage { background:transparent; border:0; }
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
                QLabel { background:transparent; color:#e7edf5; border:0; }
                QComboBox { background:#202c39; color:#e7edf5; border:1px solid #4b6279; border-radius:5px; padding:5px 8px; }
                QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:0; background:transparent; border-top-right-radius:5px; border-bottom-right-radius:5px; }
                QComboBox::drop-down:hover { background:transparent; }
                
                QComboBox::drop-down:hover { background:transparent; }
                
            )");

            auto *appearanceLayout = new QVBoxLayout(appearancePage);
            appearanceLayout->setContentsMargins(2, 2, 8, 2);
            appearanceLayout->setSpacing(18);

            auto *appearanceGroup = new QGroupBox("Оформление лаунчера");
            appearanceGroup->setObjectName("appearanceLauncherPanel");
            appearanceGroup->setAttribute(Qt::WA_StyledBackground, true);
            appearanceGroup->setAutoFillBackground(true);
            auto *appearanceGroupLayout = new QVBoxLayout(appearanceGroup);
            appearanceGroupLayout->setContentsMargins(8, 10, 8, 8);
            appearanceGroupLayout->setSpacing(10);

            auto addAppearanceComboRow = [appearanceGroupLayout](const QString &labelText, QComboBox *combo) {
                auto *row = new QHBoxLayout;
                row->setSpacing(14);
                auto *label = new QLabel(labelText);
                // Не допускаем заливку QLabel цветом Base/Window при смене темы.
                // Подписи должны оставаться прозрачными на фоне родительской плашки.
                label->setAutoFillBackground(false);
                label->setAttribute(Qt::WA_StyledBackground, false);
                label->setStyleSheet("background:transparent; color:#e7edf5; border:0; padding:0;");
                row->addWidget(label);
                row->addWidget(combo, 1);
                appearanceGroupLayout->addLayout(row);
            };

            auto *themeCombo = new MainSettingsComboBox;
            themeCombo->addItems({"Тёмная", "Светлая", "Системная", "Midnight Express", "Russian Railway Corporate"});
            QString themeConfigXml;
            QFile themeConfigFile(launcherConfigPath);
            if (themeConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                themeConfigXml = QString::fromUtf8(themeConfigFile.readAll());
                themeConfigFile.close();
            }
            const QString savedTheme = ConfigXml::readXmlSectionValue(themeConfigXml, "Launcher_settings", "DesignTheme", "dark").trimmed().toLower();
            int savedThemeIndex = 0;
            if (savedTheme == "light") savedThemeIndex = 1;
            else if (savedTheme == "systemic" || savedTheme == "system") savedThemeIndex = 2;
            else if (savedTheme == "midnight" || savedTheme == "midnight-express") savedThemeIndex = 3;
            else if (savedTheme == "corporate" || savedTheme == "russian-railway-corporate") savedThemeIndex = 4;
            themeCombo->setCurrentIndex(savedThemeIndex);
            themeCombo->setFixedWidth(500);
            themeCombo->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
            themeCombo->setMinimumHeight(34);
            addAppearanceComboRow("Тема", themeCombo);



            appearanceLayout->addWidget(appearanceGroup);
            appearanceLayout->addStretch(1);

            resetCurrentSettings = [themeCombo, &unitOverviewCombo] {
                themeCombo->setCurrentIndex(0);
                if (unitOverviewCombo) unitOverviewCombo->setCurrentIndex(0);
            };
            // Оформление применяется при старте и при каждом нажатии «Применить».
            applyCurrentSettings = [themeCombo, &unitOverviewCombo, &window, &app, launcherConfigPath, appearancePage, journalContent] {
                static const QStringList themeCodes = {"dark", "light", "systemic", "midnight", "corporate"};
                const int themeIndex = qBound(0, themeCombo->currentIndex(), themeCodes.size() - 1);
                QHash<QString, QString> values;
                values.insert("DesignTheme", themeCodes.at(themeIndex));
                values.insert("UnitOverviewMode", (unitOverviewCombo && unitOverviewCombo->currentIndex() == 1)
                    ? "gallery" : "3d");
                QString error;
                if (!ConfigXml::writeLauncherSettings(launcherConfigPath, values, &error)) {
                    QMessageBox::warning(appearancePage, "Настройки Launcher", error);
                    return;
                }

                // Применяем выбранную тему при каждом нажатии «Применить».
                const bool systemLight = app.styleHints()->colorScheme() == Qt::ColorScheme::Light;
                const bool midnight = themeCombo->currentIndex() == 3;
                const bool corporate = themeCombo->currentIndex() == 4;
                const bool light = !midnight && !corporate && (themeCombo->currentIndex() == 1 ||
                    (themeCombo->currentIndex() == 2 && systemLight));
                const QList<QPair<QString, QString>> darkToLight = {
                    {"#1b222c","#f1f4f8"}, {"#18212b","#e8edf3"}, {"#1d2733","#f7f9fc"},
                    {"#253342","#ffffff"}, {"#52657d","#b8c1cc"},
                    {"#1f2329","#f7f9fc"}, {"#1f252d","#edf2f7"}, {"#202329","#f1f4f8"},
                    {"#20262e","#e9eef4"}, {"#202a36","#e8edf4"}, {"#202b38","#f7f9fc"},
                    {"#202c39","#ffffff"}, {"#252a31","#edf1f6"}, {"#252b34","#f4f6f9"},
                    {"#252c35","#f7f9fc"}, {"#253241","#ffffff"}, {"#263241","#ffffff"},
                    {"#263748","#f1f5f9"}, {"#243140","#f2f6fa"}, {"#222e3b","#f0f4f8"},
                    {"#28313b","#e8edf3"}, {"#292e36","#f5f7fa"}, {"#293746","#e9eef4"},
                    {"#2b3949","#ffffff"}, {"#2b3b4e","#e5edf5"}, {"#2d4054","#e1eaf3"},
                    {"#303640","#f7f9fc"}, {"#303d4e","#edf2f7"}, {"#30465c","#e3ebf4"},
                    {"#343b46","#ffffff"}, {"#343d49","#edf2f7"}, {"#35404d","#e3eaf2"},
                    {"#35465a","#e6edf5"}, {"#3a414c","#cbd5df"}, {"#394757","#cbd5df"},
                    {"#34485c","#d3dce6"}, {"#3b4655","#e1e8f0"}, {"#40536a","#d7e0e9"},
                    {"#40546a","#cbd5df"}, {"#414b59","#e3eaf2"}, {"#465363","#c3cfdb"},
                    {"#465c73","#b9c8d8"}, {"#4b5563","#aebdcd"}, {"#4b5665","#9eafc1"},
                    {"#4b6279","#aebfd0"}, {"#526071","#536477"}, {"#52657d","#9fb2c6"},
                    {"#526b84","#9fb4ca"}, {"#536174","#9fb1c5"}, {"#596779","#9aacc0"},
                    {"#667487","#66788d"}, {"#718ba5","#71869d"},
                    {"#e7edf5","#202833"}, {"#e7eaf0","#202833"}, {"#e4edf7","#202833"},
                    {"#dce6f2","#263647"}, {"#dce8f5","#263647"}, {"#cbd5e1","#34475a"},
                    {"#b8c9df","#40546a"}, {"#aebfd2","#52657a"}, {"#aab3c0","#526174"},
                    {"#9fb1c6","#5d6f83"}, {"#8fa4bc","#62768b"},
                    // Локальный стиль кнопок генератора свободной поездки.
                    {"#35465a","#e6edf5"}, {"#293746","#e9eef4"},
                    {"#eaf2fb","#202833"}, {"#3b536b","#dce6f2"},
                    {"#83b7e5","#8ca3bd"}, {"#24384c","#cbd5e1"},
                    {"#8292a3","#667487"}, {"#27313d","#edf2f7"},
                    {"#465565","#b8c1cc"}
                };
                const QList<QPair<QString, QString>> lightToDark = {
                    {"#f1f4f8","#1b222c"}, {"#e8edf3","#18212b"}, {"#f7f9fc","#1d2733"},
                    {"#ffffff","#253342"}, {"#b8c1cc","#52657d"},
                    {"#edf2f7","#1f252d"}, {"#f1f4f8","#202329"}, {"#e9eef4","#20262e"},
                    {"#e8edf4","#202a36"}, {"#ffffff","#202c39"}, {"#edf1f6","#252a31"},
                    {"#f4f6f9","#252b34"}, {"#ffffff","#2b3949"}, {"#f2f6fa","#243140"},
                    {"#f0f4f8","#222e3b"}, {"#e8edf3","#28313b"}, {"#f5f7fa","#292e36"},
                    {"#e9eef4","#293746"}, {"#e5edf5","#2b3b4e"}, {"#e1eaf3","#2d4054"},
                    {"#e3ebf4","#30465c"}, {"#ffffff","#343b46"}, {"#edf2f7","#343d49"},
                    {"#e3eaf2","#35404d"}, {"#e6edf5","#35465a"}, {"#cbd5df","#3a414c"},
                    {"#cbd5df","#465363"}, {"#d3dce6","#34485c"}, {"#e1e8f0","#3b4655"},
                    {"#d7e0e9","#40536a"}, {"#aebfd0","#4b6279"}, {"#9fb4ca","#526b84"},
                    {"#e7edf5","#e7edf5"}, {"#202833","#e7edf5"}, {"#263647","#dce6f2"},
                    {"#34475a","#cbd5e1"}, {"#40546a","#b8c9df"}, {"#526174","#aab3c0"},
                    {"#5d6f83","#9fb1c6"}, {"#62768b","#8fa4bc"},
                    // Обратные пары для восстановления тёмной темы.
                    {"#e6edf5","#35465a"}, {"#e9eef4","#293746"},
                    {"#202833","#eaf2fb"}, {"#dce6f2","#3b536b"},
                    {"#8ca3bd","#83b7e5"}, {"#cbd5e1","#24384c"},
                    {"#667487","#8292a3"}, {"#edf2f7","#27313d"},
                    {"#b8c1cc","#465565"}
                };
                const QList<QPair<QString, QString>> darkToMidnight = {
                    {"#1b222c","#191714"}, {"#18212b","#211d18"}, {"#1d2733","#252019"},
                    {"#253342","#30271d"}, {"#263241","#30271d"}, {"#202a36","#211d18"},
                    {"#202c39","#29231d"}, {"#2b3949","#393027"}, {"#2b3b4e","#3b3024"},
                    {"#2d4054","#403326"}, {"#30465c","#493a2a"}, {"#343b46","#393027"},
                    {"#35465a","#493a2a"}, {"#3b4655","#55432e"}, {"#465c73","#80613b"},
                    {"#4b6279","#80613b"}, {"#52657d","#927346"}, {"#526b84","#927346"},
                    {"#2878c7","#9b7138"}, {"#398bd9","#bd9658"}, {"#2166a8","#76552d"},
                    {"#3294df","#c5a15e"}, {"#e7edf5","#eee5d5"}, {"#e7eaf0","#eee5d5"},
                    {"#dce6f2","#e1d3b9"}, {"#cbd5e1","#c9bda8"}, {"#b8c9df","#bba98d"},
                    {"#9fb1c6","#a99576"}, {"#8fa4bc","#927e61"}
                };
                const QList<QPair<QString, QString>> darkToCorporate = {
                    {"#1b222c","#e8edf2"}, {"#18212b","#dfe5eb"}, {"#1d2733","#f4f6f8"},
                    {"#253342","#ffffff"}, {"#52657d","#b9c4cf"}, {"#1f2329","#f4f6f8"},
                    {"#1f252d","#e8edf2"}, {"#202329","#eef1f4"}, {"#20262e","#e4e9ee"},
                    {"#202a36","#e1e7ed"}, {"#202b38","#f4f6f8"}, {"#202c39","#ffffff"},
                    {"#252a31","#e8edf2"}, {"#252b34","#f0f3f6"}, {"#252c35","#f4f6f8"},
                    {"#253241","#ffffff"}, {"#263241","#ffffff"}, {"#263748","#edf1f5"},
                    {"#243140","#eef2f6"}, {"#222e3b","#e9eef3"}, {"#28313b","#e4e9ee"},
                    {"#292e36","#f0f3f6"}, {"#293746","#e4e9ee"}, {"#2b3949","#ffffff"},
                    {"#2b3b4e","#dce3e9"}, {"#2d4054","#d8e0e8"}, {"#303640","#f0f3f6"},
                    {"#303d4e","#e8edf2"}, {"#30465c","#dce4eb"}, {"#343b46","#ffffff"},
                    {"#343d49","#e8edf2"}, {"#35404d","#dce3e9"}, {"#35465a","#e0e7ed"},
                    {"#394757","#cbd4dd"}, {"#2878c7","#c51f2b"}, {"#398bd9","#e02b35"},
                    {"#2166a8","#a91822"}, {"#3294df","#d32630"}, {"#e7edf5","#17212b"},
                    {"#e7eaf0","#17212b"}, {"#dce6f2","#263544"}, {"#cbd5e1","#344656"},
                    {"#b8c9df","#46596a"}, {"#9fb1c6","#5d6e7d"}, {"#8fa4bc","#667887"}
                };
                auto recolor = [light, midnight, corporate, &darkToLight, &lightToDark, &darkToMidnight, &darkToCorporate](QString css) {
                    const auto &map = corporate ? darkToCorporate : (midnight ? darkToMidnight : (light ? darkToLight : lightToDark));
                    // Placeholders prevent one replacement from being transformed again
                    // by a later pair (important for shared palette values).
                    QStringList tokens;
                    for (int i = 0; i < map.size(); ++i) {
                        const QString token = QString("__RRS_THEME_COLOR_%1__").arg(i);
                        css.replace(map[i].first, token, Qt::CaseInsensitive);
                        tokens.append(token);
                    }
                    for (int i = 0; i < map.size(); ++i)
                        css.replace(tokens[i], map[i].second, Qt::CaseInsensitive);
                    return css;
                };
                // Всегда перекрашиваем исходные стили, а не результат предыдущего
                // переключения. Иначе при повторной смене темы фоновые цвета
                // QGroupBox/панелей теряются и остаются только рамки.
                const auto widgets = window.findChildren<QWidget*>();
                for (QWidget *widget : widgets) {
                    if (!widget->property("rrs_baseStyleSheetCaptured").toBool()) {
                        widget->setProperty("rrs_baseStyleSheet", widget->styleSheet());
                        widget->setProperty("rrs_baseStyleSheetCaptured", true);
                    }
                    const QString baseCss = widget->property("rrs_baseStyleSheet").toString();
                    if (!baseCss.isEmpty()) widget->setStyleSheet(recolor(baseCss));
                }
                static bool windowBaseCaptured = false;
                static QString windowBaseStyle;
                if (!windowBaseCaptured) {
                    windowBaseStyle = window.styleSheet();
                    windowBaseCaptured = true;
                }
                window.setStyleSheet(recolor(windowBaseStyle));
                // Глобальный стиль приложения также всегда строится из исходной версии.
                static bool appBaseCaptured = false;
                static QString appBaseStyle;
                if (!appBaseCaptured) {
                    appBaseStyle = app.styleSheet();
                    appBaseCaptured = true;
                }
                app.setStyleSheet(recolor(appBaseStyle));
                // Popup-списки QComboBox имеют отдельный viewport и собственную палитру.
                // Явно задаём палитру для выпадающих элементов в обеих темах,
                // чтобы текст и фон пунктов не сливались после переключения.
                QPalette comboPalette = app.palette();
                if (midnight) {
                    comboPalette.setColor(QPalette::Base, QColor("#29231d"));
                    comboPalette.setColor(QPalette::Text, QColor("#eee5d5"));
                    comboPalette.setColor(QPalette::ButtonText, QColor("#eee5d5"));
                    comboPalette.setColor(QPalette::Highlight, QColor("#927346"));
                    comboPalette.setColor(QPalette::HighlightedText, QColor("#191714"));
                } else if (corporate) {
                    comboPalette.setColor(QPalette::Base, QColor("#ffffff"));
                    comboPalette.setColor(QPalette::Text, QColor("#17212b"));
                    comboPalette.setColor(QPalette::ButtonText, QColor("#17212b"));
                    comboPalette.setColor(QPalette::Highlight, QColor("#c51f2b"));
                    comboPalette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
                } else if (light) {
                    comboPalette.setColor(QPalette::Base, QColor("#ffffff"));
                    comboPalette.setColor(QPalette::Text, QColor("#202833"));
                    comboPalette.setColor(QPalette::ButtonText, QColor("#202833"));
                    comboPalette.setColor(QPalette::Highlight, QColor("#354b68"));
                    comboPalette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
                } else {
                    comboPalette.setColor(QPalette::Base, QColor("#202c39"));
                    comboPalette.setColor(QPalette::Text, QColor("#e7edf5"));
                    comboPalette.setColor(QPalette::ButtonText, QColor("#e7edf5"));
                    comboPalette.setColor(QPalette::Highlight, QColor("#354b68"));
                    comboPalette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
                }
                const QString controlBorder = corporate ? QStringLiteral("#aeb9c4") : (midnight ? QStringLiteral("#80613b") : (light ? QStringLiteral("#b8c1cc") : QStringLiteral("#4b6279")));
                const QString controlBackground = corporate ? QStringLiteral("#ffffff") : (midnight ? QStringLiteral("#29231d") : (light ? QStringLiteral("#e7ebf0") : QStringLiteral("#202c39")));
                const QString controlText = corporate ? QStringLiteral("#17212b") : (midnight ? QStringLiteral("#eee5d5") : (light ? QStringLiteral("#202833") : QStringLiteral("#e7edf5")));
                // В «Графике» и «Сети» стрелка уже рисуется GraphicsComboBox.
                // Делаем область кнопки прозрачной, без серой подложки и разделителя,
                // как в эталонных списках раздела «Главное». MainSettingsComboBox
                // намеренно исключён ниже: его оформление не меняем.
                const QString comboStyle = QString(
                    "QComboBox { background:%1; color:%2; border:1px solid %3; border-radius:5px; padding:5px 8px; }"
                    "QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:0; background:transparent; }"
                    "QComboBox::drop-down:hover { background:transparent; }"
                    ""
                ).arg(controlBackground, controlText, controlBorder);
                const QString spinStyle = QString(
                    "QSpinBox { background:%1; color:%2; border:1px solid %3; border-radius:5px; padding:5px 34px 5px 8px; }"
                    "QSpinBox::up-button { subcontrol-origin:border; subcontrol-position:top right; width:30px; height:50%; margin:0; border:0; background:transparent; border-top-right-radius:5px; }"
                    "QSpinBox::down-button { subcontrol-origin:border; subcontrol-position:bottom right; width:30px; height:50%; margin:0; border:0; background:transparent; border-bottom-right-radius:5px; }"
                    "QSpinBox::up-button:hover, QSpinBox::down-button:hover, QSpinBox::up-button:pressed, QSpinBox::down-button:pressed { background:transparent; border:0; }"
                ).arg(controlBackground, controlText, controlBorder, controlBackground);
                const QString doubleSpinStyle = QString(
                    "QDoubleSpinBox { background:%1; color:%2; border:1px solid %3; border-radius:5px; padding:5px 34px 5px 8px; }"
                    "QDoubleSpinBox QLineEdit { background:%1; color:%2; border:0; padding:0 2px; }"
                    "QDoubleSpinBox::up-button { subcontrol-origin:border; subcontrol-position:top right; width:30px; height:50%; margin:0; border:0; background:transparent; }"
                    "QDoubleSpinBox::down-button { subcontrol-origin:border; subcontrol-position:bottom right; width:30px; height:50%; margin:0; border:0; background:transparent; }"
                    "QDoubleSpinBox::up-button:hover, QDoubleSpinBox::down-button:hover, QDoubleSpinBox::up-button:pressed, QDoubleSpinBox::down-button:pressed { background:transparent; border:0; }"
                ).arg(controlBackground, controlText, controlBorder);
                for (QComboBox *combo : window.findChildren<QComboBox*>()) {
                    // Настройки раздела «Главное» уже имеют нужную стрелку и стиль.
                    // Не трогаем их вообще; обновляем только остальные списки.
                    combo->setPalette(comboPalette);
                    if (!dynamic_cast<MainSettingsComboBox *>(combo))
                        combo->setStyleSheet(comboStyle);
                    if (combo->view()) combo->view()->setPalette(comboPalette);
                    combo->update();
                }
                for (QSpinBox *spin : window.findChildren<QSpinBox*>()) {
                    spin->setStyleSheet(spinStyle);
                    spin->update();
                }
                for (QDoubleSpinBox *spin : window.findChildren<QDoubleSpinBox*>()) {
                    spin->setPalette(comboPalette);
                    spin->setStyleSheet(doubleSpinStyle);
                    spin->update();
                }
                QPalette palette = app.palette();
                if (light || corporate) {
                    palette.setColor(QPalette::Window, QColor(corporate ? "#e8edf2" : "#f1f3f6"));
                    palette.setColor(QPalette::Base, QColor("#ffffff"));
                    palette.setColor(QPalette::AlternateBase, QColor("#e7ebf0"));
                    palette.setColor(QPalette::Text, QColor("#202833"));
                    palette.setColor(QPalette::WindowText, QColor("#202833"));
                    palette.setColor(QPalette::Button, QColor("#ffffff"));
                    palette.setColor(QPalette::ButtonText, QColor("#17212b"));
                    if (corporate) {
                        palette.setColor(QPalette::Highlight, QColor("#c51f2b"));
                        palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
                    }
                } else if (midnight) {
                    palette.setColor(QPalette::Window, QColor("#17191f"));
                    palette.setColor(QPalette::Base, QColor("#202229"));
                    palette.setColor(QPalette::AlternateBase, QColor("#292b33"));
                    palette.setColor(QPalette::Text, QColor("#eee8dc"));
                    palette.setColor(QPalette::WindowText, QColor("#eee8dc"));
                    palette.setColor(QPalette::Button, QColor("#303039"));
                    palette.setColor(QPalette::ButtonText, QColor("#f0dfb8"));
                    palette.setColor(QPalette::Highlight, QColor("#a9874d"));
                    palette.setColor(QPalette::HighlightedText, QColor("#17191f"));
                } else {
                    palette.setColor(QPalette::Window, QColor("#202329"));
                    palette.setColor(QPalette::Base, QColor("#202c39"));
                    palette.setColor(QPalette::AlternateBase, QColor("#2b3949"));
                    palette.setColor(QPalette::Text, QColor("#e7edf5"));
                    palette.setColor(QPalette::WindowText, QColor("#e7edf5"));
                    palette.setColor(QPalette::Button, QColor("#2b3949"));
                    palette.setColor(QPalette::ButtonText, QColor("#e7edf5"));
                }
                app.setPalette(palette);

                // Журнал имеет локальный QSS, поэтому глобальная тема приложения
                // не перекрашивает его текст автоматически. Задаём палитру явно.
                if (journalContent) {
                    const QString logBackground = (light || corporate) ? QStringLiteral("#ffffff")
                        : (midnight ? QStringLiteral("#211b15") : QStringLiteral("#1b222c"));
                    const QString logText = (light || corporate) ? QStringLiteral("#17212b")
                        : (midnight ? QStringLiteral("#f0e5d1") : QStringLiteral("#e2e8f0"));
                    const QString logBorder = (light || corporate) ? QStringLiteral("#aeb9c4")
                        : (midnight ? QStringLiteral("#927346") : QStringLiteral("#52657d"));
                    const QString logSelection = corporate ? QStringLiteral("#f4c7ca") : (light ? QStringLiteral("#cfe2f5")
                        : (midnight ? QStringLiteral("#80613b") : QStringLiteral("#354b68")));
                    const QString logSelectedText = (light || corporate) ? QStringLiteral("#172536")
                        : QStringLiteral("#ffffff");
                    const QString scrollTrack = (light || corporate) ? QStringLiteral("#edf1f6")
                        : (midnight ? QStringLiteral("#29231d") : QStringLiteral("#252a31"));
                    const QString scrollHandle = (light || corporate) ? QStringLiteral("#aebdcd")
                        : (midnight ? QStringLiteral("#927346") : QStringLiteral("#687789"));
                    journalContent->setStyleSheet(QString(R"(
                        QPlainTextEdit {
                            background:%1;
                            color:%2;
                            border:1px solid %3;
                            border-radius:6px;
                            padding:10px;
                            selection-background-color:%4;
                            selection-color:%5;
                        }
                        QPlainTextEdit:focus { border:1px solid %3; }
                        QScrollBar:vertical { background:%6; width:10px; margin:2px; }
                        QScrollBar::handle:vertical { background:%7; border-radius:4px; min-height:24px; }
                        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }
                    )").arg(logBackground, logText, logBorder, logSelection,
                           logSelectedText, scrollTrack, scrollHandle));
                    QPalette logPalette = journalContent->palette();
                    logPalette.setColor(QPalette::Base, QColor(logBackground));
                    logPalette.setColor(QPalette::Text, QColor(logText));
                    logPalette.setColor(QPalette::Highlight, QColor(logSelection));
                    logPalette.setColor(QPalette::HighlightedText, QColor(logSelectedText));
                    journalContent->setPalette(logPalette);
                    journalContent->viewport()->setAutoFillBackground(true);
                    journalContent->viewport()->setPalette(logPalette);
                    journalContent->update();
                }

                // Основная область настроек и локальные кнопки не должны оставаться
                // в тёмной палитре: их стили заданы непосредственно виджетам и
                // не всегда полностью покрываются общей заменой цветов QSS.
                if (light) {
                    const QString settingsLightStyle = QStringLiteral(R"(
                        QFrame#settingsContentPanel { background:#ffffff; color:#202833; border:1px solid #c5ced8; border-radius:7px; }
                        QFrame#settingsContentPanel:hover, QFrame#settingsContentPanel:focus, QFrame#settingsContentPanel:pressed { background:#ffffff; color:#202833; border:1px solid #c5ced8; }
                        QGroupBox { background:#ffffff; color:#202833; border:1px solid #c5ced8; border-radius:8px; }
                        QGroupBox::title { color:#202833; background:transparent; }
                        QCheckBox#graphicsCheckBox { background:transparent; color:#202833; }
                        QCheckBox#graphicsCheckBox::indicator { background:#ffffff; border:1px solid #8798aa; border-radius:4px; }
                        QCheckBox#graphicsCheckBox::indicator:checked { background:transparent; border:1px solid #6b8dab; }
                        QCheckBox#graphicsCheckBox::indicator:hover { border:1px solid #398bd9; }
                        QPushButton { color:#263547; }
                        QPushButton:disabled { color:#8793a1; }
                        QComboBox QAbstractItemView { background:#ffffff; color:#202833; border:1px solid #b8c1cc; selection-background-color:#d7e7f5; selection-color:#20364c; outline:0; }
                        QComboBox QAbstractItemView::item { background:#ffffff; color:#202833; padding:6px 10px; min-height:24px; }
                        QComboBox QAbstractItemView::item:hover, QComboBox QAbstractItemView::item:selected { background:#d7e7f5; color:#20364c; }
                        QMenu { background:#ffffff; color:#202833; border:1px solid #b8c1cc; }
                        QMenu::item { background:transparent; color:#202833; padding:7px 22px; }
                        QMenu::item:selected { background:#d7e7f5; color:#20364c; }
                        QMessageBox, QDialog { background:#f1f3f6; color:#202833; }
                        QMessageBox QLabel, QDialog QLabel { background:transparent; color:#202833; }
                        QMessageBox QPushButton, QDialog QPushButton { background:#e7ebf0; color:#202833; border:1px solid #b8c1cc; border-radius:5px; padding:5px 14px; }
                    )");
                    // Добавляем scoped overrides к глобальному стилю, не затрагивая
                    // специальные цветные кнопки действий и навигацию.
                    QString globalCss = app.styleSheet();
                    if (!globalCss.contains(QStringLiteral("/* RRS_LIGHT_SETTINGS_OVERRIDES */")))
                        globalCss += QStringLiteral("\n/* RRS_LIGHT_SETTINGS_OVERRIDES */\n") + settingsLightStyle;
                    app.setStyleSheet(globalCss);
                } else {
                    const QString settingsDarkStyle = QStringLiteral(R"(
                        QFrame#settingsContentPanel { background:#253342; color:#e7edf5; border:1px solid #52657d; border-radius:7px; }
                        QFrame#settingsContentPanel:hover, QFrame#settingsContentPanel:focus, QFrame#settingsContentPanel:pressed { background:#253342; color:#e7edf5; border:1px solid #52657d; }
                        QGroupBox { background:#2b3949; color:#e7edf5; border:1px solid #4b6279; border-radius:8px; }
                        QGroupBox::title { color:#e7edf5; background:transparent; }
                        QCheckBox#graphicsCheckBox { background:transparent; color:#e7edf5; }
                        QCheckBox#graphicsCheckBox::indicator { background:#202c39; border:1px solid #718ba5; border-radius:4px; }
                        QCheckBox#graphicsCheckBox::indicator:checked { background:transparent; border:1px solid #75baf0; }
                        QCheckBox#graphicsCheckBox::indicator:hover { border:1px solid #9bcdf4; }
                        QPushButton { color:#eaf2fb; }
                        QPushButton:disabled { color:#738397; }
                        QComboBox QAbstractItemView { background:#202c39; color:#e7edf5; border:1px solid #526b84; selection-background-color:#294f72; selection-color:#ffffff; outline:0; }
                        QComboBox QAbstractItemView::item { background:#202c39; color:#e7edf5; padding:6px 10px; min-height:24px; }
                        QComboBox QAbstractItemView::item:hover, QComboBox QAbstractItemView::item:selected { background:#30465c; color:#ffffff; }
                        QMenu { background:#243140; color:#e7edf5; border:1px solid #526b84; }
                        QMenu::item { background:transparent; color:#e7edf5; padding:7px 22px; }
                        QMenu::item:selected { background:#315574; color:#ffffff; }
                        QMessageBox, QDialog { background:#202329; color:#e7edf5; }
                        QMessageBox QLabel, QDialog QLabel { background:transparent; color:#e7edf5; }
                        QMessageBox QPushButton, QDialog QPushButton { background:#2b3949; color:#e7edf5; border:1px solid #526b84; border-radius:5px; padding:5px 14px; }
                    )");
                    QString globalCss = app.styleSheet();
                    if (!globalCss.contains(QStringLiteral("/* RRS_DARK_SETTINGS_OVERRIDES */")))
                        globalCss += QStringLiteral("\n/* RRS_DARK_SETTINGS_OVERRIDES */\n") + settingsDarkStyle;
                    app.setStyleSheet(globalCss);
                }

                if (midnight) {
                    const QString midnightStyle = QStringLiteral(R"(
                        QWidget { color:#eee5d3; }
                        QMainWindow, QDialog, QWidget#centralWidget { background-color:#17130f; color:#f0e5d1; }
                        QWidget { color:#f0e5d1; }
                        /* Luxury Railway: remove the inherited blue gradients from the main surfaces. */
                        QFrame, QGroupBox, QTabWidget::pane { background-color:#292119; color:#f0e5d1; border:1px solid #76552f; border-radius:9px; }
                        QFrame#panel, QFrame#addonsPanel, QFrame#screenshotsPanel, QFrame#settingsContentPanel { background-color:#292119; border:1px solid #9a713d; }
                        QFrame#panel:hover, QFrame#addonsPanel:hover, QFrame#screenshotsPanel:hover, QFrame#settingsContentPanel:hover { background-color:#292119; }
                        QMenuBar, QToolBar { background-color:#1d1812; color:#f0e5d1; border:1px solid #76552f; }
                        QStatusBar { background-color:#1d1812; color:#d9b879; border-top:1px solid #9a713d; }
                        QTabBar::tab { background:#292119; color:#d8c6a7; border:1px solid #76552f; padding:8px 14px; }
                        QTabBar::tab:selected { background:#594126; color:#fff0d0; border-color:#c49a58; }
                        QGroupBox { margin-top:14px; padding:12px 10px 9px 10px; }
                        QGroupBox::title { subcontrol-origin:margin; left:14px; padding:0 7px; color:#d8b879; background-color:#171512; font-weight:600; }
                        QLabel { color:#eee5d3; background:transparent; border:0; }
                        QLineEdit, QTextEdit, QPlainTextEdit, QListWidget, QTreeWidget, QTableWidget, QSpinBox, QDoubleSpinBox, QComboBox {
                            background-color:#1d1813; color:#f4ead8; border:1px solid #806744; border-radius:6px; padding:5px 8px;
                            selection-background-color:#b38a4a; selection-color:#17130e;
                        }
                        QLineEdit:focus, QTextEdit:focus, QPlainTextEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus { border:1px solid #d0aa67; }
                        QComboBox QAbstractItemView { background-color:#29231d; color:#eee5d3; border:1px solid #9a7946; selection-background-color:#b38a4a; selection-color:#17130e; outline:0; }
                        QComboBox QAbstractItemView::item { background-color:#29231d; color:#eee5d3; padding:7px 12px; min-height:25px; }
                        QComboBox QAbstractItemView::item:hover, QComboBox QAbstractItemView::item:selected { background-color:#b38a4a; color:#17130e; }
                        QCheckBox, QRadioButton { color:#eee5d3; background:transparent; spacing:8px; }
                        QCheckBox::indicator, QRadioButton::indicator { background-color:#211d19; border:1px solid #9a7946; width:15px; height:15px; border-radius:3px; }
                        QCheckBox::indicator:checked { background-color:#c5a15e; border:1px solid #e7c982; }
                        QPushButton, QToolButton { background-color:#49351f; color:#f6e8cc; border:1px solid #b1874b; border-radius:7px; padding:7px 15px; font-weight:600; }
                        QPushButton:hover, QToolButton:hover { background-color:#684b29; border:1px solid #e0b96f; color:#fff5df; }
                        QPushButton:pressed, QToolButton:pressed { background-color:#c0934b; color:#1b150e; }
                        QPushButton#primary, QPushButton#launchMain { background-color:#9b7138; color:#fff2d6; border:1px solid #d2a65c; }
                        QPushButton#primary:hover, QPushButton#launchMain:hover { background-color:#bd914d; color:#fff8e9; border-color:#f0cc83; }
                        QPushButton#documentationOpenButton { background:#8d672f; color:#fff2d6; border:1px solid #c69a54; border-radius:7px; padding:8px 18px; font-weight:700; }
                        QPushButton#documentationOpenButton:hover { background:#bd914d; color:#fff8e9; border-color:#f0cc83; }
                        QPushButton#documentationOpenButton:pressed { background:#705026; border-color:#d2a65c; }
                        QPushButton#navButton, QPushButton#settingsNavButton { background:transparent; color:#e7d5b6; border:1px solid transparent; }
                        QPushButton#navButton:hover, QPushButton#settingsNavButton:hover { background:#382a1b; border:1px solid #8e6938; color:#fff0d0; }
                        QPushButton#navButton:checked, QPushButton#settingsNavButton:checked { background:#594126; border:1px solid #c49a58; color:#fff0d0; }
                        QPushButton:disabled { background-color:#292521; color:#807666; border:1px solid #494034; }
                        QMenu { background-color:#29231d; color:#eee5d3; border:1px solid #927346; padding:5px; }
                        QMenu::item { padding:8px 26px; border-radius:4px; }
                        QMenu::item:selected { background-color:#b38a4a; color:#19140d; }
                        QScrollBar:vertical { background:#211d19; width:12px; margin:2px; border-radius:5px; }
                        QScrollBar::handle:vertical { background:#725a38; min-height:28px; border-radius:5px; }
                        QScrollBar::handle:vertical:hover { background:#b38a4a; }
                        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0px; }
                        QStatusBar { background-color:#211d19; color:#d8b879; border-top:1px solid #78613d; }
                        QToolBar, QMenuBar { background-color:#211d19; color:#eee5d3; border:1px solid #78613d; }
                        QMessageBox, QDialog { background-color:#211d19; color:#eee5d3; }
                        QMessageBox QLabel, QDialog QLabel { background:transparent; color:#eee5d3; }
                        QMessageBox QPushButton, QDialog QPushButton { background-color:#393027; color:#f3e5c9; border:1px solid #927346; border-radius:6px; padding:6px 16px; }
                    )");
                    app.setStyleSheet(app.styleSheet() + QStringLiteral("\n/* RRS_MIDNIGHT_EXPRESS_OVERRIDES */\n") + midnightStyle);
                }
                if (corporate) {
                    const QString corporateStyle = QStringLiteral(R"(
                        QWidget { color:#17212b; }
                        QMainWindow, QDialog, QWidget#centralWidget { background:#e8edf2; color:#17212b; }
                        QFrame, QGroupBox, QTabWidget::pane { background:#ffffff; color:#17212b; border:1px solid #b9c4cf; border-radius:8px; }
                        QFrame#panel, QFrame#addonsPanel, QFrame#screenshotsPanel, QFrame#settingsContentPanel { background:#ffffff; border:1px solid #aeb9c4; }
                        QMenuBar, QToolBar { background:#263544; color:#ffffff; border:0; }
                        QStatusBar { background:#263544; color:#ffffff; border-top:3px solid #c51f2b; }
                        QTabBar::tab { background:#e0e6ec; color:#263544; border:1px solid #b9c4cf; padding:8px 14px; }
                        QTabBar::tab:selected { background:#c51f2b; color:#ffffff; border-color:#a91822; }
                        QGroupBox::title { color:#263544; background:#e8edf2; font-weight:700; }
                        QLabel { color:#17212b; background:transparent; }
                        QCheckBox, QRadioButton { background:transparent; color:#263544; spacing:8px; }
                        QCheckBox::indicator, QRadioButton::indicator { width:16px; height:16px; background:#ffffff; border:1px solid #8795a3; border-radius:3px; }
                        QCheckBox::indicator:unchecked, QRadioButton::indicator:unchecked { background:#ffffff; border:1px solid #8795a3; }
                        QCheckBox::indicator:checked { background:#c51f2b; border:1px solid #a91822; }
                        QRadioButton::indicator { border-radius:8px; }
                        QRadioButton::indicator:checked { background:#c51f2b; border:4px solid #ffffff; }
                        QCheckBox::indicator:hover, QRadioButton::indicator:hover { border:1px solid #c51f2b; }
                        QLineEdit, QTextEdit, QPlainTextEdit, QListWidget, QTreeWidget, QTableWidget, QSpinBox, QDoubleSpinBox, QComboBox { background:#ffffff; color:#17212b; border:1px solid #aeb9c4; border-radius:5px; padding:5px 8px; selection-background-color:#c51f2b; selection-color:#ffffff; }
                        QComboBox QAbstractItemView { background:#ffffff; color:#17212b; selection-background-color:#c51f2b; selection-color:#ffffff; }
                        QPushButton, QToolButton { background:#ffffff; color:#263544; border:1px solid #aeb9c4; border-radius:6px; padding:7px 14px; font-weight:600; }
                        QPushButton:hover, QToolButton:hover { background:#fbeaec; color:#a91822; border:1px solid #c51f2b; }
                        QPushButton:pressed, QToolButton:pressed, QPushButton#primary, QPushButton#launchMain { background:#c51f2b; color:#ffffff; border:1px solid #a91822; }
                        QPushButton#documentationOpenButton { background:#c51f2b; color:#ffffff; border:1px solid #a91822; border-radius:6px; padding:8px 18px; font-weight:700; }
                        QPushButton#documentationOpenButton:hover { background:#e13b47; color:#ffffff; border-color:#f07880; }
                        QPushButton#documentationOpenButton:pressed { background:#991923; border-color:#7f121b; }
                        QPushButton#navButton { background:#e1e5e9; color:#8a959f; border:1px solid #cbd2d9; }
                        QPushButton#navButton, QPushButton#settingsNavButton { background:transparent; color:#263544; border:1px solid transparent; }
                        QPushButton#navButton:hover, QPushButton#settingsNavButton:hover { background:#fbeaec; color:#a91822; border:1px solid #e6a3a8; }
                        QPushButton#navButton:checked, QPushButton#settingsNavButton:checked { background:#c51f2b; color:#ffffff; border:1px solid #a91822; }
                        QMenu { background:#ffffff; color:#17212b; border:1px solid #aeb9c4; }
                        QMenu::item:selected { background:#c51f2b; color:#ffffff; }
                        QScrollBar:vertical { background:#e1e6eb; width:11px; }
                        QScrollBar::handle:vertical { background:#9aa8b5; border-radius:4px; min-height:24px; }
                        QMessageBox, QDialog { background:#ffffff; color:#17212b; }
                        QMessageBox QLabel, QDialog QLabel { background:transparent; color:#17212b; }
                    )");
                    app.setStyleSheet(app.styleSheet() + QStringLiteral("\n/* RRS_RUSSIAN_RAILWAY_CORPORATE */\n") + corporateStyle);
                }

                // Навигационные кнопки имеют собственный стиль, поэтому задаём
                // контрастные цвета явно после общей перекраски QSS.
                const QString navText = corporate ? "#263544" : (midnight ? "#eee8dc" : (light ? "#34465a" : "#eaf2fb"));
                const QString navHover = corporate ? "#fbeaec" : (midnight ? "#38343a" : (light ? "#e4edf6" : "#2b3b4e"));
                const QString navSelected = corporate ? "#c51f2b" : (midnight ? "#4a4030" : (light ? "#d7e7f5" : "#294c6b"));
                const QString navSelectedText = corporate ? "#ffffff" : (midnight ? "#f4dfb2" : (light ? "#20364c" : "#ffffff"));
                // Тот же визуальный стиль, что и у основных кнопок верхнего меню:
                // одинаковые состояния, границы и отступы; отличается только выравнивание текста.
                // Важно: stylesheet назначается непосредственно кнопке, поэтому
                // селекторы QPushButton#settingsNavButton здесь не подходят —
                // они ищут дочерние кнопки внутри самой кнопки. Используем
                // декларации для самой кнопки и её состояний.
                const QString navCss = QString(
                    "QPushButton { background:transparent; color:%1; border:1px solid transparent; border-radius:7px; padding:9px 15px; min-height:18px; text-align:left; font-weight:600; }"
                    "QPushButton:hover { background:%2; color:%1; border:1px solid %3; }"
                    "QPushButton:pressed { background:#24496b; color:%1; border:1px solid #6aa8d9; }"
                    "QPushButton:checked { background:%4; color:%5; border:1px solid %6; }"
                ).arg(navText, navHover,
                     corporate ? "#e6a3a8" : (midnight ? "#a9874d" : (light ? "#b2c5d8" : "#4b6680")),
                     navSelected, navSelectedText,
                     corporate ? "#a91822" : (midnight ? "#c5a15e" : (light ? "#8eacc9" : "#5aa3dc")));
                for (QPushButton *button : window.findChildren<QPushButton*>()) {
                    if (button->objectName() == "settingsNavButton")
                        button->setStyleSheet(navCss);
                }

            };
            // В системном режиме автоматически повторно применяем оформление,
            // когда ОС сообщает об изменении светлой/тёмной цветовой схемы.
            const auto applySystemTheme = applyCurrentSettings;
            QObject::connect(app.styleHints(), &QStyleHints::colorSchemeChanged, &window,
                [themeCombo, applySystemTheme](Qt::ColorScheme) {
                    if (themeCombo->currentIndex() == 2 && applySystemTheme)
                        applySystemTheme();
                });
            section = appearancePage;
        } else if (i == 3) {
            auto *videoPage = new QWidget;
            videoPage->setObjectName("videoPage");
            videoPage->setStyleSheet(R"(
                QWidget#videoPage { background:transparent; border:0; }
                QScrollArea { background:transparent; border:0; }
                QScrollArea > QWidget > QWidget { background:transparent; }
            )");
            auto *videoLayout = new QVBoxLayout(videoPage);
            // Внешние отступы совпадают с разделом «Графика»; внутренние
            // отступы плашек задаются только videoBodyLayout, без двойного сжатия.
            videoLayout->setContentsMargins(0, 0, 0, 0);
            videoLayout->setSpacing(10);
            auto *videoScroll = new QScrollArea;
            videoScroll->setWidgetResizable(true);
            videoScroll->setFrameShape(QFrame::NoFrame);
                    auto *videoBody = new QWidget;
            videoBodyLayout = new QVBoxLayout(videoBody);
            videoBodyLayout->setContentsMargins(2, 2, 8, 2);
            videoBodyLayout->setSpacing(18);
            videoScroll->setWidget(videoBody);
            videoLayout->addWidget(videoScroll);
            section = videoPage;
        } else if (i == 4) {
            auto *graphicsPage = new QWidget;
            graphicsPage->setObjectName("graphicsPage");
            graphicsPage->setStyleSheet(R"(
                QWidget#graphicsPage { background:transparent; border:0; border-radius:0px; }
                QStackedWidget { background:transparent; border:0; }
                QScrollArea { background:transparent; border:0; }
                QScrollArea > QWidget > QWidget { background:transparent; }
                QWidget#graphicsBody { background:transparent; border:0; }
                QGroupBox { background-color:#2b3949; border:1px solid #4b6279; border-radius:8px; margin-top:20px; padding:13px; color:#e7edf5; }
                QGroupBox#graphicsGpuPanel, QGroupBox#graphicsWindowPanel,
                QGroupBox#graphicsAaPanel, QGroupBox#graphicsDisplayPanel,
                QGroupBox#graphicsShadowsPanel { background-color:#2b3949; border:1px solid #4b6279; border-radius:8px; }
                QGroupBox::title { subcontrol-origin:margin; left:13px; padding:0 6px; color:#e7edf5; background:transparent; }
                QLabel, QCheckBox { background:transparent; color:#e7edf5; border:0; }
                QFormLayout QLabel { background:transparent; }
                QComboBox, QSpinBox, QDoubleSpinBox { background:#202c39; color:#e7edf5; border:1px solid #4b6279; border-radius:5px; padding:5px 8px; }
                QSpinBox, QDoubleSpinBox { padding-right:34px; }
                QSpinBox QLineEdit, QDoubleSpinBox QLineEdit { background:#202c39; color:#e7edf5; border:0; padding:0 2px; }
                QDoubleSpinBox::up-button, QDoubleSpinBox::down-button { subcontrol-origin:border; subcontrol-position:top right; width:30px; height:50%; margin:0; border:0; background:transparent; }
                QDoubleSpinBox::down-button { subcontrol-position:bottom right; }
                QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:0; background:transparent; border-top-right-radius:5px; border-bottom-right-radius:5px; }
                QComboBox::drop-down:hover { background:transparent; }
                
                QSpinBox { padding-right:34px; }
                QSpinBox::up-button { subcontrol-origin:border; subcontrol-position:top right; width:30px; height:50%; margin:0; border:0; background:transparent; border-top-right-radius:5px; }
                QSpinBox::down-button { subcontrol-origin:border; subcontrol-position:bottom right; width:30px; height:50%; margin:0; border:0; background:transparent; border-bottom-right-radius:5px; }
                QSpinBox::up-button:hover, QSpinBox::down-button:hover, QSpinBox::up-button:pressed, QSpinBox::down-button:pressed { background:transparent; border:0; }
                QCheckBox::indicator { width:16px; height:16px; border:1px solid #718ba5; border-radius:4px; background:#202c39; }
                QCheckBox::indicator:checked { background:#202c39; border:1px solid #75baf0; image:none; }
                QCheckBox::indicator:checked:hover { background:#30465c; border:1px solid #b5dcff; }
                QCheckBox::indicator:unchecked:hover { border:1px solid #9bcdf4; background:#30465c; }
                QScrollBar:vertical { background:transparent; width:10px; margin:3px 1px 3px 3px; border-radius:5px; }
                QScrollBar::handle:vertical { background:#526b84; min-height:32px; border-radius:5px; }
                QScrollBar::handle:vertical:hover { background:#7298bc; }
                QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }
                QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background:transparent; }
                QScrollBar:horizontal { background:transparent; height:10px; border-radius:5px; }
                QScrollBar::handle:horizontal { background:#526b84; min-width:32px; border-radius:5px; }
                QScrollBar::handle:horizontal:hover { background:#7298bc; }
                QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width:0; }
            )");
            auto *graphicsLayout = new QVBoxLayout(graphicsPage);
            graphicsLayout->setContentsMargins(0, 0, 0, 0);
            graphicsLayout->setSpacing(10);

            auto *scroll = new QScrollArea;
            scroll->setWidgetResizable(true);
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setAttribute(Qt::WA_StyledBackground);
            scroll->setAutoFillBackground(false);
            scroll->viewport()->setAutoFillBackground(false);
            scroll->viewport()->setStyleSheet("background:transparent; border:0;");
            auto *graphicsBody = new QWidget;
            graphicsBody->setObjectName("graphicsBody");
            auto *bodyLayout = new QVBoxLayout(graphicsBody);
            graphicsBodyLayoutForLighting = bodyLayout;
            bodyLayout->setContentsMargins(2, 2, 8, 2);
            bodyLayout->setSpacing(18);

            auto *gpuGroup = new QGroupBox("Текущий графический процессор");
            gpuGroup->setObjectName("graphicsGpuPanel");
            gpuGroup->setAttribute(Qt::WA_StyledBackground, true);
            gpuGroup->setAutoFillBackground(true);
            gpuGroup->setStyleSheet(R"(
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QLabel, QCheckBox {
                    background:transparent;
                    color:#e7edf5;
                    border:0;
                }
                QFormLayout QLabel {
                    background:transparent;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
            )");
            auto *gpuLayout = new QHBoxLayout(gpuGroup);
            auto *gpuLabel = new QLabel("Предпочитаемый графический процессор");
            gpuLabel->setStyleSheet("background:transparent; color:#e7edf5; border:0;");
            auto *gpuCombo = new GraphicsComboBox;
            gpuCombo->addItem("Автоматический выбор");
            const QStringList detectedAdapters = detectGraphicsAdapters();
            if (detectedAdapters.isEmpty()) {
                gpuCombo->addItem("Графические устройства не обнаружены");
                gpuCombo->setItemData(1, false, Qt::UserRole - 1);
            } else {
                gpuCombo->addItems(detectedAdapters);
            }
            gpuLayout->addWidget(gpuLabel);
            gpuLayout->addStretch(1);
            gpuLayout->addWidget(gpuCombo, 0, Qt::AlignRight);
            videoBodyLayout->addWidget(gpuGroup);

            auto *windowGroup = new QGroupBox("Настройки окна");
            windowGroup->setObjectName("graphicsWindowPanel");
            windowGroup->setAttribute(Qt::WA_StyledBackground, true);
            windowGroup->setAutoFillBackground(true);
            windowGroup->setStyleSheet(R"(
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QLabel, QCheckBox {
                    background:transparent;
                    color:#e7edf5;
                    border:0;
                }
                QFormLayout QLabel {
                    background:transparent;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
            )");
            auto *windowForm = new QFormLayout(windowGroup);
            auto *resolutionCombo = new GraphicsComboBox;
            resolutionCombo->addItems({
                "1280 × 720",
                "1366 × 768",
                "1600 × 900",
                "1920 × 1080",
                "2560 × 1440",
                "3840 × 2160"
            });
            resolutionCombo->setCurrentText("1280 × 720");
            windowForm->addRow("Разрешение", resolutionCombo);
            windowForm->setAlignment(resolutionCombo, Qt::AlignRight);
            auto *fullscreen = new GraphicsCheckBox("Полноэкранный режим");
            auto *windowTitle = new GraphicsCheckBox("Заголовок окна");
            windowTitle->setChecked(true);
            auto *monitor = new GraphicsSpinBox;
            monitor->setRange(0, 16);
            monitor->setValue(0);
            windowForm->addRow("Номер монитора", monitor);
            windowForm->setAlignment(monitor, Qt::AlignRight);
            windowForm->addRow(fullscreen);
            windowForm->addRow(windowTitle);
            auto *verticalSync = new GraphicsCheckBox("Вертикальная синхронизация (V-Sync)");
            verticalSync->setChecked(true);
            windowForm->addRow(verticalSync);

            // Ограничение частоты кадров: переключатель слева, числовое поле справа.
            auto *fpsRow = new QWidget(windowGroup);
            // Прозрачной остаётся только строка; само числовое поле сохраняет
            // стандартную подложку GraphicsSpinBox шириной 500 px.
            fpsRow->setObjectName("fpsLimitRow");
            fpsRow->setAttribute(Qt::WA_StyledBackground, true);
            fpsRow->setAutoFillBackground(false);
            fpsRow->setStyleSheet("QWidget#fpsLimitRow { background:transparent; border:0; }");
            auto *fpsLayout = new QHBoxLayout(fpsRow);
            fpsLayout->setContentsMargins(0, 0, 0, 0);
            fpsLayout->setSpacing(12);
            auto *fpsLimit = new GraphicsCheckBox("Ограничение частоты FPS");
            auto *fpsValue = new GraphicsSpinBox;
            fpsValue->setRange(1, 1000);
            fpsValue->setValue(60);
            fpsValue->setEnabled(false);
            QObject::connect(fpsLimit, &QCheckBox::toggled, fpsValue, &QWidget::setEnabled);
            fpsLayout->addWidget(fpsLimit);
            fpsLayout->addStretch(1);
            fpsLayout->addWidget(fpsValue, 0, Qt::AlignRight);
            windowForm->addRow(fpsRow);
            videoBodyLayout->addWidget(windowGroup);

            auto *aaGroup = new QGroupBox("Сглаживание");
            aaGroup->setObjectName("graphicsAaPanel");
            aaGroup->setAttribute(Qt::WA_StyledBackground, true);
            aaGroup->setAutoFillBackground(true);
            aaGroup->setStyleSheet(R"(
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QLabel, QCheckBox {
                    background:transparent;
                    color:#e7edf5;
                    border:0;
                }
                QFormLayout QLabel {
                    background:transparent;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
            )");
            auto *aaForm = new QFormLayout(aaGroup);
            auto *aaCombo = new GraphicsComboBox;
            aaCombo->addItems({"Выключено", "2x", "4x", "8x"});
            aaCombo->setCurrentText("4x");
            aaForm->addRow("MSAA", aaCombo);
            aaForm->setAlignment(aaCombo, Qt::AlignRight);
            bodyLayout->addWidget(aaGroup);

            auto *displayGroup = new QGroupBox("Настройки отображения");
            displayGroup->setObjectName("graphicsDisplayPanel");
            displayGroup->setAttribute(Qt::WA_StyledBackground, true);
            displayGroup->setAutoFillBackground(true);
            displayGroup->setStyleSheet(R"(
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QLabel, QCheckBox {
                    background:transparent;
                    color:#e7edf5;
                    border:0;
                }
                QFormLayout QLabel {
                    background:transparent;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
            )");
            auto *displayForm = new QFormLayout(displayGroup);
            auto *viewDistance = new GraphicsSpinBox;
            viewDistance->setRange(100, 50000);
            viewDistance->setSingleStep(500);
            viewDistance->setValue(2000);
            viewDistance->setSuffix(" м");
            displayForm->addRow("Дистанция видимости", viewDistance);
            displayForm->setAlignment(viewDistance, Qt::AlignRight);
            auto *faceCulling = new GraphicsCheckBox("Отсечение граней");
            faceCulling->setChecked(true);
            displayForm->addRow(faceCulling);
            QObject::connect(faceCulling, &QCheckBox::toggled, graphicsPage, [](bool enabled) {
                gFaceCullingEnabled.store(enabled, std::memory_order_relaxed);
            });
            bodyLayout->addWidget(displayGroup);

            auto *shadowGroup = new QGroupBox("Тени");
            shadowGroup->setObjectName("graphicsShadowsPanel");
            shadowGroup->setAttribute(Qt::WA_StyledBackground, true);
            shadowGroup->setAutoFillBackground(true);
            shadowGroup->setStyleSheet(R"(
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QLabel, QCheckBox {
                    background:transparent;
                    color:#e7edf5;
                    border:0;
                }
                QFormLayout QLabel {
                    background:transparent;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
            )");
            auto *shadowLayout = new QVBoxLayout(shadowGroup);
            auto *shadowsEnabled = new GraphicsCheckBox("Включить тени");
            shadowLayout->addWidget(shadowsEnabled);
            auto addShadowComboRow = [shadowLayout](const QString &labelText, QComboBox *combo) {
                auto *row = new QHBoxLayout;
                row->setSpacing(14);
                auto *label = new QLabel(labelText);
                row->addWidget(label);
                row->addStretch(1);
                row->addWidget(combo);
                shadowLayout->addLayout(row);
            };
            auto *shadowQuality = new GraphicsComboBox;
            shadowQuality->addItems({"Низкое", "Среднее", "Высокое", "Ультра", "Пользовательское"});
            shadowQuality->setCurrentText("Пользовательское");
            addShadowComboRow("Качество теней", shadowQuality);
            auto *shadowResolution = new GraphicsComboBox;
            shadowResolution->addItems({"Низкое", "Среднее", "Высокое", "Ультра"});
            shadowResolution->setCurrentText("Среднее");
            addShadowComboRow("Разрешение теней", shadowResolution);
            auto *cascades = new GraphicsComboBox;
            cascades->addItems({"1", "2", "3", "4", "5", "6"});
            cascades->setCurrentText("3");
            addShadowComboRow("Число каскадов теней", cascades);
            auto *shadowDistance = new GraphicsComboBox;
            shadowDistance->addItems({"25", "30", "50", "75", "100", "125", "150", "175", "200"});
            shadowDistance->setCurrentText("30");
            addShadowComboRow("Дальность отрисовки теней", shadowDistance);
            auto setShadowControlsEnabled = [shadowQuality, shadowResolution, cascades, shadowDistance](bool enabled) {
                shadowQuality->setEnabled(enabled);
                shadowResolution->setEnabled(enabled);
                cascades->setEnabled(enabled);
                shadowDistance->setEnabled(enabled);
            };
            // Параметры теней доступны для редактирования независимо от флажка.
            // Флажок сохраняется как отдельный параметр включения теней.
            setShadowControlsEnabled(true);
            bodyLayout->addWidget(shadowGroup);
            bodyLayout->addStretch(1);
            videoBodyLayout->addStretch(1);
            scroll->setWidget(graphicsBody);
            graphicsLayout->addWidget(scroll, 1);

            const QString settingsXmlPath = QDir(simulatorRoot).filePath("cfg/settings.xml");
            auto readGraphicsValues = [settingsXmlPath]() {
                QFile file(settingsXmlPath);
                if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return QString();
                return QString::fromUtf8(file.readAll());
            };
            auto applyXmlToControls = [=](const QString &xml) {
                if (xml.isEmpty()) return;
                const int width = ConfigXml::readXmlSectionValue(xml, "Viewer", "Width", "1280").toInt();
                const int height = ConfigXml::readXmlSectionValue(xml, "Viewer", "Height", "720").toInt();
                const QString resolutionPrefix = QString("%1 × %2").arg(width).arg(height);
                int resolutionIndex = -1;
                for (int i = 0; i < resolutionCombo->count(); ++i) {
                    if (resolutionCombo->itemText(i).startsWith(resolutionPrefix)) { resolutionIndex = i; break; }
                }
                if (resolutionIndex < 0) {
                    resolutionCombo->addItem(resolutionPrefix);
                    resolutionIndex = resolutionCombo->count() - 1;
                }
                resolutionCombo->setCurrentIndex(resolutionIndex);

                auto xmlBool = [&xml](const QString &tag, bool fallback) {
                    const QString value = ConfigXml::readXmlSectionValue(xml, "Viewer", tag, fallback ? "1" : "0").toLower();
                    return value == "1" || value == "true" || value == "yes";
                };
                fullscreen->setChecked(xmlBool("FullScreen", false));
                monitor->setValue(ConfigXml::readXmlSectionValue(xml, "Viewer", "ScreenNumber", "0").toInt());
                verticalSync->setChecked(xmlBool("VSync", true));
                const int fps = ConfigXml::readXmlSectionValue(xml, "Viewer", "MaxFPS", "0").toInt();
                fpsLimit->setChecked(fps > 0);
                fpsValue->setValue(qBound(1, fps > 0 ? fps : 60, 1000));
                fpsValue->setEnabled(fps > 0);
                const int samples = ConfigXml::readXmlSectionValue(xml, "Viewer", "Samples", "0").toInt();
                const QString aaText = samples <= 0 ? "Выключено" : QString("%1x").arg(samples);
                int aaIndex = aaCombo->findText(aaText);
                if (aaIndex < 0) { aaCombo->addItem(aaText); aaIndex = aaCombo->count() - 1; }
                aaCombo->setCurrentIndex(aaIndex);
                viewDistance->setValue(qBound(100, ConfigXml::readXmlSectionValue(xml, "Viewer", "ViewDistance", "2000").toInt(), 50000));
                faceCulling->setChecked(ConfigXml::readXmlSectionValue(xml, "Viewer", "DrawModelsTwoSided", "0").trimmed() == "0");
                gFaceCullingEnabled.store(faceCulling->isChecked(), std::memory_order_relaxed);
                shadowsEnabled->setChecked(xmlBool("Shadow", false));

                const int preset = ConfigXml::readXmlSectionValue(xml, "Viewer", "ShadowsPreset", "4").toInt();
                shadowQuality->setCurrentIndex(qBound(0, preset, 4));
                const int shadowSamples = ConfigXml::readXmlSectionValue(xml, "Viewer", "ShadowResolution", "1024").toInt();
                const QMap<int, QString> resolutionNames = {{512,"Низкое"},{1024,"Среднее"},{2048,"Высокое"},{4096,"Ультра"}};
                QString shadowResolutionText = resolutionNames.value(shadowSamples, QString::number(shadowSamples));
                int srIndex = shadowResolution->findText(shadowResolutionText);
                if (srIndex < 0) { shadowResolution->addItem(shadowResolutionText); srIndex = shadowResolution->count() - 1; }
                shadowResolution->setCurrentIndex(srIndex);
                const int cascadeCount = ConfigXml::readXmlSectionValue(xml, "Viewer", "ShadowCascade", "1").toInt();
                QString cascadeText = QString::number(cascadeCount);
                int cascadeIndex = cascades->findText(cascadeText);
                if (cascadeIndex < 0) { cascades->addItem(cascadeText); cascadeIndex = cascades->count() - 1; }
                cascades->setCurrentIndex(cascadeIndex);
                const int distance = ConfigXml::readXmlSectionValue(xml, "Viewer", "ShadowDistance", "30").toInt();
                QString distanceText = QString::number(distance);
                int distanceIndex = shadowDistance->findText(distanceText);
                if (distanceIndex < 0) { shadowDistance->addItem(distanceText); distanceIndex = shadowDistance->count() - 1; }
                shadowDistance->setCurrentIndex(distanceIndex);
            };
            auto graphicsState = [=]() {
                return QStringList{
                    resolutionCombo->currentText(), QString::number(fullscreen->isChecked()),
                    QString::number(monitor->value()), QString::number(verticalSync->isChecked()),
                    QString::number(fpsLimit->isChecked()), QString::number(fpsValue->value()),
                    aaCombo->currentText(), QString::number(viewDistance->value()), QString::number(faceCulling->isChecked()),
                    QString::number(shadowsEnabled->isChecked()), shadowQuality->currentText(),
                    shadowResolution->currentText(), cascades->currentText(), shadowDistance->currentText()
                };
            };
            auto graphicsBaseline = std::make_shared<QStringList>();
            auto loadGraphicsFromDisk = [=]() {
                const QString xml = readGraphicsValues();
                // Отсутствующий settings.xml допустим: оставляем значения по умолчанию
                // и не показываем предупреждение при запуске лаунчера.
                if (!xml.isEmpty())
                    applyXmlToControls(xml);
                *graphicsBaseline = graphicsState();
                return true;
            };
            loadGraphicsFromDisk();

            graphicsHasUnsavedChanges = [graphicsState, graphicsBaseline] {
                return *graphicsBaseline != graphicsState();
            };
            reloadGraphicsSettings = [loadGraphicsFromDisk] { loadGraphicsFromDisk(); };
            saveGraphicsSettings = [=]() {
                const QString resolution = resolutionCombo->currentText();
                const QRegularExpression resolutionRx("(\\d+)\\s*[×xX]\\s*(\\d+)");
                const auto resolutionMatch = resolutionRx.match(resolution);
                if (!resolutionMatch.hasMatch()) {
                    QMessageBox::warning(graphicsPage, "Настройки графики", "Выберите корректное разрешение окна.");
                    return false;
                }
                const int samplesValue = aaCombo->currentText() == "Выключено" ? 0 : aaCombo->currentText().remove('x').toInt();
                const QMap<QString, int> presetValues = {{"Низкое",0},{"Среднее",1},{"Высокое",2},{"Ультра",3},{"Пользовательское",4}};
                const QMap<QString, int> shadowResolutionValues = {{"Низкое",512},{"Среднее",1024},{"Высокое",2048},{"Ультра",4096}};
                QHash<QString, QString> values;
                values.insert("Width", resolutionMatch.captured(1));
                values.insert("Height", resolutionMatch.captured(2));
                values.insert("FullScreen", fullscreen->isChecked() ? "1" : "0");
                values.insert("ScreenNumber", QString::number(monitor->value()));
                values.insert("VSync", verticalSync->isChecked() ? "1" : "0");
                values.insert("MaxFPS", fpsLimit->isChecked() ? QString::number(fpsValue->value()) : "0");
                values.insert("Samples", QString::number(samplesValue));
                values.insert("ViewDistance", QString::number(viewDistance->value()));
                values.insert("DrawModelsTwoSided", faceCulling->isChecked() ? "0" : "1");
                values.insert("Shadow", shadowsEnabled->isChecked() ? "1" : "0");
                values.insert("ShadowsPreset", QString::number(presetValues.value(shadowQuality->currentText(), 4)));
                values.insert("ShadowResolution", QString::number(shadowResolutionValues.value(shadowResolution->currentText(), shadowResolution->currentText().toInt())));
                values.insert("ShadowCascade", QString::number(cascades->currentText().toInt()));
                values.insert("ShadowDistance", QString::number(shadowDistance->currentText().toInt()));
                QString error;
                if (!ConfigXml::writeViewerSettings(settingsXmlPath, values, &error)) {
                    QMessageBox::critical(graphicsPage, "Ошибка сохранения настроек", error);
                    return false;
                }
                *graphicsBaseline = graphicsState();
                return true;
            };
            resetCurrentSettings = [] {};
            applyCurrentSettings = [thisSave = saveGraphicsSettings] { thisSave(); };
            section = graphicsPage;
        } else if (i == 5) {
            // Настройки интерфейса и освещения симулятора.
            auto *overlayPage = new QWidget;
            overlayPage->setObjectName("overlayPage");
            overlayPage->setStyleSheet(R"(
                QWidget#overlayPage { background:transparent; border:0; }
                QGroupBox {
                    background-color:#2b3949; border:1px solid #4b6279;
                    border-radius:8px; margin-top:20px; padding:13px; color:#e7edf5;
                }
                QGroupBox::title { subcontrol-origin:margin; subcontrol-position:top left;
                    left:13px; top:-2px; padding:0 6px; color:#e7edf5; background:transparent; }
                QLabel { background:transparent; color:#e7edf5; }
            )");
            auto *overlayLayout = new QVBoxLayout(overlayPage);
            overlayLayout->setContentsMargins(2, 2, 8, 8);
            overlayLayout->setSpacing(12);

            // Существующие параметры подсказки профиля пути.
            auto *profileGroup = new QGroupBox("Подсказка профиля пути");
            profileGroup->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
            auto *profileForm = new QFormLayout(profileGroup);
            auto *profileForward = new GraphicsSpinBox;
            profileForward->setRange(0, 100000);
            profileForward->setSingleStep(100);
            profileForward->setSuffix(" м");
            auto *profileBackward = new GraphicsSpinBox;
            profileBackward->setRange(0, 100000);
            profileBackward->setSingleStep(100);
            profileBackward->setSuffix(" м");
            profileForm->addRow("Дальность отрисовки профиля пути впереди", profileForward);
            profileForm->setAlignment(profileForward, Qt::AlignRight);
            profileForm->addRow("Дальность отрисовки профиля пути сзади", profileBackward);
            profileForm->setAlignment(profileBackward, Qt::AlignRight);
            overlayLayout->addWidget(profileGroup);

            // Цвет солнечного света хранится в cfg/settings.xml как три числа RGB 0..1.
            auto *lightingGroup = new QGroupBox("Освещение");
            lightingGroupForGraphicsPage = lightingGroup;
            lightingGroup->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
            auto *lightingForm = new QFormLayout(lightingGroup);
            auto *ambientIntensity = new GraphicsDoubleSpinBox;
            ambientIntensity->setRange(0.0, 10.0);
            ambientIntensity->setSingleStep(0.25);
            ambientIntensity->setDecimals(2);
            ambientIntensity->setValue(0.5);
            lightingForm->addRow("Яркость общего освещения", ambientIntensity);
            lightingForm->setAlignment(ambientIntensity, Qt::AlignRight);

            auto *ambientColorButton = new QPushButton;
            ambientColorButton->setObjectName("ambientColorButton");
            ambientColorButton->setMinimumWidth(180);
            ambientColorButton->setMinimumHeight(34);
            ambientColorButton->setCursor(Qt::PointingHandCursor);
            auto *ambientColorValue = new QLabel;
            ambientColorValue->setMinimumWidth(110);
            ambientColorValue->setTextInteractionFlags(Qt::TextSelectableByMouse);
            ambientColorValue->setStyleSheet("QLabel { background:transparent; border:0; }");
            auto updateAmbientColorControls = [ambientColorButton, ambientColorValue](const QColor &color) {
                // Задаём цвет непосредственно кнопке без селектора по objectName:
                // так стиль не зависит от каскада QSS родительской строки.
                ambientColorButton->setAutoFillBackground(true);
                ambientColorButton->setStyleSheet(QStringLiteral(
                    "QPushButton { background-color: rgb(%1,%2,%3); border:1px solid #718ba5; border-radius:6px; }"
                    "QPushButton:hover { border:2px solid #75baf0; }")
                    .arg(color.red()).arg(color.green()).arg(color.blue()));
                ambientColorValue->setText(color.name().toUpper());
                ambientColorButton->update();
            };
            auto *ambientColorRow = new QWidget;
            ambientColorRow->setObjectName("ambientColorRow");
            ambientColorRow->setAttribute(Qt::WA_StyledBackground, true);
            ambientColorRow->setAutoFillBackground(false);
            ambientColorRow->setStyleSheet("QWidget#ambientColorRow { background:transparent; border:0; }");
            auto *ambientColorRowLayout = new QHBoxLayout(ambientColorRow);
            ambientColorRowLayout->setContentsMargins(0, 0, 0, 0);
            ambientColorRowLayout->setSpacing(10);
            ambientColorRowLayout->addStretch(1);
            ambientColorRowLayout->addWidget(ambientColorValue);
            ambientColorRowLayout->addWidget(ambientColorButton, 0, Qt::AlignRight);
            lightingForm->addRow("Цвет общего освещения", ambientColorRow);

            auto *sunIntensity = new GraphicsDoubleSpinBox;
            sunIntensity->setRange(0.0, 10.0);
            sunIntensity->setSingleStep(0.25);
            sunIntensity->setDecimals(2);
            sunIntensity->setValue(5.0);
            lightingForm->addRow("Яркость солнечного освещения", sunIntensity);
            lightingForm->setAlignment(sunIntensity, Qt::AlignRight);

            auto *sunColorButton = new QPushButton;
            sunColorButton->setMinimumWidth(180);
            sunColorButton->setMinimumHeight(34);
            sunColorButton->setCursor(Qt::PointingHandCursor);
            auto *sunColorValue = new QLabel;
            sunColorValue->setMinimumWidth(110);
            sunColorValue->setTextInteractionFlags(Qt::TextSelectableByMouse);
            QColor sunColor(255, 255, 255);
            auto updateSunColorControls = [sunColorButton, sunColorValue](const QColor &color) {
                // Используем тот же способ оформления, что и для общего освещения:
                // без зависимости от селектора objectName и каскада QSS.
                sunColorButton->setAutoFillBackground(true);
                sunColorButton->setStyleSheet(QStringLiteral(
                    "QPushButton { background-color: rgb(%1,%2,%3); border:1px solid #718ba5; border-radius:6px; }"
                    "QPushButton:hover { border:2px solid #75baf0; }")
                    .arg(color.red()).arg(color.green()).arg(color.blue()));
                sunColorValue->setText(color.name().toUpper());
                sunColorButton->update();
            };
            auto *sunColorRow = new QWidget;
            sunColorRow->setObjectName("sunColorRow");
            sunColorRow->setAttribute(Qt::WA_StyledBackground, true);
            sunColorRow->setAutoFillBackground(false);
            sunColorRow->setStyleSheet("QWidget#sunColorRow { background:transparent; border:0; }");
            sunColorValue->setStyleSheet("QLabel { background:transparent; border:0; }");
            sunColorButton->setObjectName("sunColorButton");
            auto *sunColorRowLayout = new QHBoxLayout(sunColorRow);
            sunColorRowLayout->setContentsMargins(0, 0, 0, 0);
            sunColorRowLayout->setSpacing(10);
            sunColorRowLayout->addStretch(1);
            sunColorRowLayout->addWidget(sunColorValue);
            sunColorRowLayout->addWidget(sunColorButton, 0, Qt::AlignRight);
            lightingForm->addRow("Цвет солнечного освещения", sunColorRow);
            overlayLayout->addWidget(lightingGroup);

            // Параметры схематической карты маршрутов хранятся отдельно от settings.xml.
            auto *routeMapGroup = new QGroupBox("Карта маршрутов");
            routeMapGroup->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
            auto *routeMapForm = new QFormLayout(routeMapGroup);
            auto *switchLength = new GraphicsDoubleSpinBox;
            switchLength->setRange(0.0, 100000.0);
            switchLength->setSingleStep(1.0);
            switchLength->setDecimals(1);
            switchLength->setSuffix(" м");
            switchLength->setValue(35.0);
            routeMapForm->addRow("Длина отрисовки траектории стрелки", switchLength);
            routeMapForm->setAlignment(switchLength, Qt::AlignRight);

            auto *signalRadius = new GraphicsDoubleSpinBox;
            signalRadius->setRange(0.0, 2.5);
            signalRadius->setSingleStep(0.1);
            signalRadius->setDecimals(1);
            signalRadius->setSuffix(" м");
            signalRadius->setValue(2.0);
            routeMapForm->addRow("Радиус у схематического отображения сигналов светофора", signalRadius);
            routeMapForm->setAlignment(signalRadius, Qt::AlignRight);

            auto *signalOffset = new GraphicsDoubleSpinBox;
            signalOffset->setRange(-3.0, 3.0);
            signalOffset->setSingleStep(0.1);
            signalOffset->setDecimals(1);
            signalOffset->setSuffix(" м");
            signalOffset->setValue(2.5);
            routeMapForm->addRow("Смещение схематического отображения сигнала светофора от оси пути", signalOffset);
            routeMapForm->setAlignment(signalOffset, Qt::AlignRight);
            overlayLayout->addWidget(routeMapGroup);
            overlayLayout->addStretch(1);

            const QString overlayXmlPath = QDir(simulatorRoot).filePath("cfg/settings.xml");
            // Файл настроек карты маршрутов всегда находится в cfg симулятора.
            const QString routeMapXmlPath = QDir(simulatorRoot).filePath("cfg/route-map-tcp.xml");
            auto loadOverlayValues = [overlayXmlPath, routeMapXmlPath, profileForward, profileBackward,
                                      sunIntensity, ambientIntensity, sunColorButton, sunColorValue,
                                      ambientColorButton, ambientColorValue, switchLength, signalRadius,
                                      signalOffset, updateSunColorControls, updateAmbientColorControls]() {
                QFile file(overlayXmlPath);
                QString xml;
                if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    xml = QString::fromUtf8(file.readAll());
                    file.close();
                }
                auto readTag = [&xml](const QString &tag) {
                    const QRegularExpression rx(QStringLiteral("<%1\\b[^>]*>([\\s\\S]*?)</%1>").arg(QRegularExpression::escape(tag)));
                    const auto m = rx.match(xml);
                    bool ok = false;
                    const int value = m.hasMatch() ? m.captured(1).trimmed().toInt(&ok) : 4000;
                    return ok ? qBound(0, value, 100000) : 4000;
                };
                profileForward->setValue(readTag("TrainProfileForward"));
                profileBackward->setValue(readTag("TrainProfileBackward"));

                const QRegularExpression intensityRx(QStringLiteral("<SunIntensity\\b[^>]*>([\\s\\S]*?)</SunIntensity>"));
                const auto intensityMatch = intensityRx.match(xml);
                bool intensityOk = false;
                const double intensity = intensityMatch.hasMatch()
                    ? intensityMatch.captured(1).trimmed().toDouble(&intensityOk) : 5.0;
                sunIntensity->setValue(intensityOk ? qBound(0.0, intensity, 10.0) : 5.0);

                const QRegularExpression ambientIntensityRx(QStringLiteral("<AmbientIntensity\\b[^>]*>([\\s\\S]*?)</AmbientIntensity>"));
                const auto ambientIntensityMatch = ambientIntensityRx.match(xml);
                bool ambientIntensityOk = false;
                const double ambientIntensityValue = ambientIntensityMatch.hasMatch()
                    ? ambientIntensityMatch.captured(1).trimmed().toDouble(&ambientIntensityOk) : 0.5;
                ambientIntensity->setValue(ambientIntensityOk ? qBound(0.0, ambientIntensityValue, 10.0) : 0.5);

                // Читаем цвета из XML в нескольких распространённых форматах:
                // нормализованные каналы 0..1, целые RGB 0..255, #RRGGBB,
                // а также значения, разделённые пробелами, запятыми или точкой с запятой.
                auto readColorTag = [&xml](const QString &tag, const QColor &fallback) {
                    const QRegularExpression tagRx(
                        QStringLiteral("<%1\\b[^>]*>([\\s\\S]*?)</%1>")
                            .arg(QRegularExpression::escape(tag)),
                        QRegularExpression::CaseInsensitiveOption);
                    const auto match = tagRx.match(xml);
                    if (!match.hasMatch()) return fallback;

                    const QString raw = match.captured(1).trimmed();
                    const QColor namedColor(raw);
                    if (namedColor.isValid()) return namedColor;

                    QStringList tokens;
                    // В формате с запятыми-разделителями запятая не является
                    // десятичным разделителем; десятичные значения с запятой
                    // поддерживаем, если каналы разделены пробелом/точкой с запятой.
                    if (raw.contains(';')) {
                        tokens = raw.split(';', Qt::SkipEmptyParts);
                    } else if (raw.contains(QRegularExpression(QStringLiteral("\\s")))) {
                        tokens = raw.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
                        for (QString &token : tokens) {
                            token = token.trimmed();
                            while (token.endsWith(',')) token.chop(1);
                        }
                    } else {
                        tokens = raw.split(',', Qt::SkipEmptyParts);
                    }
                    if (tokens.size() != 3) return fallback;

                    double channels[3] = {0.0, 0.0, 0.0};
                    bool allValid = true;
                    for (int i = 0; i < 3; ++i) {
                        QString token = tokens[i].trimmed();
                        if (token.contains(',') && !token.contains('.')) token.replace(',', '.');
                        bool ok = false;
                        channels[i] = token.toDouble(&ok);
                        if (!ok || channels[i] < 0.0 || channels[i] > 255.0) {
                            allValid = false;
                            break;
                        }
                    }
                    if (!allValid) return fallback;

                    const bool normalized = channels[0] <= 1.0 &&
                                            channels[1] <= 1.0 &&
                                            channels[2] <= 1.0;
                    if (normalized) {
                        return QColor::fromRgbF(channels[0], channels[1], channels[2]);
                    }
                    return QColor(qRound(channels[0]), qRound(channels[1]), qRound(channels[2]));
                };

                const QColor color = readColorTag(QStringLiteral("SunColor"), QColor(255, 255, 255));
                sunColorButton->setProperty("sunColor", color);
                updateSunColorControls(color);

                const QColor ambientColor = readColorTag(QStringLiteral("AmbientColor"), QColor(255, 255, 255));
                ambientColorButton->setProperty("ambientColor", ambientColor);
                updateAmbientColorControls(ambientColor);

                QFile routeMapFile(routeMapXmlPath);
                QString routeMapXml;
                if (routeMapFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    routeMapXml = QString::fromUtf8(routeMapFile.readAll());
                    routeMapFile.close();
                }
                auto readRouteMapValue = [&routeMapXml](const QString &tag, double fallback) {
                    const QRegularExpression rx(QStringLiteral("<%1\\b[^>]*>([\\s\\S]*?)</%1>")
                                                .arg(QRegularExpression::escape(tag)));
                    const auto match = rx.match(routeMapXml);
                    bool ok = false;
                    const double value = match.hasMatch()
                        ? match.captured(1).trimmed().replace(',', '.').toDouble(&ok) : fallback;
                    return ok ? value : fallback;
                };
                switchLength->setValue(qBound(0.0, readRouteMapValue("SwitchLength", 35.0), 100000.0));
                signalRadius->setValue(qBound(0.0, readRouteMapValue("SignalRadius", 2.0), 2.5));
                signalOffset->setValue(qBound(-3.0, readRouteMapValue("SignalOffset", 2.5), 3.0));
            };
            QObject::connect(sunColorButton, &QPushButton::clicked, overlayPage,
                [sunColorButton, overlayPage, updateSunColorControls]() {
                    const QColor current = sunColorButton->property("sunColor").value<QColor>();
                    const QColor selected = QColorDialog::getColor(current, overlayPage,
                        "Цвет солнечного освещения");
                    if (!selected.isValid()) return;
                    sunColorButton->setProperty("sunColor", selected);
                    updateSunColorControls(selected);
                });

            QObject::connect(ambientColorButton, &QPushButton::clicked, overlayPage,
                [ambientColorButton, overlayPage, updateAmbientColorControls]() {
                    const QColor current = ambientColorButton->property("ambientColor").value<QColor>();
                    const QColor selected = QColorDialog::getColor(current, overlayPage,
                        "Цвет общего освещения");
                    if (!selected.isValid()) return;
                    ambientColorButton->setProperty("ambientColor", selected);
                    updateAmbientColorControls(selected);
                });

            loadOverlayValues();
            resetCurrentSettings = loadOverlayValues;
            applyCurrentSettings = [overlayXmlPath, routeMapXmlPath, profileForward, profileBackward,
                                    sunIntensity, ambientIntensity, sunColorButton, ambientColorButton,
                                    switchLength, signalRadius, signalOffset, overlayPage, loadOverlayValues]() {
                QFile routeMapInput(routeMapXmlPath);
                if (!routeMapInput.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    QMessageBox::critical(overlayPage, "Карта маршрутов",
                        QString("Не удалось открыть %1 для сохранения.").arg(routeMapXmlPath));
                    return;
                }
                QString routeMapXml = QString::fromUtf8(routeMapInput.readAll());
                routeMapInput.close();
                const QHash<QString, QString> routeMapValues = {
                    {"SwitchLength", QString::number(switchLength->value(), 'f', 1)},
                    {"SignalRadius", QString::number(signalRadius->value(), 'f', 1)},
                    {"SignalOffset", QString::number(signalOffset->value(), 'f', 1)}
                };
                for (auto it = routeMapValues.cbegin(); it != routeMapValues.cend(); ++it) {
                    const QString tag = QRegularExpression::escape(it.key());
                    const QRegularExpression rx(QStringLiteral("(<%1\\b[^>]*>)([\\s\\S]*?)(</%1>)").arg(tag));
                    const auto match = rx.match(routeMapXml);
                    if (match.hasMatch()) {
                        routeMapXml.replace(match.capturedStart(), match.capturedLength(),
                            match.captured(1) + it.value() + match.captured(3));
                    } else {
                        const int rootEnd = routeMapXml.lastIndexOf("</Config>");
                        const QString element = QStringLiteral("\n    <%1>%2</%1>").arg(it.key(), it.value());
                        if (rootEnd >= 0) routeMapXml.insert(rootEnd, element);
                        else routeMapXml += element;
                    }
                }
                QSaveFile routeMapOutput(routeMapXmlPath);
                if (!routeMapOutput.open(QIODevice::WriteOnly | QIODevice::Text) ||
                    routeMapOutput.write(routeMapXml.toUtf8()) < 0 || !routeMapOutput.commit()) {
                    QMessageBox::critical(overlayPage, "Карта маршрутов",
                        QString("Не удалось сохранить %1.").arg(routeMapXmlPath));
                    return;
                }
                QFile input(overlayXmlPath);
                if (!input.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    QMessageBox::critical(overlayPage, "Настройки интерфейса",
                        "Не удалось открыть cfg/settings.xml для сохранения.");
                    return;
                }
                QString xml = QString::fromUtf8(input.readAll());
                input.close();
                const QColor sunColor = sunColorButton->property("sunColor").value<QColor>();
                const QColor ambientColor = ambientColorButton->property("ambientColor").value<QColor>();
                const QHash<QString, QString> values = {
                    {"TrainProfileBackward", QString::number(profileBackward->value())},
                    {"TrainProfileForward", QString::number(profileForward->value())},
                    {"SunIntensity", QString::number(sunIntensity->value(), 'f', 2)},
                    {"AmbientIntensity", QString::number(ambientIntensity->value(), 'f', 2)},
                    {"AmbientColor", QStringLiteral("%1 %2 %3")
                        .arg(ambientColor.redF(), 0, 'f', 3)
                        .arg(ambientColor.greenF(), 0, 'f', 3)
                        .arg(ambientColor.blueF(), 0, 'f', 3)},
                    {"SunColor", QStringLiteral("%1 %2 %3")
                        .arg(sunColor.redF(), 0, 'f', 3)
                        .arg(sunColor.greenF(), 0, 'f', 3)
                        .arg(sunColor.blueF(), 0, 'f', 3)}
                };
                for (auto it = values.cbegin(); it != values.cend(); ++it) {
                    const QString tag = QRegularExpression::escape(it.key());
                    const QRegularExpression rx(QStringLiteral("(<%1\\b[^>]*>)([\\s\\S]*?)(</%1>)").arg(tag));
                    const auto m = rx.match(xml);
                    if (m.hasMatch()) {
                        xml.replace(m.capturedStart(), m.capturedLength(),
                            m.captured(1) + it.value() + m.captured(3));
                    } else {
                        const int rootEnd = xml.lastIndexOf("</Config>");
                        const QString element = QStringLiteral("\n    <%1>%2</%1>").arg(it.key(), it.value());
                        if (rootEnd >= 0) xml.insert(rootEnd, element);
                        else xml += element;
                    }
                }
                QSaveFile output(overlayXmlPath);
                if (!output.open(QIODevice::WriteOnly | QIODevice::Text) ||
                    output.write(xml.toUtf8()) < 0 || !output.commit()) {
                    QMessageBox::critical(overlayPage, "Настройки интерфейса",
                        "Не удалось сохранить параметры освещения и профиля пути.");
                    return;
                }
                // После успешной записи перечитываем значение именно из cfg/settings.xml,
                // чтобы отображаемый цвет всегда соответствовал сохранённой конфигурации.
                loadOverlayValues();
            };
            section = overlayPage;
        } else if (i == 6) {
            // Сетевые настройки: подразделы оформлены так же, как группы на странице графики.
            auto *networkPage = new QWidget;
            networkPage->setObjectName("networkPage");
            networkPage->setStyleSheet(R"(
                QWidget#networkPage { background:transparent; border:0; }
                QScrollArea { background:transparent; border:0; }
                QScrollArea > QWidget > QWidget { background:transparent; }
                QWidget#networkBody { background:transparent; border:0; }
                QGroupBox {
                    background-color:#2b3949;
                    border:1px solid #4b6279;
                    border-radius:8px;
                    margin-top:20px;
                    padding:13px;
                    color:#e7edf5;
                }
                QGroupBox::title {
                    subcontrol-origin:margin;
                    subcontrol-position:top left;
                    left:13px;
                    top:-2px;
                    padding:0 6px;
                    color:#e7edf5;
                    background:transparent;
                }
                QLabel { background:transparent; color:#e7edf5; border:0; }
                QComboBox { background:#202c39; color:#e7edf5; border:1px solid #4b6279; border-radius:5px; padding:5px 8px; }
                QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:0; background:transparent; border-top-right-radius:5px; border-bottom-right-radius:5px; }
                QComboBox::drop-down:hover { background:transparent; }
                
                QComboBox::drop-down:hover { background:transparent; }
                QCheckBox { background:transparent; color:#e7edf5; spacing:8px; }
                QCheckBox::indicator { width:16px; height:16px; border:1px solid #718ba5; border-radius:4px; background:#202c39; }
                QCheckBox::indicator:checked { background:#202c39; border:1px solid #75baf0; }
                QCheckBox::indicator:unchecked:hover { border:1px solid #9bcdf4; background:#30465c; }
                QScrollBar:vertical { background:transparent; width:10px; margin:3px 1px 3px 3px; border-radius:5px; }
                QScrollBar::handle:vertical { background:#526b84; min-height:32px; border-radius:5px; }
                QScrollBar::handle:vertical:hover { background:#7298bc; }
                QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }
                QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background:transparent; }
                QScrollBar:horizontal { background:transparent; height:10px; border-radius:5px; }
                QScrollBar::handle:horizontal { background:#526b84; min-width:32px; border-radius:5px; }
                QScrollBar::handle:horizontal:hover { background:#7298bc; }
                QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width:0; }
            )");

            auto *networkLayout = new QVBoxLayout(networkPage);
            networkLayout->setContentsMargins(0, 0, 0, 0);
            networkLayout->setSpacing(10);

            auto *networkScroll = new QScrollArea;
            networkScroll->setWidgetResizable(true);
            networkScroll->setFrameShape(QFrame::NoFrame);
            networkScroll->setAttribute(Qt::WA_StyledBackground);
            networkScroll->setAutoFillBackground(false);
            networkScroll->viewport()->setAutoFillBackground(false);
            networkScroll->viewport()->setStyleSheet("background:transparent; border:0;");

            auto *networkBody = new QWidget;
            networkBody->setObjectName("networkBody");
            auto *networkBodyLayout = new QVBoxLayout(networkBody);
            networkBodyLayout->setContentsMargins(2, 2, 8, 2);
            networkBodyLayout->setSpacing(18);

            auto createNetworkPanel = [networkBodyLayout](const QString &title, const QString &objectName) {
                auto *group = new QGroupBox(title);
                group->setObjectName(objectName);
                group->setAttribute(Qt::WA_StyledBackground, true);
                group->setAutoFillBackground(true);
                group->setStyleSheet(R"(
                    QGroupBox {
                        background-color:#2b3949;
                        border:1px solid #4b6279;
                        border-radius:8px;
                        margin-top:20px;
                        padding:13px;
                        color:#e7edf5;
                    }
                    QGroupBox::title {
                        subcontrol-origin:margin;
                        subcontrol-position:top left;
                        left:13px;
                        top:-2px;
                        padding:0 6px;
                        color:#e7edf5;
                        background:transparent;
                    }
                    QLabel, QCheckBox { background:transparent; color:#e7edf5; border:0; }
                )");
                auto *groupLayout = new QVBoxLayout(group);
                groupLayout->setContentsMargins(8, 8, 8, 8);
                groupLayout->setSpacing(10);
                networkBodyLayout->addWidget(group);
                return group;
            };

            auto *updatesGroup = createNetworkPanel("Обновления", "networkUpdatesPanel");
            auto *updatesLayout = qobject_cast<QVBoxLayout *>(updatesGroup->layout());
            auto *autoUpdates = new GraphicsCheckBox("Проверять наличие обновлений автоматически");
            // Настройка автоматической проверки хранится в launcher_settings.xml.
            {
                QFile configFile(launcherConfigPath);
                QString configXml;
                if (configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    configXml = QString::fromUtf8(configFile.readAll());
                    configFile.close();
                }
                const QString autoCheck = ConfigXml::readXmlSectionValue(
                    configXml, "Launcher_settings", "AutomaticUpdateCheck", "1").trimmed();
                autoUpdates->setChecked(autoCheck != "0");
            }
            updatesLayout->addWidget(autoUpdates);

            auto *downloadGroup = createNetworkPanel("Загрузка", "networkDownloadPanel");
            auto *downloadLayout = qobject_cast<QVBoxLayout *>(downloadGroup->layout());
            auto *downloadRow = new QHBoxLayout;
            downloadRow->setSpacing(14);
            auto *downloadLabel = new QLabel("Источник загрузки");
            auto *downloadServer = new GraphicsComboBox;
            downloadServer->addItems({"GitHub", "Codeberg"});
            downloadServer->setCurrentIndex(0);
            downloadServer->setMinimumHeight(34);
            // Источник релизов симулятора, дополнений и инструментов хранится в launcher_settings.xml.
            {
                QFile configFile(launcherConfigPath);
                QString configXml;
                if (configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    configXml = QString::fromUtf8(configFile.readAll());
                    configFile.close();
                }
                const QString sourceCode = ConfigXml::readXmlSectionValue(
                    configXml, "Launcher_settings", "DownloadServer", "github").trimmed().toLower();
                downloadServer->setCurrentIndex(sourceCode == "codeberg" ? 1 : 0);
            }
            downloadRow->addWidget(downloadLabel);
            downloadRow->addStretch(1);
            downloadRow->addWidget(downloadServer);
            downloadLayout->addLayout(downloadRow);

            // Авторизация системного HTTP-прокси для запросов к GitHub/Codeberg.
            auto *proxyGroup = createNetworkPanel("Прокси-сервер", "networkProxyPanel");
            auto *proxyLayout = qobject_cast<QVBoxLayout *>(proxyGroup->layout());
            auto *useProxyCheck = new GraphicsCheckBox("Использовать proxy-сервер");
            QSettings proxySettings;
            const bool proxyEnabledInitially = proxySettings.value("Network/UseSystemProxy", false).toBool();
            useProxyCheck->setChecked(proxyEnabledInitially);
            proxyLayout->addWidget(useProxyCheck);

            auto readProxySecret = []() -> QByteArray {
#ifdef Q_OS_WIN
                QSettings settings;
                const QByteArray encrypted = settings.value("Network/ProxyCredentials").toByteArray();
                if (encrypted.isEmpty()) return {};
                DATA_BLOB input{}; input.pbData = reinterpret_cast<BYTE *>(const_cast<char *>(encrypted.constData()));
                input.cbData = static_cast<DWORD>(encrypted.size());
                DATA_BLOB output{};
                if (!CryptUnprotectData(&input, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &output)) return {};
                QByteArray plain(reinterpret_cast<const char *>(output.pbData), static_cast<int>(output.cbData));
                LocalFree(output.pbData);
                return plain;
#else
                return {};
#endif
            };
            auto saveProxySecret = [](const QByteArray &plain) -> bool {
#ifdef Q_OS_WIN
                DATA_BLOB input{}; input.pbData = reinterpret_cast<BYTE *>(const_cast<char *>(plain.constData()));
                input.cbData = static_cast<DWORD>(plain.size());
                DATA_BLOB output{};
                if (!CryptProtectData(&input, L"RRS Launcher proxy credentials", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &output)) return false;
                QByteArray encrypted(reinterpret_cast<const char *>(output.pbData), static_cast<int>(output.cbData));
                LocalFree(output.pbData);
                QSettings settings;
                settings.setValue("Network/ProxyCredentials", encrypted);
                settings.sync();
                return settings.status() == QSettings::NoError;
#else
                Q_UNUSED(plain);
                return false;
#endif
            };
            auto openProxyCredentialsDialog = [proxyGroup, readProxySecret, saveProxySecret]() -> bool {
                QDialog dialog(proxyGroup);
                dialog.setWindowTitle("Параметры proxy-сервера");
                dialog.setModal(true);
                dialog.setMinimumWidth(420);
                dialog.setStyleSheet(R"(
                    QDialog { background:#263443; color:#e7edf5; }
                    QLabel { color:#e7edf5; background:transparent; }
                    QLineEdit {
                        background:#202c39; color:#ffffff;
                        border:1px solid #718ba5; border-radius:6px;
                        padding:7px 9px; min-height:22px;
                        selection-background-color:#286da6;
                    }
                    QLineEdit:hover { border-color:#83b5df; }
                    QLineEdit:focus { border:1px solid #69aee5; }
                    QPushButton {
                        background:#35465a; color:#eaf2fb;
                        border:1px solid #607b98; border-radius:6px;
                        padding:7px 14px; min-height:20px;
                    }
                    QPushButton:hover { background:#3b5874; border-color:#83b5df; }
                )");
                auto *layout = new QVBoxLayout(&dialog);
                layout->setContentsMargins(16, 16, 16, 12);
                layout->setSpacing(12);
                auto *form = new QFormLayout;
                form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
                form->setHorizontalSpacing(14);
                form->setVerticalSpacing(10);
                form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
                auto *loginEdit = new QLineEdit;
                loginEdit->setMinimumHeight(36);
                loginEdit->setPlaceholderText("Введите логин");
                auto *passwordEdit = new QLineEdit;
                passwordEdit->setMinimumHeight(36);
                passwordEdit->setPlaceholderText("Введите пароль");
                passwordEdit->setEchoMode(QLineEdit::Password);
                const QByteArray saved = readProxySecret();
                const int savedSeparator = saved.indexOf('\n');
                if (savedSeparator >= 0) {
                    loginEdit->setText(QString::fromUtf8(saved.left(savedSeparator)));
                    passwordEdit->setText(QString::fromUtf8(saved.mid(savedSeparator + 1)));
                } else if (!saved.isEmpty()) {
                    loginEdit->setText(QString::fromUtf8(saved));
                }
                form->addRow("Логин", loginEdit);
                form->addRow("Пароль", passwordEdit);
                layout->addLayout(form);
                auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
                buttons->button(QDialogButtonBox::Save)->setText("Сохранить");
                buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");
                layout->addWidget(buttons);
                dialog.resize(460, 190);
                QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
                QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
                if (dialog.exec() != QDialog::Accepted) return false;
                const QByteArray credentials = loginEdit->text().toUtf8() + '\n' + passwordEdit->text().toUtf8();
                if (!saveProxySecret(credentials)) {
                    QMessageBox::warning(proxyGroup, "Прокси-сервер", "Не удалось безопасно сохранить учётные данные прокси.");
                    return false;
                }
                return true;
            };
            QObject::connect(useProxyCheck, &QCheckBox::toggled, proxyGroup,
                [useProxyCheck, openProxyCredentialsDialog](bool checked) {
                    if (checked && !openProxyCredentialsDialog()) {
                        QSignalBlocker blocker(useProxyCheck);
                        useProxyCheck->setChecked(false);
                    }
                    QSettings settings;
                    settings.setValue("Network/UseSystemProxy", useProxyCheck->isChecked());
                    settings.sync();
                });

            auto *multiplayerGroup = createNetworkPanel("Мультиплеер", "networkMultiplayerPanel");
            auto *multiplayerLayout = qobject_cast<QVBoxLayout *>(multiplayerGroup->layout());
            auto *hideServerAddress = new GraphicsCheckBox("Скрывать ip-адрес при проведения мультиплеера");
            const QString multiplayerSettingsXmlPath = QDir(simulatorRoot).filePath("cfg/settings.xml");
            auto loadHideServerAddress = [multiplayerSettingsXmlPath, hideServerAddress]() {
                QFile file(multiplayerSettingsXmlPath);
                QString xml;
                if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    xml = QString::fromUtf8(file.readAll());
                    file.close();
                }
                const QRegularExpression rx(QStringLiteral("<ShowServerAddr\\b[^>]*>([\\s\\S]*?)</ShowServerAddr>"));
                const auto match = rx.match(xml);
                // В settings.xml: 0 означает скрывать адрес (галочка включена), 1 — показывать.
                hideServerAddress->setChecked(match.hasMatch() && match.captured(1).trimmed() == "0");
            };
            loadHideServerAddress();
            multiplayerLayout->addWidget(hideServerAddress);

            networkBodyLayout->addStretch(1);
            networkScroll->setWidget(networkBody);
            networkLayout->addWidget(networkScroll, 1);

            resetCurrentSettings = [autoUpdates, downloadServer, loadHideServerAddress, launcherConfigPath, useProxyCheck] {
                QFile configFile(launcherConfigPath);
                QString configXml;
                if (configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    configXml = QString::fromUtf8(configFile.readAll());
                    configFile.close();
                }
                const QString autoCheck = ConfigXml::readXmlSectionValue(configXml, "Launcher_settings", "AutomaticUpdateCheck", "1").trimmed();
                const QString sourceCode = ConfigXml::readXmlSectionValue(configXml, "Launcher_settings", "DownloadServer", "github").trimmed().toLower();
                autoUpdates->setChecked(autoCheck != "0");
                downloadServer->setCurrentIndex(sourceCode == "codeberg" ? 1 : 0);
                QSettings proxySettings;
                useProxyCheck->setChecked(proxySettings.value("Network/UseSystemProxy", false).toBool());
                loadHideServerAddress();
            };
            applyCurrentSettings = [autoUpdates, downloadServer, hideServerAddress, launcherConfigPath, downloadGroup, multiplayerSettingsXmlPath] {
                const QString sourceCode = downloadServer->currentIndex() == 1 ? "codeberg" : "github";
                QHash<QString, QString> values;
                values.insert("AutomaticUpdateCheck", autoUpdates->isChecked() ? "1" : "0");
                values.insert("DownloadServer", sourceCode);
                QString error;
                if (!ConfigXml::writeLauncherSettings(launcherConfigPath, values, &error)) {
                    QMessageBox::warning(downloadGroup, "Настройки Launcher", error);
                    return;
                }

                // settings.xml может отсутствовать, если симулятор ещё не установлен.
                // Это не должно мешать сохранению темы и источника загрузки Launcher.
                if (!QFileInfo::exists(multiplayerSettingsXmlPath))
                    return;
                QFile input(multiplayerSettingsXmlPath);
                if (!input.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    QMessageBox::warning(downloadGroup, "Настройки мультиплеера",
                                         QString("Не удалось открыть cfg/settings.xml: %1").arg(input.errorString()));
                    return;
                }
                QString xml = QString::fromUtf8(input.readAll());
                input.close();
                const QString storedValue = hideServerAddress->isChecked() ? "0" : "1";
                const QRegularExpression tagRx(QStringLiteral("(<ShowServerAddr\\b[^>]*>)([\\s\\S]*?)(</ShowServerAddr>)"));
                const auto tagMatch = tagRx.match(xml);
                if (tagMatch.hasMatch()) {
                    xml.replace(tagMatch.capturedStart(), tagMatch.capturedLength(),
                                tagMatch.captured(1) + storedValue + tagMatch.captured(3));
                } else {
                    const int rootEnd = xml.lastIndexOf("</Config>");
                    const QString element = QStringLiteral("\n    <ShowServerAddr>%1</ShowServerAddr>").arg(storedValue);
                    if (rootEnd >= 0) xml.insert(rootEnd, element);
                    else xml += element;
                }
                QSaveFile output(multiplayerSettingsXmlPath);
                if (!output.open(QIODevice::WriteOnly | QIODevice::Text) ||
                    output.write(xml.toUtf8()) != xml.toUtf8().size() || !output.commit()) {
                    QMessageBox::warning(downloadGroup, "Настройки мультиплеера",
                                         QString("Не удалось сохранить ShowServerAddr в cfg/settings.xml: %1").arg(output.errorString()));
                }
            };
            section = networkPage;
        } else {
            section = new QWidget;
            auto *sectionLayout = new QVBoxLayout(section);
            sectionLayout->setContentsMargins(0, 0, 0, 0);
            auto *description = new QLabel(settingsDescriptions[i]);
            description->setObjectName("muted");
            description->setAlignment(Qt::AlignCenter);
            sectionLayout->addStretch(1);
            sectionLayout->addWidget(description);
            sectionLayout->addStretch(1);
            resetCurrentSettings = [] {};
            applyCurrentSettings = [] {};
        }
        settingsStack->addWidget(section);
        resetActions.append(resetCurrentSettings);
        applyActions.append(applyCurrentSettings);
        // Обработчик перехода подключается ниже, когда готов общий контроль изменений.
        if (i == 0) nav->setChecked(true);
    }
    // Явно оставляем выбранным только первый видимый раздел настроек.
    for (QAbstractButton *button : settingsButtonGroup->buttons())
        button->setChecked(false);
    if (settingsButtonGroup->button(0))
        settingsButtonGroup->button(0)->setChecked(true);
    settingsStack->setCurrentIndex(0);
    // Плашка «Освещение» размещается внутри прокручиваемой области
    // графических настроек, на одном уровне с остальными QGroupBox.
    if (lightingGroupForGraphicsPage && graphicsBodyLayoutForLighting) {
        graphicsBodyLayoutForLighting->addWidget(lightingGroupForGraphicsPage);
    }

    // Объединяем язык и тему в одну плашку на странице «Основное».
    // Переносим сами QLabel/QComboBox, а не внутренние QLayout: повторное
    // присоединение вложенных layout из старых QGroupBox приводило к потере
    // виджета выбора языка при уничтожении исходной панели.
    if (settingsStack->count() >= 5) {
        QWidget *mainPage = settingsStack->widget(0);
        QWidget *languageWrapper = settingsStack->widget(1);
        QWidget *appearanceWrapper = settingsStack->widget(2);
        auto *mainLayout = qobject_cast<QVBoxLayout *>(mainPage->layout());
        auto *languagePanel = languageWrapper->findChild<QGroupBox *>("languagePanel");
        auto *appearancePanel = appearanceWrapper->findChild<QGroupBox *>("appearanceLauncherPanel");

        auto *combinedPanel = new QGroupBox("Оформление лаунчера", mainPage);
        combinedPanel->setObjectName("combinedAppearancePanel");
        combinedPanel->setAttribute(Qt::WA_StyledBackground, true);
        combinedPanel->setAutoFillBackground(true);
        auto *combinedLayout = new QVBoxLayout(combinedPanel);
        combinedLayout->setContentsMargins(8, 10, 8, 8);
        combinedLayout->setSpacing(10);

        auto moveComboRow = [combinedPanel, combinedLayout](QGroupBox *sourcePanel) {
            if (!sourcePanel) return;
            const auto labels = sourcePanel->findChildren<QLabel *>(QString(), Qt::FindChildrenRecursively);
            auto *combo = sourcePanel->findChild<QComboBox *>(QString(), Qt::FindChildrenRecursively);
            if (!combo || labels.isEmpty()) return;

            // В панели ровно одна строка управления. Переподчиняем оба виджета
            // до удаления старого QGroupBox, сохраняя исходные QObject и сигналы.
            QLabel *label = labels.first();
            label->setParent(combinedPanel);
            combo->setParent(combinedPanel);

            auto *row = new QHBoxLayout;
            row->setSpacing(14);
            row->addWidget(label);
            row->addStretch(1);
            row->addWidget(combo);
            combinedLayout->addLayout(row);
        };

        moveComboRow(languagePanel);
        moveComboRow(appearancePanel);

        // Режим обзора подвижных единиц находится в той же плашке,
        // что и тема/язык, и сохраняется в launcher_settings.xml.
        unitOverviewCombo = new MainSettingsComboBox(combinedPanel);
        unitOverviewCombo->addItems({"3D-модель", "Галерея"});
        unitOverviewCombo->setMinimumHeight(34);
        QString overviewConfigXml;
        QFile overviewConfigFile(launcherConfigPath);
        if (overviewConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            overviewConfigXml = QString::fromUtf8(overviewConfigFile.readAll());
            overviewConfigFile.close();
        }
        const QString savedOverviewMode = ConfigXml::readXmlSectionValue(
            overviewConfigXml, "Launcher_settings", "UnitOverviewMode", "3d").trimmed().toLower();
        unitOverviewCombo->setCurrentIndex(savedOverviewMode == "gallery" ? 1 : 0);
        auto *overviewRow = new QHBoxLayout;
        overviewRow->setSpacing(14);
        auto *overviewLabel = new QLabel("Обзор подвижных единиц", combinedPanel);
        overviewLabel->setAutoFillBackground(false);
        overviewLabel->setAttribute(Qt::WA_StyledBackground, false);
        overviewLabel->setStyleSheet("background:transparent; color:#e7edf5; border:0; padding:0;");
        overviewRow->addWidget(overviewLabel);
        overviewRow->addStretch(1);
        overviewRow->addWidget(unitOverviewCombo);
        combinedLayout->addLayout(overviewRow);

        if (mainLayout) {
            const int stretchIndex = qMax(0, mainLayout->count() - 1);
            mainLayout->insertWidget(stretchIndex, combinedPanel);
        }
        if (languagePanel) languagePanel->deleteLater();
        if (appearancePanel) appearancePanel->deleteLater();

        // Сохраняем внутренние индексы стека; отдельные пункты «Язык» и «Внешний вид» скрываем.
        if (settingsButtonGroup->button(1)) settingsButtonGroup->button(1)->hide();
        if (settingsButtonGroup->button(2)) settingsButtonGroup->button(2)->hide();

        const auto launchReset = resetActions.value(0);
        const auto languageReset = resetActions.value(1);
        const auto appearanceReset = resetActions.value(2);
        resetActions[0] = [launchReset, languageReset, appearanceReset] {
            if (launchReset) launchReset();
            if (languageReset) languageReset();
            if (appearanceReset) appearanceReset();
        };
        const auto launchApply = applyActions.value(0);
        const auto languageApply = applyActions.value(1);
        const auto appearanceApply = applyActions.value(2);
        applyActions[0] = [launchApply, languageApply, appearanceApply] {
            if (launchApply) launchApply();
            if (languageApply) languageApply();
            if (appearanceApply) appearanceApply();
        };
    }

    // Унифицируем все плашки настроек: одинаковая ширина, фон, рамка,
    // скругление, отступы и оформление заголовка независимо от раздела.
    const QString settingsGroupBoxStyle = R"(
        QGroupBox {
            background-color:#2b3949;
            border:1px solid #4b6279;
            border-radius:8px;
            margin-top:20px;
            padding:13px;
            color:#e7edf5;
        }
        QGroupBox::title {
            subcontrol-origin:margin;
            subcontrol-position:top left;
            left:13px;
            top:-2px;
            padding:0 6px;
            color:#e7edf5;
            background:transparent;
        }
    )";
    for (int pageIndex = 0; pageIndex < settingsStack->count(); ++pageIndex) {
        QWidget *settingsSection = settingsStack->widget(pageIndex);
        if (!settingsSection) continue;
        const auto groups = settingsSection->findChildren<QGroupBox *>();
        for (QGroupBox *group : groups) {
            group->setMinimumWidth(0);
            group->setMaximumWidth(QWIDGETSIZE_MAX);
            group->setSizePolicy(QSizePolicy::Expanding, group->sizePolicy().verticalPolicy());
            group->setAttribute(Qt::WA_StyledBackground, true);
            group->setStyleSheet(settingsGroupBoxStyle);
        }
    }

    // Единый контроль несохранённых изменений для всех вкладок настроек.
    // Снимок хранит значения элементов управления, а не только графической страницы.
    auto widgetValue = [](QWidget *w) -> QVariant {
        if (auto *v = qobject_cast<QCheckBox *>(w)) return v->isChecked();
        if (auto *v = qobject_cast<QComboBox *>(w)) return v->currentIndex();
        if (auto *v = qobject_cast<QSpinBox *>(w)) return v->value();
        if (auto *v = qobject_cast<QDoubleSpinBox *>(w)) return v->value();
        if (auto *v = qobject_cast<QLineEdit *>(w)) return v->text();
        if (auto *v = qobject_cast<QDateEdit *>(w)) return v->date();
        if (auto *v = qobject_cast<QTimeEdit *>(w)) return v->time();
        if (auto *v = qobject_cast<QSlider *>(w)) return v->value();
        // Цветовые кнопки освещения хранят выбранный QColor в dynamic property.
        // Включаем его в общий снимок настроек так же, как значения spinbox и checkbox.
        if (auto *v = qobject_cast<QPushButton *>(w)) {
            const QString name = v->objectName();
            if (name == QStringLiteral("sunColorButton") || name == QStringLiteral("ambientColorButton")) {
                const QVariant color = v->property(name == QStringLiteral("sunColorButton")
                                                   ? "sunColor" : "ambientColor");
                if (color.canConvert<QColor>() && color.value<QColor>().isValid()) return color.value<QColor>();
            }
        }
        return {};
    };
    auto setWidgetValue = [](QWidget *w, const QVariant &value) {
        if (auto *v = qobject_cast<QCheckBox *>(w)) v->setChecked(value.toBool());
        else if (auto *v = qobject_cast<QComboBox *>(w)) v->setCurrentIndex(value.toInt());
        else if (auto *v = qobject_cast<QSpinBox *>(w)) v->setValue(value.toInt());
        else if (auto *v = qobject_cast<QDoubleSpinBox *>(w)) v->setValue(value.toDouble());
        else if (auto *v = qobject_cast<QLineEdit *>(w)) v->setText(value.toString());
        else if (auto *v = qobject_cast<QDateEdit *>(w)) v->setDate(value.toDate());
        else if (auto *v = qobject_cast<QTimeEdit *>(w)) v->setTime(value.toTime());
        else if (auto *v = qobject_cast<QSlider *>(w)) v->setValue(value.toInt());
        else if (auto *v = qobject_cast<QPushButton *>(w)) {
            const QString name = v->objectName();
            if (name == QStringLiteral("sunColorButton") || name == QStringLiteral("ambientColorButton")) {
                const QColor color = value.value<QColor>();
                if (!color.isValid()) return;
                v->setProperty(name == QStringLiteral("sunColorButton") ? "sunColor" : "ambientColor", color);
                v->setAutoFillBackground(true);
                v->setStyleSheet(QStringLiteral(
                    "QPushButton { background-color: rgb(%1,%2,%3); border:1px solid #718ba5; border-radius:6px; }"
                    "QPushButton:hover { border:2px solid #75baf0; }")
                    .arg(color.red()).arg(color.green()).arg(color.blue()));
                if (v->parentWidget()) {
                    const auto labels = v->parentWidget()->findChildren<QLabel *>(QString(), Qt::FindDirectChildrenOnly);
                    for (QLabel *label : labels) label->setText(color.name().toUpper());
                }
                v->update();
            }
        }
    };
    using SettingsSnapshot = QHash<QWidget *, QVariant>;
    auto captureSettings = [settingsStack, widgetValue]() {
        SettingsSnapshot snapshot;
        const auto widgets = settingsStack->findChildren<QWidget *>();
        for (QWidget *w : widgets) {
            const QVariant value = widgetValue(w);
            if (value.isValid()) snapshot.insert(w, value);
        }
        return snapshot;
    };
    auto settingsBaseline = std::make_shared<SettingsSnapshot>(captureSettings());
    auto settingsHaveUnsavedChanges = [captureSettings, settingsBaseline]() {
        return captureSettings() != *settingsBaseline;
    };
    auto discardAllSettings = [settingsStack, settingsBaseline, captureSettings, setWidgetValue, &reloadGraphicsSettings]() {
        for (auto it = settingsBaseline->cbegin(); it != settingsBaseline->cend(); ++it)
            if (it.key()) setWidgetValue(it.key(), it.value());
        if (reloadGraphicsSettings) reloadGraphicsSettings();
        *settingsBaseline = captureSettings();
    };
    auto applyAllSettings = [applyActions, settingsBaseline, captureSettings,
                             graphicsHasUnsavedChanges, saveGraphicsSettings]() {
        // Страница «Главное» уже объединяет настройки запуска, языка и оформления.
        // Графику сохраняем отдельно, чтобы не потерять результат проверки записи XML.
        if (graphicsHasUnsavedChanges() && !saveGraphicsSettings()) return false;
        if (applyActions.size() > 0 && applyActions[0]) applyActions[0]();
        if (applyActions.size() > 4 && applyActions[4]) applyActions[4]();
        // Сеть — шестой раздел настроек (индекс 5): сохраняем источник загрузки
        // и флаг автоматической проверки вместе с остальными настройками.
        if (applyActions.size() > 5 && applyActions[5]) applyActions[5]();
        // Раздел «Сеть» имеет индекс 6. Ранее его apply-action не вызывался,
        // поэтому выбранный источник загрузки оставался только в интерфейсе.
        if (applyActions.size() > 6 && applyActions[6]) applyActions[6]();
        *settingsBaseline = captureSettings();
        return true;
    };
    auto confirmSettingsLeave = [&window, settingsHaveUnsavedChanges, applyAllSettings, discardAllSettings]() {
        if (!settingsHaveUnsavedChanges()) return true;
        QMessageBox prompt(&window);
        prompt.setWindowTitle("Несохранённые изменения");
        prompt.setText("Есть несохранённые изменения. Сохранить их перед переходом?");
        prompt.setIcon(QMessageBox::Warning);
        auto *save = prompt.addButton("Сохранить", QMessageBox::AcceptRole);
        auto *discard = prompt.addButton("Не сохранять", QMessageBox::DestructiveRole);
        prompt.addButton("Отмена", QMessageBox::RejectRole);
        prompt.exec();
        if (prompt.clickedButton() == save) {
            return applyAllSettings();
        }
        if (prompt.clickedButton() == discard) {
            discardAllSettings();
            return true;
        }
        return false;
    };

    for (int i = 0; i < settingsButtonGroup->buttons().size(); ++i) {
        auto *navButton = qobject_cast<QPushButton *>(settingsButtonGroup->button(i));
        if (!navButton) continue;
        QObject::connect(navButton, &QPushButton::clicked, settingsStack,
                         [settingsStack, settingsButtonGroup, navButton, i, confirmSettingsLeave]() {
            const int current = settingsStack->currentIndex();
            if (current != i && !confirmSettingsLeave()) {
                if (settingsButtonGroup->button(current))
                    settingsButtonGroup->button(current)->setChecked(true);
                return;
            }
            settingsStack->setCurrentIndex(i);
        });
    }

    auto *sharedButtonsRow = new QHBoxLayout;
    sharedButtonsRow->setContentsMargins(2, 8, 8, 2);
    sharedButtonsRow->setSpacing(8);
    sharedButtonsRow->addStretch(1);
    auto *applyShared = new QPushButton("Применить");
    applyShared->setObjectName("primary");
    sharedButtonsRow->addWidget(applyShared);
    settingsContentLayout->addWidget(settingsStack, 1);
    settingsContentLayout->addLayout(sharedButtonsRow);
    QObject::connect(applyShared, &QPushButton::clicked, settingsPage,
                     [applyAllSettings] {
        // «Применить» только записывает значения в конфигурационные файлы.
        // Перекраска, repolish, смена страниц и обновление виджетов здесь запрещены.
        applyAllSettings();
    });
    settingsLayout->addWidget(settingsNavPanel);
    settingsLayout->addWidget(settingsContentPanel, 1);
    // Документация: список PDF с открытием во внешней программе Windows.
    auto *documentationPage = new QWidget;
    documentationPage->setStyleSheet("QWidget { background:transparent; }");
    auto *documentationLayout = new QVBoxLayout(documentationPage);
    // Совпадает с внешними отступами главной панели страницы «Инструменты».
    documentationLayout->setContentsMargins(4, 4, 4, 4);
    documentationLayout->setSpacing(10);
    auto *documentationPanel = makePanel();
    documentationPanel->setObjectName("documentationPanel");
    documentationPanel->setFocusPolicy(Qt::NoFocus);
    documentationPanel->setAttribute(Qt::WA_StyledBackground, true);
    documentationPanel->setStyleSheet(R"(
        QFrame#documentationPanel,
        QFrame#documentationPanel:hover,
        QFrame#documentationPanel:focus,
        QFrame#documentationPanel:pressed {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #263241,stop:1 #202a36);
            border:1px solid #465c73;
            border-radius:9px;
            outline:0;
        }
    )");
    auto *documentationPanelLayout = new QVBoxLayout(documentationPanel);
    documentationPanelLayout->setContentsMargins(16, 14, 16, 16);
    documentationPanelLayout->setSpacing(10);

    auto *documentationHeader = new QHBoxLayout;
    documentationHeader->addWidget(heading("Документация"));
    documentationHeader->addStretch(1);
    documentationPanelLayout->addLayout(documentationHeader);

    auto *documentationHint = new QLabel("PDF-документы открываются в установленной в Windows программе.");
    documentationHint->setStyleSheet("color:#9fb1c6;");
    documentationPanelLayout->addWidget(documentationHint);

    auto *documentationScroll = new QScrollArea;
    documentationScroll->setWidgetResizable(true);
    documentationScroll->setFrameShape(QFrame::NoFrame);
    documentationScroll->setStyleSheet("QScrollArea { background:transparent; border:0; }");
    auto *documentationList = new QWidget;
    auto *documentationListLayout = new QVBoxLayout(documentationList);
    documentationListLayout->setContentsMargins(2, 2, 8, 2);
    documentationListLayout->setSpacing(8);
    documentationScroll->setWidget(documentationList);
    documentationPanelLayout->addWidget(documentationScroll, 1);

    auto refreshDocumentation = std::make_shared<std::function<void()>>();
    *refreshDocumentation = [documentationListLayout, documentationList, documentationPage, simulatorRoot]() {
        while (QLayoutItem *item = documentationListLayout->takeAt(0)) {
            if (QWidget *widget = item->widget()) widget->deleteLater();
            delete item;
        }

        const QString folder = QDir(simulatorRoot).filePath("docs");
        if (!QDir(folder).exists()) {
            auto *emptyLabel = new QLabel("В папке docs симулятора PDF-документы не найдены.");
            emptyLabel->setAlignment(Qt::AlignCenter);
            emptyLabel->setStyleSheet("color:#9fb1c6; padding:24px;");
            documentationListLayout->addWidget(emptyLabel);
            documentationListLayout->addStretch(1);
            return;
        }

        const QString absoluteFolder = QDir(folder).absolutePath();
        QDirIterator it(folder, QStringList() << "*.pdf" << "*.PDF",
                        QDir::Files, QDirIterator::Subdirectories);
        QFileInfoList files;
        while (it.hasNext()) files.append(QFileInfo(it.next()));
        std::sort(files.begin(), files.end(), [](const QFileInfo &left, const QFileInfo &right) {
            return QString::localeAwareCompare(left.fileName(), right.fileName()) < 0;
        });

        for (const QFileInfo &documentInfo : files) {
            auto *documentCard = new QFrame;
            documentCard->setObjectName("panel");
            auto *documentRow = new QHBoxLayout(documentCard);
            documentRow->setContentsMargins(12, 9, 12, 9);
            documentRow->setSpacing(12);
            auto *documentIcon = new QLabel("PDF");
            documentIcon->setAlignment(Qt::AlignCenter);
            documentIcon->setFixedSize(46, 42);
            documentIcon->setStyleSheet("background:#49343a; color:#ffb4b4; border:1px solid #80545a; border-radius:7px; font-weight:700;");
            auto *documentText = new QVBoxLayout;
            auto *documentTitle = new QLabel(documentInfo.completeBaseName());
            QFont documentTitleFont = documentTitle->font();
            documentTitleFont.setBold(true);
            documentTitle->setFont(documentTitleFont);
            auto *documentFilename = new QLabel(documentInfo.filePath().mid(absoluteFolder.size() + 1));
            documentFilename->setStyleSheet("color:#9fb1c6; font-size:9pt;");
            documentText->addWidget(documentTitle);
            documentText->addWidget(documentFilename);
            documentRow->addWidget(documentIcon);
            documentRow->addLayout(documentText, 1);
            auto *openDocumentButton = new QPushButton("Открыть");
            openDocumentButton->setObjectName("documentationOpenButton");
            openDocumentButton->setEnabled(true);
            openDocumentButton->setCursor(Qt::PointingHandCursor);
            openDocumentButton->setFocusPolicy(Qt::NoFocus);
            openDocumentButton->setMinimumSize(118, 38);
            // Локальный стиль не позволяет общим стилям темы сделать подпись кнопки
            // малоконтрастной или визуально похожей на отключённую.
            openDocumentButton->setStyleSheet(R"(
                QPushButton#documentationOpenButton {
                    background-color:#287fbd;
                    color:#ffffff;
                    border:1px solid #78b9e8;
                    border-radius:7px;
                    padding:8px 18px;
                    font-weight:700;
                }
                QPushButton#documentationOpenButton:hover {
                    background-color:#43a5e8;
                    color:#ffffff;
                    border:1px solid #b5e0ff;
                }
                QPushButton#documentationOpenButton:pressed {
                    background-color:#155b91;
                    color:#ffffff;
                    border:1px solid #8bcaff;
                }
                QPushButton#documentationOpenButton:disabled {
                    background-color:#354454;
                    color:#d5e0eb;
                    border:1px solid #71869b;
                }
            )");
            const QString documentPath = documentInfo.absoluteFilePath();
            QObject::connect(openDocumentButton, &QPushButton::clicked, documentationPage,
                             [documentPath, documentationPage] {
                if (!QDesktopServices::openUrl(QUrl::fromLocalFile(documentPath))) {
                    QMessageBox::warning(documentationPage, "Документация",
                                         "Не удалось открыть документ:\n" + documentPath);
                }
            });
            documentRow->addWidget(openDocumentButton);
            documentationListLayout->addWidget(documentCard);
        }

        if (files.isEmpty()) {
            auto *emptyLabel = new QLabel("В папке docs симулятора PDF-документы не найдены.");
            emptyLabel->setAlignment(Qt::AlignCenter);
            emptyLabel->setStyleSheet("color:#9fb1c6; padding:24px;");
            documentationListLayout->addWidget(emptyLabel);
        }
        documentationListLayout->addStretch(1);
    };

    (*refreshDocumentation)();

    documentationLayout->addWidget(documentationPanel, 1);

    // Вкладка инструментов: штатные программы, затем загруженные инструменты.
    auto *toolsPage = new QWidget;
    toolsPage->setStyleSheet("QWidget { background:transparent; }");
    auto *toolsLayout = new QVBoxLayout(toolsPage);
    // Главная панель инструментов оформлена так же, как панель страницы дополнений.
    toolsLayout->setContentsMargins(4, 4, 4, 4);
    auto *toolsPanel = makePanel();
    toolsPanel->setObjectName("toolsPanel");
    toolsPanel->setFocusPolicy(Qt::NoFocus);
    toolsPanel->setAttribute(Qt::WA_StyledBackground, true);
    toolsPanel->setStyleSheet(R"(
        QFrame#toolsPanel,
        QFrame#toolsPanel:hover,
        QFrame#toolsPanel:focus,
        QFrame#toolsPanel:pressed {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #263241,stop:1 #202a36);
            border:1px solid #465c73;
            border-radius:9px;
            outline:0;
        }
    )");
    auto *toolsPanelLayout = new QVBoxLayout(toolsPanel);
    toolsPanelLayout->setContentsMargins(16, 14, 16, 16);
    toolsPanelLayout->setSpacing(10);
    toolsPanelLayout->addWidget(heading("Инструменты"));
    auto *toolsDescription = new QLabel("Инструменты для работы с контентом симулятора.");
    toolsDescription->setWordWrap(true);
    toolsDescription->setStyleSheet("color:#9fb1c6;");
    toolsPanelLayout->addWidget(toolsDescription);
    // Штатные и скачанные установленные инструменты находятся в одном общем списке.
    auto *nativeToolsLayout = new QVBoxLayout;
    nativeToolsLayout->setSpacing(7);
    toolsPanelLayout->addLayout(nativeToolsLayout);
    auto *installedToolsLayout = nativeToolsLayout;
    toolsPanelLayout->addStretch(1);
    toolsLayout->addWidget(toolsPanel, 1);

    // Порядок страниц должен совпадать с порядком кнопок главного меню.
    pages->addWidget(journalPage);
    pages->addWidget(documentationPage);
    pages->addWidget(trainsPage);
    pages->addWidget(toolsPage);
    pages->addWidget(addonsPage);

    // Менеджер загрузок RRS: манифест выбранного источника (GitHub или Codeberg), обновление симулятора,
    // установка/удаление дополнений и локальный реестр cfg/launcher/installed_rrs.json.
    auto *downloadsPage = new QWidget;
    auto *downloadsLayout = new QVBoxLayout(downloadsPage);
    downloadsLayout->setContentsMargins(4, 4, 4, 4);
    downloadsLayout->setSpacing(10);
    auto *downloadsPanel = makePanel();
    auto *downloadsPanelLayout = new QVBoxLayout(downloadsPanel);
    downloadsPanelLayout->setContentsMargins(16, 14, 16, 16);
    downloadsPanelLayout->setSpacing(10);
    downloadsPanelLayout->addWidget(heading("Загрузки"));

    auto *simulatorUpdateGroup = new QFrame;
    simulatorUpdateGroup->setObjectName("panel");
    auto *simulatorUpdateLayout = new QHBoxLayout(simulatorUpdateGroup);
    simulatorUpdateLayout->setContentsMargins(12, 10, 12, 10);
    simulatorUpdateLayout->setSpacing(12);
    auto *simulatorUpdateInfo = new QVBoxLayout;
    simulatorUpdateInfo->setSpacing(6);
    auto *simulatorVersionLabel = new QLabel("Установленная версия RRS: проверка...");
    simulatorVersionLabel->setStyleSheet("font-weight:600;");
    simulatorUpdateInfo->addWidget(simulatorVersionLabel);
    auto *downloadsStatusLabel = new QLabel("Подключение к каталогу релизов...");
    downloadsStatusLabel->setObjectName("muted");
    downloadsStatusLabel->setWordWrap(true);
    simulatorUpdateInfo->addWidget(downloadsStatusLabel);
    auto *downloadsProgress = new QProgressBar;
    downloadsProgress->setRange(0, 100);
    downloadsProgress->setValue(0);
    downloadsProgress->setTextVisible(true);
    downloadsProgress->setFormat("%p%");
    downloadsProgress->setVisible(false);
    simulatorUpdateInfo->addWidget(downloadsProgress);
    simulatorUpdateLayout->addLayout(simulatorUpdateInfo, 1);

    // Кнопки центрируются по вертикали относительно всей плашки, включая статус и прогресс.
    auto *simulatorUpdateButtons = new QHBoxLayout;
    simulatorUpdateButtons->setSpacing(8);
    auto *checkUpdatesButton = new QPushButton("Проверить обновления");
    checkUpdatesButton->setObjectName("primary");
    const bool simulatorPresentAtStartup = QFileInfo::exists(QDir(simulatorRoot).filePath("bin/simulator.exe"));
    auto *updateSimulatorButton = new QPushButton(simulatorPresentAtStartup ? "Обновить симулятор" : "Скачать симулятор");
    updateSimulatorButton->setEnabled(false);
    updateSimulatorButton->setMinimumHeight(32);
    simulatorUpdateButtons->addWidget(checkUpdatesButton);
    simulatorUpdateButtons->addWidget(updateSimulatorButton);
    simulatorUpdateLayout->addLayout(simulatorUpdateButtons, 0);
    downloadsPanelLayout->addWidget(simulatorUpdateGroup);

    auto *addonsHeading = new QLabel("Доступный контент для загрузки");
    QFont addonsHeadingFont = addonsHeading->font();
    addonsHeadingFont.setPointSize(12);
    addonsHeadingFont.setBold(true);
    addonsHeading->setFont(addonsHeadingFont);
    auto *addonsHeadingRow = new QHBoxLayout;
    addonsHeadingRow->setContentsMargins(0, 0, 0, 0);
    addonsHeadingRow->setSpacing(12);
    addonsHeadingRow->addWidget(addonsHeading, 1, Qt::AlignVCenter);
    auto *addonTypeFilter = new MainSettingsComboBox;
    addonTypeFilter->setObjectName("addonTypeFilter");
    addonTypeFilter->setMinimumHeight(34);
    addonTypeFilter->setMinimumWidth(250);
    addonTypeFilter->setMaximumWidth(300);
    addonTypeFilter->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    addonTypeFilter->setLayoutDirection(Qt::LeftToRight);
    addonTypeFilter->setStyleSheet(
        "QComboBox { background:#202c39; color:#e7edf5; border:1px solid #4b6279; border-radius:5px; padding:5px 34px 5px 9px; }"
        "QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:0; background:transparent; }"
        "QComboBox::drop-down:hover { background:transparent; }"
    );
    // Используем общий стиль QComboBox, как в настройках:
    // он сохраняет штатную стрелку раскрытия и единое оформление списка.
    addonTypeFilter->addItem("Все типы дополнений", QString());
    addonsHeadingRow->addWidget(addonTypeFilter, 0, Qt::AlignRight | Qt::AlignVCenter);
    downloadsPanelLayout->addLayout(addonsHeadingRow);
    // Список доступных дополнений оформлен такими же карточками, как и
    // установленные дополнения, но без блока изображения.
    auto *addonsTable = new QTableWidget; // используется как родитель диалогов действий
    addonsTable->hide();
    auto *availableAddonsScroll = new QScrollArea;
    availableAddonsScroll->setWidgetResizable(true);
    availableAddonsScroll->setFrameShape(QFrame::NoFrame);
    availableAddonsScroll->setMinimumHeight(190);
    auto *availableAddonsContent = new QWidget;
    auto *availableAddonsLayout = new QVBoxLayout(availableAddonsContent);
    availableAddonsLayout->setContentsMargins(2, 4, 6, 4);
    availableAddonsLayout->setSpacing(8);
    auto *availableToolsDownloadContainer = new QWidget(availableAddonsContent);
    auto *availableToolsDownloadLayout = new QVBoxLayout(availableToolsDownloadContainer);
    availableToolsDownloadLayout->setContentsMargins(0, 0, 0, 0);
    availableToolsDownloadLayout->setSpacing(8);
    availableAddonsLayout->addWidget(availableToolsDownloadContainer);
    availableAddonsLayout->addStretch(1);
    availableAddonsScroll->setWidget(availableAddonsContent);
    downloadsPanelLayout->addWidget(availableAddonsScroll, 1);

    // Локальный реестр лаунчера хранится рядом с launcher_settings.xml.
    const QString registryPath = QDir(simulatorRoot).filePath("cfg/launcher/installed_rrs.json");
    // Однократный перенос реестра со старого пути для сохранения истории установок.
    const QString legacyRegistryPath = QDir(simulatorRoot).filePath("cfg/installed_rrs.json");
    if (!QFileInfo::exists(registryPath) && QFileInfo::exists(legacyRegistryPath)) {
        QDir().mkpath(QFileInfo(registryPath).absolutePath());
        QFile::copy(legacyRegistryPath, registryPath);
    }
    const QString backupRoot = QDir(simulatorRoot).filePath("cfg/launcher_addon_backups");
    const QString payloadRoot = QDir(simulatorRoot).filePath("cfg/launcher_addon_payloads");
    QSet<QString> protectedPaths = {
        QStringLiteral("cfg/launcher/rm_launcher.xml"), QStringLiteral("cfg/launcher/installed_rrs.json"),
        QStringLiteral("bin/rm_rrs_launcher.exe"), QStringLiteral("bin/rrslauncher.exe"),
        QStringLiteral("rm_rrs_launcher.exe"), QStringLiteral("rrslauncher.exe")
    };
    const QString launcherAbsolute = QDir::cleanPath(QFileInfo(QCoreApplication::applicationFilePath()).absoluteFilePath());
    const QString launcherRelative = QDir::cleanPath(QDir(simulatorRoot).relativeFilePath(launcherAbsolute)).replace('\\', '/');
    if (!launcherRelative.startsWith("../") && launcherRelative != "..")
        protectedPaths.insert(launcherRelative.toCaseFolded());

    auto isProtectedPath = [protectedPaths](const QString &relativePath) {
        const QString normalized = QDir::cleanPath(relativePath).replace('\\', '/');
        const QString folded = normalized.toCaseFolded();
        if (protectedPaths.contains(folded)) return true;
        return folded.startsWith("cfg/launcher_addon_backups/") ||
               folded.startsWith("cfg/launcher_addon_payloads/");
    };
    auto isSafeArchivePath = [](const QString &rawPath) {
        QString path = rawPath;
        path.replace('\\', '/');
        if (path.isEmpty() || path.startsWith('/') || path.startsWith("//") ||
            QRegularExpression("^[A-Za-z]:").match(path).hasMatch()) return false;
        const QStringList parts = path.split('/', Qt::SkipEmptyParts);
        for (const QString &part : parts) if (part == "." || part == "..") return false;
        return true;
    };
    auto readRegistry = [registryPath, simulatorRoot, launcherRelative]() {
        QJsonObject registry;
        QFile file(registryPath);
        if (QFileInfo::exists(registryPath)) {
            if (!file.open(QIODevice::ReadOnly)) {
                registry.insert("_registry_error", "Не удалось прочитать cfg/launcher/installed_rrs.json: " + file.errorString());
                return registry;
            }
            QJsonParseError parseError;
            const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
            if (!doc.isObject()) {
                registry.insert("_registry_error", "Файл cfg/launcher/installed_rrs.json повреждён: " + parseError.errorString());
                return registry;
            }
            registry = doc.object();
        }
        if (!registry.contains("simulator")) {
            QJsonObject sim;
            QString detectedVersion = simulatorProductVersion(QDir(simulatorRoot).filePath("bin/simulator.exe"));
            if (detectedVersion.endsWith(".0")) detectedVersion.chop(2);
            sim.insert("version", detectedVersion);
            registry.insert("simulator", sim);
        }
        if (!registry.value("installed_addons").isArray()) registry.insert("installed_addons", QJsonArray());
        if (!registry.value("installed_tools").isArray()) registry.insert("installed_tools", QJsonArray());
        if (!registry.value("file_owners").isObject()) registry.insert("file_owners", QJsonObject());
        if (!registry.value("protected_files").isArray()) {
            QJsonArray protectedFiles;
            protectedFiles.append("cfg/launcher/launcher_settings.xml");
            protectedFiles.append("cfg/launcher/installed_rrs.json");
            protectedFiles.append("bin/RM_RRS_Launcher.exe");
            if (!launcherRelative.startsWith("../") && launcherRelative != "..") protectedFiles.append(launcherRelative);
            protectedFiles.append("cfg/launcher_addon_backups/");
            protectedFiles.append("cfg/launcher_addon_payloads/");
            registry.insert("protected_files", protectedFiles);
        }
        return registry;
    };
    auto saveRegistry = [registryPath](const QJsonObject &registry, QString *error = nullptr) {
        if (registry.contains("_registry_error")) {
            if (error) *error = registry.value("_registry_error").toString();
            return false;
        }
        if (!QDir().mkpath(QFileInfo(registryPath).absolutePath())) {
            if (error) *error = "Не удалось создать папку cfg.";
            return false;
        }
        QSaveFile file(registryPath);
        if (!file.open(QIODevice::WriteOnly)) {
            if (error) *error = file.errorString();
            return false;
        }
        file.write(QJsonDocument(registry).toJson(QJsonDocument::Indented));
        if (!file.commit()) {
            if (error) *error = file.errorString();
            return false;
        }
        return true;
    };
    if (!QFileInfo::exists(registryPath)) {
        QString registryInitError;
        if (!saveRegistry(readRegistry(), &registryInitError))
            QMessageBox::warning(&window, "Локальный реестр RRS", registryInitError);
    }
    auto copyReplacing = [](const QString &source, const QString &destination, QString *error = nullptr) {
        if (!QDir().mkpath(QFileInfo(destination).absolutePath())) {
            if (error) *error = "Не удалось создать каталог: " + QFileInfo(destination).absolutePath();
            return false;
        }
        const QString temporary = destination + ".launcher_tmp";
        QFile::remove(temporary);
        if (!QFile::copy(source, temporary)) {
            if (error) *error = QString("Не удалось скопировать %1").arg(source);
            return false;
        }
        if (QFileInfo::exists(destination) && !QFile::remove(destination)) {
            QFile::remove(temporary);
            if (error) *error = QString("Не удалось заменить %1").arg(destination);
            return false;
        }
        if (!QFile::rename(temporary, destination)) {
            QFile::remove(temporary);
            if (error) *error = QString("Не удалось завершить запись %1").arg(destination);
            return false;
        }
        return true;
    };
    auto sha256File = [](const QString &path) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) return QString();
        QCryptographicHash hash(QCryptographicHash::Sha256);
        while (!file.atEnd()) {
            const QByteArray chunk = file.read(4 * 1024 * 1024);
            if (chunk.isEmpty() && file.error() != QFileDevice::NoError) return QString();
            hash.addData(chunk);
        }
        return QString::fromLatin1(hash.result().toHex()).toUpper();
    };
    auto *downloadNetwork = new QNetworkAccessManager(&window);
    // Включённый режим использует системный адрес/порт прокси Windows и DPAPI-секрет.
    {
        QSettings proxySettings;
        if (proxySettings.value("Network/UseSystemProxy", false).toBool()) {
            QNetworkProxyQuery query(QUrl(QStringLiteral("https://api.github.com")));
            const QList<QNetworkProxy> proxies = QNetworkProxyFactory::systemProxyForQuery(query);
            QNetworkProxy selected;
            for (const QNetworkProxy &candidate : proxies) {
                if (candidate.type() == QNetworkProxy::HttpProxy || candidate.type() == QNetworkProxy::HttpCachingProxy) {
                    selected = candidate;
                    break;
                }
            }
            if (selected.type() != QNetworkProxy::NoProxy) {
#ifdef Q_OS_WIN
                const QByteArray encrypted = proxySettings.value("Network/ProxyCredentials").toByteArray();
                if (!encrypted.isEmpty()) {
                    DATA_BLOB input{}; input.pbData = reinterpret_cast<BYTE *>(const_cast<char *>(encrypted.constData()));
                    input.cbData = static_cast<DWORD>(encrypted.size());
                    DATA_BLOB output{};
                    if (CryptUnprotectData(&input, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &output)) {
                        const QByteArray plain(reinterpret_cast<const char *>(output.pbData), static_cast<int>(output.cbData));
                        LocalFree(output.pbData);
                        const int separator = plain.indexOf('\n');
                        if (separator >= 0) {
                            selected.setUser(QString::fromUtf8(plain.left(separator)));
                            selected.setPassword(QString::fromUtf8(plain.mid(separator + 1)));
                        }
                    }
                }
#endif
                downloadNetwork->setProxy(selected);
            } else {
                qWarning() << "System proxy is enabled in launcher settings, but Windows did not return an HTTP proxy.";
            }
        } else {
            downloadNetwork->setProxy(QNetworkProxy::NoProxy);
        }
    }
    auto *manifestState = new QJsonObject;
    auto *assetUrls = new QHash<QString, QUrl>;
    auto *refreshDownloads = new std::function<void()>;
    auto *renderAddons = new std::function<void()>;
    auto *performAssetInstall = new std::function<void(QJsonObject, bool)>;

    auto currentRegistryVersion = [readRegistry]() {
        const QJsonObject reg = readRegistry();
        return reg.value("simulator").toObject().value("version").toString("не определена");
    };
    simulatorVersionLabel->setText("Установленная версия RRS: " + currentRegistryVersion());

    *renderAddons = [addonsTable, availableAddonsLayout, installedAddonsCards, installedAddonsCardsLayout, manifestState, readRegistry, performAssetInstall, renderAddons, downloadsStatusLabel, simulatorRoot,
        isSafeArchivePath, isProtectedPath, saveRegistry, payloadRoot, backupRoot, copyReplacing, availableAddonsContent, addonTypeFilter]() {
        QJsonArray files = manifestState->value("files").toArray();

        // Локальные записи реестра являются основным источником установленных дополнений.
        // Если манифест недоступен или в нём больше нет пакета, добавляем локальные метаданные
        // в список отображения, чтобы карточка продолжала показываться офлайн.
        const QJsonArray locallyInstalled = readRegistry().value("installed_addons").toArray();
        QSet<QString> manifestAddonIds;
        for (const QJsonValue &entry : files) {
            const QJsonObject object = entry.toObject();
            if (object.value("role").toString() != "addon") continue;
            const QString archiveName = object.value("name").toString();
            const QString version = object.value("addon_version").toString();
            QString id = QFileInfo(archiveName).completeBaseName();
            if (!version.isEmpty() && id.endsWith("-" + version)) id.chop(version.size() + 1);
            manifestAddonIds.insert(id);
        }
        for (const QJsonValue &installedValue : locallyInstalled) {
            const QJsonObject installedObject = installedValue.toObject();
            const QString installedId = installedObject.value("id").toString();
            if (installedId.isEmpty() || manifestAddonIds.contains(installedId)) continue;
            QJsonObject localAsset;
            localAsset.insert("name", installedObject.value("archive").toString(installedId + ".7z"));
            localAsset.insert("role", "addon");
            localAsset.insert("addon_version", installedObject.value("version").toString());
            localAsset.insert("display_name_ru", installedObject.value("display_name_ru").toString(installedId));
            localAsset.insert("type", installedObject.value("type").toString("Другое"));
            localAsset.insert("size", installedObject.value("size"));
            localAsset.insert("image_path", installedObject.value("image_path").toString());
            localAsset.insert("description_path", installedObject.value("description_path").toString());
            files.append(localAsset);
        }

        const QString selectedType = addonTypeFilter->currentData().toString();
        QStringList addonTypes;
        for (const QJsonValue &entry : files) {
            const QJsonObject object = entry.toObject();
            const QString role = object.value("role").toString();
            if (role != "addon" && role != "tools") continue;
            const QString typeName = object.value("type").toString(role == "tools" ? "Инструмент" : "Другое").trimmed();
            if (!typeName.isEmpty() && !addonTypes.contains(typeName)) addonTypes.append(typeName);
        }
        addonTypes.sort(Qt::CaseInsensitive);
        addonTypeFilter->blockSignals(true);
        addonTypeFilter->clear();
        addonTypeFilter->addItem("Все типы дополнений", QString());
        for (const QString &typeName : addonTypes) addonTypeFilter->addItem(typeName == QStringLiteral("Инструмент") ? QStringLiteral("Инструменты") : typeName, typeName);
        const int restoreIndex = addonTypeFilter->findData(selectedType);
        addonTypeFilter->setCurrentIndex(restoreIndex >= 0 ? restoreIndex : 0);
        addonTypeFilter->blockSignals(false);
        const QJsonArray installed = readRegistry().value("installed_addons").toArray();
        for (int i = availableAddonsLayout->count() - 1; i >= 0; --i) {
            QLayoutItem *item = availableAddonsLayout->itemAt(i);
            QWidget *widget = item ? item->widget() : nullptr;
            if (widget && widget->property("downloadAddonCard").toBool()) {
                availableAddonsLayout->removeWidget(widget);
                widget->deleteLater();
            }
        }
        while (installedAddonsCardsLayout->count() > 1) {
            QLayoutItem *item = installedAddonsCardsLayout->takeAt(0);
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
        for (const QJsonValue &value : files) {
            const QJsonObject asset = value.toObject();
            if (asset.value("role").toString() != "addon") continue;
            const QString archiveName = asset.value("name").toString();
            const QString addonVersion = asset.value("addon_version").toString();
            QString addonId = QFileInfo(archiveName).completeBaseName();
            const QString suffix = "-" + addonVersion;
            if (!addonVersion.isEmpty() && addonId.endsWith(suffix)) addonId.chop(suffix.size());
            bool isInstalled = false;
            QString installedVersion;
            const QString simulatorVersion = readRegistry().value("simulator").toObject().value("version").toString();
            const QJsonObject compatibility = asset.value("compatible_with").toObject();
            const QVersionNumber localVersion = QVersionNumber::fromString(simulatorVersion);
            const QVersionNumber minVersion = QVersionNumber::fromString(compatibility.value("min").toString());
            const QVersionNumber maxVersion = QVersionNumber::fromString(compatibility.value("max").toString());
            const bool simulatorInstalled = QFileInfo::exists(QDir(simulatorRoot).filePath("bin/simulator.exe"));
            const bool compatible = simulatorInstalled &&
                (minVersion.isNull() || (!localVersion.isNull() && QVersionNumber::compare(localVersion, minVersion) >= 0)) &&
                (maxVersion.isNull() || (!localVersion.isNull() && QVersionNumber::compare(localVersion, maxVersion) <= 0));
            for (const QJsonValue &installedValue : installed) {
                const QJsonObject installedObject = installedValue.toObject();
                if (installedObject.value("id").toString() == addonId) {
                    isInstalled = true;
                    installedVersion = installedObject.value("version").toString();
                    break;
                }
            }
            // Установленные пакеты отображаются только во вкладке «Дополнения»;
            // в «Загрузках» остаются только доступные для установки.
            QWidget *targetTable = availableAddonsContent; // родитель диалогов и контекста действий
            const QString displayName = asset.value("display_name_ru").toString(addonId);
            const QString type = asset.value("type").toString("Другое");
            if (!selectedType.isEmpty() && type != selectedType) continue;
            auto *nameItem = new QTableWidgetItem(displayName);
            nameItem->setToolTip(archiveName);
            nameItem->setData(Qt::UserRole, asset);
            const qint64 bytes = asset.value("size").toVariant().toLongLong();
            const QString sizeText = bytes >= 1024LL*1024*1024
                ? QString::number(bytes / (1024.0*1024*1024), 'f', 1) + " ГБ"
                : QString::number(bytes / (1024.0*1024), 'f', 1) + " МБ";
            auto *action = new QPushButton(isInstalled ? "Удалить" : "Установить");
            if (!isInstalled && !simulatorInstalled) { action->setEnabled(false); action->setToolTip("Сначала скачайте и установите симулятор RRS."); }
            else if (!isInstalled && !compatible) { action->setEnabled(false); action->setToolTip("Дополнение не подходит к установленной версии симулятора."); }
            action->setProperty("addonId", addonId);
            action->setProperty("installed", isInstalled);
            if (isInstalled) {
                action->setStyleSheet(
                    "QPushButton { background:#563b3b; border:1px solid #9a6666; color:white; padding:3px 10px; }"
                    "QPushButton:hover { background:#a94343; border:1px solid #e06b6b; color:white; }"
                    "QPushButton:pressed { background:#843333; border:1px solid #c65353; }"
                    "QPushButton:disabled { background:#3b3b3b; border:1px solid #555555; color:#888888; }");
            } else {
                // Кнопка установки дополнения оформлена так же, как установка инструмента.
                action->setStyleSheet(
                    "QPushButton { background:#238b45; color:white; border:1px solid #2fa653; border-radius:6px; padding:7px 12px; font-weight:600; }"
                    "QPushButton:hover:enabled { background:#2da653; border-color:#43bd68; }"
                    "QPushButton:pressed:enabled { background:#1b7138; }"
                    "QPushButton:disabled { background:#35443a; color:#9fb1a5; border-color:#46564b; }");
            }
            if (!isInstalled) {
                auto *card = new QFrame;
                card->setObjectName("panel");
                card->setProperty("downloadAddonCard", true);
                card->setMinimumHeight(88);
                auto *cardLayout = new QHBoxLayout(card);
                cardLayout->setContentsMargins(14, 9, 14, 9);
                cardLayout->setSpacing(16);
                auto *details = new QVBoxLayout;
                details->setSpacing(3);
                auto *titleLabel = new QLabel(displayName);
                QFont titleFont = titleLabel->font(); titleFont.setPointSize(11); titleFont.setBold(true); titleLabel->setFont(titleFont);
                auto *typeLabel = new QLabel(type);
                typeLabel->setStyleSheet("color:#aab6c2;");
                auto *metaLabel = new QLabel(QString("Версия %1  ·  %2  ·  %3").arg(addonVersion, sizeText,
                    !simulatorInstalled ? QStringLiteral("Симулятор не установлен") : (compatible ? QStringLiteral("Доступно") : QStringLiteral("Несовместимо с RRS"))));
                metaLabel->setStyleSheet("color:#8f9ba7;");
                details->addWidget(titleLabel);
                details->addWidget(typeLabel);
                details->addWidget(metaLabel);
                cardLayout->addLayout(details, 1);
                action->setFixedSize(112, 36);
                cardLayout->addWidget(action, 0, Qt::AlignVCenter);
                availableAddonsLayout->insertWidget(availableAddonsLayout->count() - 1, card);
            }
            if (isInstalled) {
                // Установленное дополнение показываем широкой горизонтальной плашкой:
                // название и сведения слева, действие справа, без крупного превью-блока.
                auto *card = new QFrame;
                card->setObjectName("installedAddonCard");
                card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
                card->setMinimumHeight(360);
                card->setStyleSheet(R"(
                    QFrame#installedAddonCard {
                        background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #263241,stop:1 #202a36);
                        border:1px solid #465c73;
                        border-radius:8px;
                    }
                )");
                auto *cardLayout = new QHBoxLayout(card);
                cardLayout->setContentsMargins(16, 9, 16, 9);
                cardLayout->setSpacing(18);

                // Изображение дополнения задаётся полем image_path в манифесте
                // и находится относительно корня установленного симулятора.
                auto *preview = new QLabel;
                preview->setFixedSize(480, 246);
                preview->setAlignment(Qt::AlignCenter);
                preview->setStyleSheet("background:#252d36; border:1px solid #46515d; border-radius:6px; color:#9aa6b2;");
                preview->setText("Нет изображения");
                const QString imagePath = asset.value("image_path").toString();
                QString normalizedImage = QDir::cleanPath(imagePath).replace(QStringLiteral("\\\\"), QStringLiteral("/"));
                // Каталог логотипов дополнений переименован с logo на logos.
                // Меняем только отдельный компонент пути, не затрагивая имена файлов.
                QStringList imagePathParts = normalizedImage.split('/', Qt::SkipEmptyParts);
                for (QString &part : imagePathParts) {
                    if (part.compare(QStringLiteral("logo"), Qt::CaseInsensitive) == 0)
                        part = QStringLiteral("logos");
                }
                normalizedImage = imagePathParts.join('/');
                if (!imagePath.isEmpty() && !QFileInfo(normalizedImage).isAbsolute() &&
                    !normalizedImage.startsWith("../") && normalizedImage != ".." && !normalizedImage.contains(":")) {
                    const QString fullImagePath = QDir(simulatorRoot).filePath(normalizedImage);
                    const QPixmap pixmap(fullImagePath);
                    if (!pixmap.isNull()) {
                        preview->setPixmap(pixmap.scaled(preview->size(), Qt::KeepAspectRatioByExpanding,
                                                         Qt::SmoothTransformation));
                        preview->setText(QString());
                    }
                }
                cardLayout->addWidget(preview, 0, Qt::AlignVCenter);

                // Справа от изображения показываем только содержимое Markdown-файла.
                auto *details = new QVBoxLayout;
                details->setSpacing(2);

                // Описание дополнения задаётся полем description_path в манифесте.
                // Путь относительный к корню симулятора; Markdown читается из распакованного пакета.
                const QString descriptionPath = asset.value("description_path").toString().trimmed();
                QString normalizedDescriptionPath = QDir::cleanPath(descriptionPath).replace(QStringLiteral("\\"), QStringLiteral("/"));
                if (!descriptionPath.isEmpty() && !QFileInfo(normalizedDescriptionPath).isAbsolute() &&
                    !normalizedDescriptionPath.startsWith("../") && normalizedDescriptionPath != ".." &&
                    !normalizedDescriptionPath.contains(":") && !normalizedDescriptionPath.startsWith("/")) {
                    const QString fullDescriptionPath = QDir(simulatorRoot).filePath(normalizedDescriptionPath);
                    QFile descriptionFile(fullDescriptionPath);
                    if (descriptionFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                        const QString markdown = QString::fromUtf8(descriptionFile.readAll());

                        // Разделяем Markdown на основное описание и авторов.
                        // Заголовок "Авторы" и весь последующий текст выводятся
                        // в отдельной правой колонке.
                        const QRegularExpression authorsHeading(
                            QStringLiteral(R"((?:^|\\n)\\s{0,3}#{1,6}\\s*Авторы\\s*(?:\\n|$))"),
                            QRegularExpression::CaseInsensitiveOption);
                        const QRegularExpressionMatch authorsMatch = authorsHeading.match(markdown);
                        QString mainMarkdown = markdown;
                        QString authorsMarkdown;
                        if (authorsMatch.hasMatch()) {
                            mainMarkdown = markdown.left(authorsMatch.capturedStart()).trimmed();
                            authorsMarkdown = markdown.mid(authorsMatch.capturedEnd()).trimmed();
                            authorsMarkdown.prepend(QStringLiteral("### Авторы\\n\\n"));
                        }

                        auto createDescriptionView = [](const QString &content) {
                            auto *view = new ContentSizedTextBrowser;
                            view->setReadOnly(true);
                            view->setOpenExternalLinks(true);
                            view->setFrameShape(QFrame::NoFrame);
                            view->setMarkdown(content);
                            // Высота QTextBrowser подстраивается под весь Markdown-текст.
                            // Карточка дополнения сможет увеличиваться вместе с описанием,
                            // вместо обрезания содержимого внутри фиксированной области.
                            view->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
                            view->setMinimumHeight(0);
                            view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                            view->setStyleSheet(
                                "QTextBrowser { background:transparent; border:0; color:#d5dde6; padding:0; }"
                                "QScrollBar:vertical { width:7px; background:transparent; margin:0; }"
                                "QScrollBar::handle:vertical { background:#66788a; border-radius:3px; min-height:20px; }"
                                "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }"
                            );
                            return view;
                        };

                        if (!authorsMarkdown.isEmpty()) {
                            auto *descriptionColumns = new QWidget;
                            auto *columnsLayout = new QHBoxLayout(descriptionColumns);
                            columnsLayout->setContentsMargins(0, 0, 0, 0);
                            columnsLayout->setSpacing(24);

                            auto *mainView = createDescriptionView(mainMarkdown);
                            auto *authorsView = createDescriptionView(authorsMarkdown);
                            columnsLayout->addWidget(mainView, 3);
                            columnsLayout->addWidget(authorsView, 2);

                            descriptionColumns->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
                            details->addWidget(descriptionColumns, 1);
                        } else {
                            details->addWidget(createDescriptionView(mainMarkdown), 1);
                        }
                    }
                }
                // Не добавлять stretch после QTextBrowser: он забирает свободную высоту
                // и оставляет область Markdown только по размеру содержимого.
                cardLayout->addLayout(details, 1);

                // Кнопка удаления и техническая информация располагаются отдельной колонкой справа.
                auto *actionColumn = new QVBoxLayout;
                actionColumn->setSpacing(8);
                actionColumn->addStretch(1);
                action->setFixedSize(112, 36);
                actionColumn->addWidget(action, 0, Qt::AlignHCenter);

                auto *metaLabel = new QLabel(QString("Версия %1\n%2").arg(installedVersion, sizeText));
                metaLabel->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
                metaLabel->setWordWrap(false);
                metaLabel->setFixedWidth(128);
                metaLabel->setStyleSheet("background:transparent; border:0; color:#9eacba;");
                actionColumn->addWidget(metaLabel, 0, Qt::AlignHCenter);
                actionColumn->addStretch(1);
                cardLayout->addLayout(actionColumn, 0);
                installedAddonsCardsLayout->insertWidget(installedAddonsCardsLayout->count() - 1, card);
            }
            QObject::connect(action, &QPushButton::clicked, targetTable, [action, nameItem, targetTable, readRegistry, saveRegistry,
                payloadRoot, backupRoot, simulatorRoot, copyReplacing, isSafeArchivePath, isProtectedPath, downloadsStatusLabel, renderAddons, performAssetInstall]() {
                const QString addonId = action->property("addonId").toString();
                QJsonObject registry = readRegistry();
                if (registry.contains("_registry_error")) {
                    QMessageBox::critical(targetTable, "Локальный реестр повреждён", registry.value("_registry_error").toString());
                    return;
                }
                QJsonArray installed = registry.value("installed_addons").toArray();
                QJsonObject owners = registry.value("file_owners").toObject();
                if (action->property("installed").toBool()) {
                    const auto answer = QMessageBox::question(targetTable, "Удаление дополнения",
                        "Удалить дополнение " + addonId + "? Исходные файлы симулятора будут восстановлены.",
                        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
                    if (answer != QMessageBox::Yes) return;
                    QJsonObject targetAddon;
                    for (const QJsonValue &v : installed) if (v.toObject().value("id").toString() == addonId) targetAddon = v.toObject();
                    const QJsonArray addonFiles = targetAddon.value("files").toArray();
                    // Сначала проверяем реестр и все резервные копии, чтобы не начать частичное удаление.
                    for (const QJsonValue &fileValue : addonFiles) {
                        const QString rel = fileValue.toString();
                        if (!isSafeArchivePath(rel) || isProtectedPath(rel)) {
                            QMessageBox::warning(targetTable, "Небезопасная запись реестра",
                                "Путь в списке файлов дополнения некорректен или защищён:\n" + rel);
                            return;
                        }
                        if (!owners.contains(rel)) {
                            QMessageBox::warning(targetTable, "Невозможно безопасно удалить дополнение",
                                "В локальном реестре отсутствует учёт файла:\n" + rel + "\nФайл оставлен без изменений.");
                            return;
                        }
                        const QJsonObject info = owners.value(rel).toObject();
                        QJsonArray ownerList;
                        for (const QJsonValue &ownerValue : info.value("owners").toArray())
                            if (ownerValue.toString() != addonId) ownerList.append(ownerValue);
                        if (!ownerList.isEmpty()) {
                            const QString lastOwner = ownerList.last().toString();
                            if (!QRegularExpression("^[A-Za-z0-9_-]+$").match(lastOwner).hasMatch()) {
                                QMessageBox::warning(targetTable, "Небезопасная запись реестра", "Некорректный идентификатор владельца файла.");
                                return;
                            }
                            const QString payload = QDir(payloadRoot).filePath(lastOwner + "/" + rel);
                            if (!QFileInfo::exists(payload)) {
                                QMessageBox::warning(targetTable, "Невозможно удалить дополнение",
                                    "Не найдена резервная копия файла другого дополнения:\n" + payload);
                                return;
                            }
                        } else if (info.value("original_exists").toBool()) {
                            const QString backupName = info.value("original_backup").toString();
                            if (!QRegularExpression("^[A-Fa-f0-9]{64}\\.bak$").match(backupName).hasMatch()) {
                                QMessageBox::warning(targetTable, "Небезопасная запись реестра", "Некорректное имя резервной копии.");
                                return;
                            }
                            const QString backup = QDir(QFileInfo(payloadRoot).absolutePath()).filePath(
                                "launcher_addon_backups/" + backupName);
                            if (!QFileInfo::exists(backup)) {
                                QMessageBox::warning(targetTable, "Невозможно восстановить оригинал",
                                    "Не найдена резервная копия исходного файла:\n" + backup);
                                return;
                            }
                        }
                    }
                    for (const QJsonValue &fileValue : addonFiles) {
                        const QString rel = fileValue.toString();
                        QJsonObject info = owners.value(rel).toObject();
                        QJsonArray ownerList;
                        for (const QJsonValue &ownerValue : info.value("owners").toArray())
                            if (ownerValue.toString() != addonId) ownerList.append(ownerValue);
                        const QString target = QDir(QFileInfo(payloadRoot).absolutePath()).filePath("../" + rel);
                        if (!ownerList.isEmpty()) {
                            info.insert("owners", ownerList);
                            owners.insert(rel, info);
                            const QString lastOwner = ownerList.last().toString();
                            const QString payload = QDir(payloadRoot).filePath(lastOwner + "/" + rel);
                            QString error;
                            if (!copyReplacing(payload, target, &error)) {
                                QMessageBox::warning(targetTable, "Ошибка восстановления файла", error);
                                return;
                            }
                        } else {
                            if (info.value("original_exists").toBool()) {
                                const QString backup = QDir(QFileInfo(payloadRoot).absolutePath()).filePath(
                                    "launcher_addon_backups/" + info.value("original_backup").toString());
                                QString error;
                                if (!copyReplacing(backup, target, &error)) {
                                    QMessageBox::warning(targetTable, "Ошибка восстановления оригинала", error);
                                    return;
                                }
                                QFile::remove(backup);
                            } else QFile::remove(target);
                            owners.remove(rel);
                        }
                    }
                    QJsonArray remainingAddons;
                    for (const QJsonValue &installedValue : installed)
                        if (installedValue.toObject().value("id").toString() != addonId) remainingAddons.append(installedValue);
                    installed = remainingAddons;
                    QDir(QDir(payloadRoot).filePath(addonId)).removeRecursively();
                    // Удаляем оставшиеся пустые каталоги, созданные структурой файлов дополнения.
                    // Проверяем только каталоги внутри корня симулятора и не затрагиваем сам корень.
                    QStringList emptyDirectoryCandidates;
                    for (const QJsonValue &fileValue : addonFiles) {
                        const QString rel = fileValue.toString();
                        QString parent = QFileInfo(rel).path();
                        while (!parent.isEmpty() && parent != ".") {
                            const QString absolute = QDir::cleanPath(QDir(simulatorRoot).filePath(parent));
                            const QString root = QDir::cleanPath(simulatorRoot);
                            if (!absolute.startsWith(root + QDir::separator())) break;
                            if (!emptyDirectoryCandidates.contains(absolute)) emptyDirectoryCandidates.append(absolute);
                            const QString next = QFileInfo(parent).path();
                            if (next == parent) break;
                            parent = next;
                        }
                    }
                    std::sort(emptyDirectoryCandidates.begin(), emptyDirectoryCandidates.end(),
                        [](const QString &a, const QString &b) { return a.count(QDir::separator()) > b.count(QDir::separator()); });
                    for (const QString &directoryPath : emptyDirectoryCandidates) {
                        QDir().rmdir(directoryPath); // rmdir удаляет только пустые каталоги
                    }
                    registry.insert("installed_addons", installed);
                    registry.insert("file_owners", owners);
                    QString error;
                    if (!saveRegistry(registry, &error)) QMessageBox::critical(targetTable, "Ошибка реестра", error);
                    else downloadsStatusLabel->setText("Дополнение " + addonId + " удалено.");
                    (*renderAddons)();
                } else {
                    const QJsonObject asset = nameItem->data(Qt::UserRole).toJsonObject();
                    (*performAssetInstall)(asset, false);
                }
            });
        }
        if (files.isEmpty()) downloadsStatusLabel->setText("Манифест загружен, но список файлов пуст.");
    };

    auto *renderTools = new std::function<void()>;
    *renderTools = [nativeToolsLayout, installedToolsLayout, availableToolsDownloadLayout, manifestState, readRegistry,
        performAssetInstall, downloadsStatusLabel, simulatorRoot, saveRegistry, payloadRoot, backupRoot,
        copyReplacing, isSafeArchivePath, isProtectedPath, renderTools, windowPtr = &window]() {
        auto clearLayout = [](QLayout *layout) {
            while (layout->count() > 0) {
                QLayoutItem *item = layout->takeAt(0);
                if (item->widget()) item->widget()->deleteLater();
                if (item->layout()) { QLayout *nested = item->layout(); while (nested->count()) { QLayoutItem *child = nested->takeAt(0); if (child->widget()) child->widget()->deleteLater(); delete child; } }
                delete item;
            }
        };
        clearLayout(nativeToolsLayout); clearLayout(installedToolsLayout); clearLayout(availableToolsDownloadLayout);
        const bool simulatorInstalled = QFileInfo::exists(QDir(simulatorRoot).filePath("bin/simulator.exe"));
        auto addToolCard = [](QLayout *layout, const QString &title, const QString &description, QWidget *action) {
            auto *card = new QFrame; card->setObjectName("panel"); card->setMinimumHeight(66);
            auto *row = new QHBoxLayout(card); row->setContentsMargins(12, 8, 12, 8); row->setSpacing(12);
            auto *details = new QVBoxLayout; auto *name = new QLabel(title); QFont f = name->font(); f.setBold(true); name->setFont(f);
            auto *desc = new QLabel(description); desc->setStyleSheet("color:#9fb1c6;"); desc->setWordWrap(true);
            details->addWidget(name); details->addWidget(desc); row->addLayout(details, 1); row->addWidget(action); layout->addWidget(card);
        };
        if (simulatorInstalled) {
            const QStringList nativeNames = {QStringLiteral("KTX Tools"), QStringLiteral("Конвертер маршрутов ZDS")};
            const QStringList nativeDescriptions = {
                QStringLiteral("Инструмент для преобразования исходных растровых текстур в формат KTX"),
                QStringLiteral("Инструмент для адаптации маршрута ZDS в формат RRS")
            };
            const QStringList nativeFiles = {QStringLiteral("bin/ktxTools.exe"), QStringLiteral("bin/routeconv.exe")};
            for (int i = 0; i < nativeFiles.size(); ++i) {
                const QString fullPath = QDir(simulatorRoot).filePath(nativeFiles[i]);
                if (!QFileInfo::exists(fullPath)) continue;
                auto *run = new QPushButton("Запустить"); run->setFixedWidth(112); run->setStyleSheet("QPushButton { background:#238b45; color:white; border:1px solid #2fa653; border-radius:6px; padding:7px 12px; font-weight:600; } QPushButton:hover:enabled { background:#2da653; border-color:#43bd68; } QPushButton:pressed:enabled { background:#1b7138; } QPushButton:disabled { background:#35443a; color:#9fb1a5; border-color:#46564b; }");
                QObject::connect(run, &QPushButton::clicked, windowPtr, [fullPath, run, windowPtr]() {
                    if (!QFileInfo::exists(fullPath)) { QMessageBox::warning(windowPtr, "Инструмент не найден", fullPath); return; }
                    run->setEnabled(false);
                    auto *process = new QProcess(windowPtr);
                    process->setWorkingDirectory(QFileInfo(fullPath).absolutePath());
                    QObject::connect(process, qOverload<int, QProcess::ExitStatus>(&QProcess::finished), run,
                        [run, process](int, QProcess::ExitStatus) { run->setEnabled(true); process->deleteLater(); });
                    QObject::connect(process, &QProcess::errorOccurred, run,
                        [run, process, windowPtr, fullPath](QProcess::ProcessError error) {
                            if (error == QProcess::FailedToStart) {
                                run->setEnabled(true);
                                QMessageBox::warning(windowPtr, "Ошибка запуска", "Не удалось запустить " + fullPath);
                                process->deleteLater();
                            }
                        });
                    process->start(fullPath);
                });
                addToolCard(nativeToolsLayout, nativeNames[i], nativeDescriptions[i], run);
            }
        } else {
            auto *label = new QLabel("Штатные инструменты появятся после установки симулятора."); label->setStyleSheet("color:#9fb1c6;"); nativeToolsLayout->addWidget(label);
        }
        const QJsonArray manifestFiles = manifestState->value("files").toArray();
        const QJsonArray installedTools = readRegistry().value("installed_tools").toArray();
        const QString selectedDownloadType = windowPtr->findChild<QComboBox*>("addonTypeFilter")
            ? windowPtr->findChild<QComboBox*>("addonTypeFilter")->currentData().toString() : QString();
        for (const QJsonValue &value : manifestFiles) {
            const QJsonObject asset = value.toObject(); if (asset.value("role").toString() != "tools") continue;
            const QString toolType = asset.value("type").toString("Инструмент").trimmed();
            if (!selectedDownloadType.isEmpty() && toolType != selectedDownloadType) continue;
            const QString archiveName = asset.value("name").toString();
            const QString version = asset.value("addon_version").toString();
            QString id = QFileInfo(archiveName).completeBaseName(); if (!version.isEmpty() && id.endsWith("-" + version)) id.chop(version.size() + 1);
            bool installed = false; QString installedVersion;
            for (const QJsonValue &v : installedTools) if (v.toObject().value("id").toString() == id) { installed = true; installedVersion = v.toObject().value("version").toString(); break; }
            const QString title = asset.value("display_name_ru").toString(id);
            const QString type = asset.value("type").toString("Инструмент");
            if (!installed) {
                auto *install = new QPushButton("Установить"); install->setFixedWidth(112);
                install->setStyleSheet(
                    "QPushButton { background:#238b45; color:white; border:1px solid #2fa653; border-radius:6px; padding:7px 12px; font-weight:600; }"
                    "QPushButton:hover:enabled { background:#2da653; border-color:#43bd68; }"
                    "QPushButton:pressed:enabled { background:#1b7138; }"
                    "QPushButton:disabled { background:#35443a; color:#9fb1a5; border-color:#46564b; }");
                const QJsonObject compat = asset.value("compatible_with").toObject();
                const QVersionNumber local = QVersionNumber::fromString(readRegistry().value("simulator").toObject().value("version").toString());
                const QVersionNumber min = QVersionNumber::fromString(compat.value("min").toString());
                const QVersionNumber max = QVersionNumber::fromString(compat.value("max").toString());
                const bool compatible = simulatorInstalled && (min.isNull() || (!local.isNull() && QVersionNumber::compare(local,min)>=0)) && (max.isNull() || (!local.isNull() && QVersionNumber::compare(local,max)<=0));
                install->setEnabled(compatible); if (!compatible) install->setToolTip(simulatorInstalled ? "Инструмент несовместим с версией симулятора." : "Сначала установите симулятор.");
                QObject::connect(install, &QPushButton::clicked, windowPtr, [asset, performAssetInstall]() { if (performAssetInstall && *performAssetInstall) (*performAssetInstall)(asset, false); });
                addToolCard(availableToolsDownloadLayout, title, type + QStringLiteral(" · Версия ") + version, install);
            }
        }
        for (const QJsonValue &value : installedTools) {
            const QJsonObject record = value.toObject(); const QString id = record.value("id").toString();
            const QString executable = record.value("executable").toString();
            auto *buttons = new QWidget; auto *buttonRow = new QHBoxLayout(buttons); buttonRow->setContentsMargins(0,0,0,0); buttonRow->setSpacing(6);
            auto *run = new QPushButton("Запустить"); run->setFixedWidth(100); run->setStyleSheet("QPushButton { background:#238b45; color:white; border:1px solid #2fa653; border-radius:6px; padding:7px 12px; font-weight:600; } QPushButton:hover:enabled { background:#2da653; border-color:#43bd68; } QPushButton:pressed:enabled { background:#1b7138; } QPushButton:disabled { background:#35443a; color:#9fb1a5; border-color:#46564b; }");
            auto *remove = new QPushButton("Удалить"); remove->setFixedWidth(90);
            buttonRow->addWidget(remove); buttonRow->addWidget(run);
            const QString cleanExecutable = QDir::cleanPath(executable).replace('\\','/');
            const bool safeExecutable = !cleanExecutable.isEmpty() && cleanExecutable != "." && !cleanExecutable.startsWith("../") && cleanExecutable != ".." && !QDir::isAbsolutePath(cleanExecutable) && !cleanExecutable.contains(':');
            const QString exePath = QDir(simulatorRoot).filePath(cleanExecutable);
            run->setEnabled(safeExecutable && QFileInfo::exists(exePath));
            run->setToolTip(run->isEnabled() ? exePath : "Исполняемый файл не найден или путь некорректен.");
            QObject::connect(run, &QPushButton::clicked, windowPtr, [exePath, run, windowPtr]() {
                if (!QFileInfo::exists(exePath)) { QMessageBox::warning(windowPtr,"Инструмент не найден",exePath); return; }
                run->setEnabled(false);
                auto *process = new QProcess(windowPtr);
                process->setWorkingDirectory(QFileInfo(exePath).absolutePath());
                QObject::connect(process, qOverload<int, QProcess::ExitStatus>(&QProcess::finished), run,
                    [run, process](int, QProcess::ExitStatus) { run->setEnabled(true); process->deleteLater(); });
                QObject::connect(process, &QProcess::errorOccurred, run,
                    [run, process, windowPtr, exePath](QProcess::ProcessError error) {
                        if (error == QProcess::FailedToStart) {
                            run->setEnabled(true);
                            QMessageBox::warning(windowPtr,"Ошибка запуска","Не удалось запустить " + exePath);
                            process->deleteLater();
                        }
                    });
                process->start(exePath);
            });
            QObject::connect(remove, &QPushButton::clicked, windowPtr, [id, record, readRegistry, saveRegistry, payloadRoot, backupRoot, simulatorRoot, copyReplacing, isSafeArchivePath, isProtectedPath, downloadsStatusLabel, renderTools]() {
                if (QMessageBox::question(nullptr,"Удаление инструмента","Удалить инструмент " + id + "?",QMessageBox::Yes|QMessageBox::No,QMessageBox::No) != QMessageBox::Yes) return;
                QJsonObject registry = readRegistry(); if (registry.contains("_registry_error")) { QMessageBox::critical(nullptr,"Ошибка реестра",registry.value("_registry_error").toString()); return; }
                QJsonObject owners = registry.value("file_owners").toObject(); const QString ownerId = "tools__" + id;
                const QJsonArray files = record.value("files").toArray();
                for (const QJsonValue &fv : files) {
                    const QString rel = fv.toString(); if (!isSafeArchivePath(rel) || isProtectedPath(rel) || !owners.contains(rel)) { QMessageBox::warning(nullptr,"Безопасное удаление невозможно","Некорректная запись файла: " + rel); return; }
                    const QJsonObject info = owners.value(rel).toObject(); QJsonArray other;
                    for (const QJsonValue &ov : info.value("owners").toArray()) if (ov.toString() != ownerId) other.append(ov);
                    if (other.isEmpty() && info.value("original_exists").toBool()) {
                        const QString backupName = info.value("original_backup").toString();
                        if (!QRegularExpression("^[A-Fa-f0-9]{64}\\.bak$").match(backupName).hasMatch() || !QFileInfo::exists(QDir(backupRoot).filePath(backupName))) { QMessageBox::warning(nullptr,"Резервная копия не найдена",rel); return; }
                    } else if (!other.isEmpty()) {
                        const QString payload = QDir(payloadRoot).filePath(other.last().toString() + "/" + rel);
                        if (!QFileInfo::exists(payload)) { QMessageBox::warning(nullptr,"Файл другого пакета не найден",payload); return; }
                    }
                }
                for (const QJsonValue &fv : files) {
                    const QString rel = fv.toString(); QJsonObject info = owners.value(rel).toObject(); QJsonArray other;
                    for (const QJsonValue &ov : info.value("owners").toArray()) if (ov.toString() != ownerId) other.append(ov);
                    const QString target = QDir(simulatorRoot).filePath(rel); QString error;
                    if (!other.isEmpty()) {
                        info.insert("owners",other); owners.insert(rel,info);
                        const QString lastOwner = other.last().toString();
                        const QString payload = QDir(payloadRoot).filePath(lastOwner + "/" + rel);
                        if (QFileInfo::exists(payload) && !copyReplacing(payload,target,&error)) { QMessageBox::warning(nullptr,"Ошибка восстановления",error); return; }
                    } else {
                        if (info.value("original_exists").toBool()) {
                            const QString backup = QDir(backupRoot).filePath(info.value("original_backup").toString());
                            if (!copyReplacing(backup,target,&error)) { QMessageBox::warning(nullptr,"Ошибка восстановления",error); return; }
                            QFile::remove(backup);
                        } else QFile::remove(target);
                        owners.remove(rel);
                    }
                }
                QJsonArray remaining; for (const QJsonValue &v : registry.value("installed_tools").toArray()) if (v.toObject().value("id").toString()!=id) remaining.append(v);
                registry.insert("installed_tools",remaining); registry.insert("file_owners",owners);
                QDir(QDir(payloadRoot).filePath(ownerId)).removeRecursively();
                QString error; if (!saveRegistry(registry,&error)) QMessageBox::critical(nullptr,"Ошибка реестра",error);
                else downloadsStatusLabel->setText("Инструмент " + id + " удалён.");
                if (renderTools && *renderTools) (*renderTools)();
            });
            addToolCard(installedToolsLayout, record.value("display_name_ru").toString(id), record.value("type").toString("Инструмент") + QStringLiteral(" · Версия ") + record.value("version").toString(), buttons);
        }
        if (installedToolsLayout->count() == 0) { auto *label = new QLabel("Скачанные инструменты пока не установлены."); label->setStyleSheet("color:#9fb1c6;"); installedToolsLayout->addWidget(label); }
    };

    QObject::connect(addonTypeFilter, qOverload<int>(&QComboBox::currentIndexChanged), &window,
        [renderAddons, renderTools](int) {
            if (renderAddons && *renderAddons) (*renderAddons)();
            if (renderTools && *renderTools) (*renderTools)();
        });

    *performAssetInstall = [downloadNetwork, downloadsStatusLabel, downloadsProgress, windowPtr = &window,
        launcherConfigPath, simulatorRoot, registryPath, backupRoot, payloadRoot, protectedPaths, isProtectedPath, isSafeArchivePath,
        readRegistry, saveRegistry, copyReplacing, sha256File, simulatorVersionLabel, updateSimulatorButton,
        renderAddons, renderTools, refreshDownloads, refreshSimulatorContent, refreshDocumentation](QJsonObject asset, bool isCore) {
        const QJsonObject registryCheck = readRegistry();
        if (registryCheck.contains("_registry_error")) {
            QMessageBox::critical(windowPtr, "Локальный реестр повреждён", registryCheck.value("_registry_error").toString());
            return;
        }
        const QString name = asset.value("name").toString();
        const QString expectedHash = asset.value("sha256").toString().toUpper();
        const QString assetId = QFileInfo(name).completeBaseName();
        QString addonId = assetId;
        const QString addonVersion = asset.value("addon_version").toString();
        if (!isCore && !addonVersion.isEmpty() && addonId.endsWith("-" + addonVersion)) addonId.chop(addonVersion.size() + 1);
        const QString packageRole = isCore ? QStringLiteral("core") : asset.value("role").toString("addon");
        const bool isToolPackage = packageRole == QStringLiteral("tools");
        const QString packageOwnerId = isToolPackage ? QStringLiteral("tools__") + addonId : addonId;
        if (!isCore && packageRole != QStringLiteral("addon") && !isToolPackage) {
            QMessageBox::warning(windowPtr, "Неизвестный тип пакета", "Поддерживаются только роли addon и tools.");
            return;
        }
        if (isToolPackage) {
            const QString executable = QDir::cleanPath(asset.value("executable").toString().trimmed()).replace('\\', '/');
            if (executable.isEmpty() || executable == "." || executable.startsWith("../") || executable == ".." ||
                QDir::isAbsolutePath(executable) || executable.contains(':')) {
                QMessageBox::warning(windowPtr, "Некорректный манифест", "Для инструмента необходимо указать безопасный относительный путь в поле executable.");
                return;
            }
        }
        if (name.isEmpty() || QFileInfo(name).fileName() != name ||
            !QRegularExpression("^[A-Za-z0-9._-]+\\.7z$", QRegularExpression::CaseInsensitiveOption).match(name).hasMatch() ||
            (!isCore && !QRegularExpression("^[A-Za-z0-9_-]+$").match(addonId).hasMatch()) ||
            !asset.contains("size") || expectedHash.size() != 64) {
            QMessageBox::warning(windowPtr, "Некорректный манифест", "В записи архива отсутствуют корректное имя, размер или SHA-256.");
            return;
        }
        QString sevenZip = QStandardPaths::findExecutable("7z.exe");
        if (sevenZip.isEmpty()) sevenZip = QStandardPaths::findExecutable("7z");
        if (sevenZip.isEmpty()) sevenZip = QStandardPaths::findExecutable("7za.exe");
        const QStringList sevenZipCandidates = {
            QStringLiteral("C:/Program Files/7-Zip/7z.exe"),
            QStringLiteral("C:/Program Files (x86)/7-Zip/7z.exe"),
            QDir(QCoreApplication::applicationDirPath()).filePath("7z.exe"),
            QDir(QCoreApplication::applicationDirPath()).filePath("bin/7z.exe"),
            QDir(simulatorRoot).filePath("bin/7z.exe")
        };
        if (sevenZip.isEmpty()) for (const QString &candidate : sevenZipCandidates)
            if (QFileInfo::exists(candidate)) { sevenZip = candidate; break; }
        if (sevenZip.isEmpty()) {
            QMessageBox::warning(windowPtr, "Не найден 7-Zip",
                "Для распаковки архивов .7z установите 7-Zip и добавьте 7z.exe в PATH "
                "либо положите 7z.exe рядом с лаунчером или в bin симулятора.");
            return;
        }
        const QUrl assetUrl = asset.value("download_url").toString().isEmpty()
            ? QUrl() : QUrl(asset.value("download_url").toString());
        QString sourceConfigXml;
        QFile sourceConfigFile(launcherConfigPath);
        if (sourceConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            sourceConfigXml = QString::fromUtf8(sourceConfigFile.readAll());
            sourceConfigFile.close();
        }
        const QString releaseSource = ConfigXml::readXmlSectionValue(
            sourceConfigXml, "Launcher_settings", "DownloadServer", "github").trimmed().toLower();
        const QString expectedAssetHost = releaseSource == "codeberg" ? QStringLiteral("codeberg.org") : QStringLiteral("github.com");
        if (assetUrl.isEmpty() || !assetUrl.isValid() || assetUrl.scheme() != "https" || assetUrl.host() != expectedAssetHost) {
            downloadsStatusLabel->setText("Не найдена безопасная HTTPS-ссылка на архив " + name + ". Обновите список релизов.");
            return;
        }
        const QString workRoot = QDir::temp().filePath("RRS_Launcher_" + QUuid::createUuid().toString(QUuid::WithoutBraces));
        if (!QDir().mkpath(workRoot)) {
            downloadsStatusLabel->setText("Не удалось создать временную папку загрузки.");
            return;
        }
        const QString archivePath = QDir(workRoot).filePath(name);
        auto *archiveFile = new QFile(archivePath, windowPtr);
        if (!archiveFile->open(QIODevice::WriteOnly)) {
            downloadsStatusLabel->setText("Не удалось создать файл загрузки: " + archiveFile->errorString());
            archiveFile->deleteLater();
            QDir(workRoot).removeRecursively();
            return;
        }
        downloadsProgress->setVisible(true);
        downloadsProgress->setRange(0, 100);
        downloadsProgress->setValue(0);
        downloadsStatusLabel->setText("Загрузка " + name + "...");
        updateSimulatorButton->setEnabled(false);
        const QNetworkRequest request(assetUrl);
        auto *reply = downloadNetwork->get(request);
        QObject::connect(reply, &QNetworkReply::downloadProgress, windowPtr,
            [downloadsProgress](qint64 received, qint64 total) {
                if (total > 0) {
                    downloadsProgress->setRange(0, 100);
                    downloadsProgress->setValue(int((received * 100) / total));
                } else downloadsProgress->setRange(0, 0);
            });
        QObject::connect(reply, &QIODevice::readyRead, windowPtr, [reply, archiveFile]() {
            archiveFile->write(reply->readAll());
        });
        QObject::connect(reply, &QNetworkReply::finished, windowPtr,
            [reply, archiveFile, workRoot, archivePath, expectedHash, sevenZip, name, addonId, addonVersion, asset,
             isCore, packageRole, isToolPackage, packageOwnerId, simulatorRoot, backupRoot, payloadRoot, isProtectedPath, isSafeArchivePath, readRegistry,
             saveRegistry, copyReplacing, sha256File, downloadsStatusLabel, downloadsProgress,
             simulatorVersionLabel, updateSimulatorButton, renderAddons, renderTools, refreshDownloads, refreshSimulatorContent, refreshDocumentation, windowPtr]() {
            archiveFile->write(reply->readAll());
            archiveFile->close();
            if (reply->error() != QNetworkReply::NoError) {
                downloadsStatusLabel->setText("Ошибка загрузки: " + reply->errorString());
                reply->deleteLater(); archiveFile->deleteLater(); QDir(workRoot).removeRecursively();
                downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
            }
            reply->deleteLater(); archiveFile->deleteLater();
            downloadsStatusLabel->setText("Проверка SHA-256...");
            const qint64 expectedSize = asset.value("size").toVariant().toLongLong();
            const qint64 actualSize = QFileInfo(archivePath).size();
            if (expectedSize > 0 && actualSize != expectedSize) {
                downloadsStatusLabel->setText(QString("Размер архива %1 не совпадает с манифестом (%2 вместо %3 байт).")
                    .arg(name).arg(actualSize).arg(expectedSize));
                QDir(workRoot).removeRecursively(); downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
            }
            const QString actualHash = sha256File(archivePath);
            if (actualHash != expectedHash) {
                downloadsStatusLabel->setText("Проверка не пройдена: SHA-256 архива " + name + " не совпадает.");
                QDir(workRoot).removeRecursively(); downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
            }
            downloadsStatusLabel->setText("Проверка структуры архива...");
            QProcess listing;
            listing.start(sevenZip, {"l", "-slt", archivePath});
            if (!listing.waitForStarted(5000) || !listing.waitForFinished(120000) || listing.exitCode() != 0) {
                downloadsStatusLabel->setText("Не удалось прочитать архив через 7-Zip.");
                QDir(workRoot).removeRecursively(); downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
            }
            const QString listingText = QString::fromLocal8Bit(listing.readAllStandardOutput());
            const QStringList lines = listingText.split('\n');
            bool afterArchiveHeader = false;
            for (const QString &line : lines) {
                if (line.startsWith("Path = ")) {
                    const QString archiveEntry = line.mid(7).trimmed();
                    if (!afterArchiveHeader) { afterArchiveHeader = true; continue; }
                    if (!isSafeArchivePath(archiveEntry)) {
                        downloadsStatusLabel->setText("Архив содержит небезопасный путь: " + archiveEntry);
                        QDir(workRoot).removeRecursively(); downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
                    }
                }
                if (line.contains("Symbolic Link =") || line.contains("Hard Link =")) {
                    downloadsStatusLabel->setText("Архив содержит ссылки файловой системы. Установка отменена для безопасности.");
                    QDir(workRoot).removeRecursively(); downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
                }
            }
            const QString extractRoot = QDir(workRoot).filePath("extract");
            QDir().mkpath(extractRoot);
            auto *extractor = new QProcess(windowPtr);
            downloadsStatusLabel->setText("Распаковка " + name + "...");
            downloadsProgress->setRange(0, 0);
            QObject::connect(extractor, &QProcess::finished, windowPtr,
                [extractor, workRoot, extractRoot, archivePath, name, addonId, addonVersion, isCore, packageRole, isToolPackage, packageOwnerId, simulatorRoot,
                 backupRoot, payloadRoot, isProtectedPath, isSafeArchivePath, readRegistry, saveRegistry, copyReplacing,
                 asset, downloadsStatusLabel, downloadsProgress, simulatorVersionLabel, updateSimulatorButton,
                 renderAddons, renderTools, refreshDownloads, refreshSimulatorContent, refreshDocumentation, windowPtr](int exitCode, QProcess::ExitStatus exitStatus) {
                extractor->deleteLater();
                if (exitStatus != QProcess::NormalExit || exitCode != 0) {
                    downloadsStatusLabel->setText("Ошибка распаковки архива " + name + ".");
                    QDir(workRoot).removeRecursively(); downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
                }
                downloadsStatusLabel->setText("Установка файлов...");
                QJsonObject registry = readRegistry();
                QJsonObject fileOwners = registry.value("file_owners").toObject();
                QString error;
                if (isToolPackage) {
                    const QString executable = QDir::cleanPath(asset.value("executable").toString()).replace('\\', '/');
                    if (!QFileInfo::exists(QDir(extractRoot).filePath(executable)))
                        error = "В архиве инструмента не найден исполняемый файл, указанный в manifest.json: " + executable;
                }
                QDirIterator it(extractRoot, QDir::Files | QDir::NoSymLinks | QDir::Hidden, QDirIterator::Subdirectories);
                QStringList installedFiles;
                while (it.hasNext() && error.isEmpty()) {
                    const QString source = it.next();
                    const QString rel = QDir(extractRoot).relativeFilePath(source).replace('\\', '/');
                    if (!isSafeArchivePath(rel) || isProtectedPath(rel)) continue;
                    const QString target = QDir(simulatorRoot).filePath(rel);
                    if (isCore) {
                        if (fileOwners.contains(rel)) {
                            QJsonObject ownerInfo = fileOwners.value(rel).toObject();
                            QString backupName = ownerInfo.value("original_backup").toString();
                            if (backupName.isEmpty())
                                backupName = QString::fromLatin1(QCryptographicHash::hash(rel.toUtf8(), QCryptographicHash::Sha256).toHex()) + ".bak";
                            const QString backup = QDir(backupRoot).filePath(backupName);
                            if (!copyReplacing(source, backup, &error)) break;
                            ownerInfo.insert("original_exists", true);
                            ownerInfo.insert("original_backup", backupName);
                            fileOwners.insert(rel, ownerInfo);
                            continue; // Не перезаписываем активный файл дополнения.
                        }
                        if (!copyReplacing(source, target, &error)) break;
                    } else {
                        const QString addonPayload = QDir(payloadRoot).filePath(packageOwnerId + "/" + rel);
                        if (!copyReplacing(source, addonPayload, &error)) break;
                        QJsonObject ownerInfo = fileOwners.value(rel).toObject();
                        QJsonArray owners = ownerInfo.value("owners").toArray();
                        if (owners.isEmpty()) {
                            const bool existed = QFileInfo::exists(target);
                            ownerInfo.insert("original_exists", existed);
                            if (existed) {
                                const QString backupName = QString::fromLatin1(QCryptographicHash::hash(rel.toUtf8(), QCryptographicHash::Sha256).toHex()) + ".bak";
                                const QString backup = QDir(backupRoot).filePath(backupName);
                                if (!copyReplacing(target, backup, &error)) break;
                                ownerInfo.insert("original_backup", backupName);
                            }
                        }
                        bool ownerAlreadyRegistered = false;
                        for (const QJsonValue &ownerValue : owners)
                            if (ownerValue.toString() == packageOwnerId) ownerAlreadyRegistered = true;
                        if (!ownerAlreadyRegistered) owners.append(packageOwnerId);
                        ownerInfo.insert("owners", owners);
                        fileOwners.insert(rel, ownerInfo);
                        if (!copyReplacing(addonPayload, target, &error)) break;
                        installedFiles.append(rel);
                    }
                }
                if (!error.isEmpty()) {
                    downloadsStatusLabel->setText("Ошибка установки: " + error);
                    QDir(workRoot).removeRecursively(); downloadsProgress->setVisible(false); updateSimulatorButton->setEnabled(true); return;
                }
                registry.insert("file_owners", fileOwners);
                if (isCore) {
                    QJsonObject sim = registry.value("simulator").toObject();
                    sim.insert("version", QFileInfo(name).completeBaseName().mid(QStringLiteral("RRS-").size()));
                    sim.insert("archive", name);
                    sim.insert("installed_at", QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
                    registry.insert("simulator", sim);
                } else {
                    const QString registryArrayName = isToolPackage ? QStringLiteral("installed_tools") : QStringLiteral("installed_addons");
                    QJsonArray installed = registry.value(registryArrayName).toArray();
                    QJsonArray remainingAddons;
                    for (const QJsonValue &installedValue : installed)
                        if (installedValue.toObject().value("id").toString() != addonId) remainingAddons.append(installedValue);
                    installed = remainingAddons;
                    QJsonObject addon;
                    addon.insert("id", addonId);
                    addon.insert("role", packageRole);
                    if (isToolPackage) addon.insert("executable", asset.value("executable").toString());
                    addon.insert("version", addonVersion);
                    addon.insert("display_name_ru", asset.value("display_name_ru").toString(addonId));
                    addon.insert("type", asset.value("type").toString("other"));
                    addon.insert("archive", name);
                    addon.insert("sha256", asset.value("sha256").toString().toUpper());
                    addon.insert("size", asset.value("size"));
                    addon.insert("image_path", asset.value("image_path").toString());
                    addon.insert("description_path", asset.value("description_path").toString());
                    addon.insert("installed_at", QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
                    QJsonArray files;
                    for (const QString &rel : installedFiles) files.append(rel);
                    addon.insert("files", files);
                    installed.append(addon);
                    registry.insert(registryArrayName, installed);
                }
                if (!saveRegistry(registry, &error)) {
                    downloadsStatusLabel->setText("Файлы установлены, но не удалось сохранить installed_rrs.json: " + error);
                } else {
                    downloadsStatusLabel->setText(isCore ? "Симулятор обновлён. Защищённые файлы лаунчера сохранены."
                        : (isToolPackage ? "Инструмент " : "Дополнение ") + addonId + " установлено.");
                }
                simulatorVersionLabel->setText("Установленная версия RRS: " +
                    registry.value("simulator").toObject().value("version").toString("не определена"));
                QDir(workRoot).removeRecursively();
                downloadsProgress->setRange(0, 100); downloadsProgress->setValue(100);
                QTimer::singleShot(1200, downloadsProgress, [downloadsProgress] { downloadsProgress->setVisible(false); });
                updateSimulatorButton->setEnabled(true);
                // Полная повторная инвентаризация содержимого после установки ядра или дополнения.
                // Сканер проверяет конфигурации поездов/ПЕ, ссылки на модели, маршруты и обязательные настройки.
                const SimulatorContentReport contentReport = SimulatorContentScanner::scan(simulatorRoot);
                QStringList reportDetails = contentReport.issues;
                if (reportDetails.size() > 12) {
                    reportDetails = reportDetails.mid(0, 12);
                    reportDetails << QStringLiteral("… и ещё замечаний: %1").arg(contentReport.issues.size() - 12);
                }
                downloadsStatusLabel->setText(contentReport.summary());
                downloadsStatusLabel->setToolTip(reportDetails.join("\n"));
                // Обновляем реальные списки UI, а не только диагностический отчёт.
                refreshSimulatorContent();
                const QString launcherSettingsFile = QDir(simulatorRoot).filePath("cfg/launcher/launcher_settings.xml");
                const QString settingsFile = QDir(simulatorRoot).filePath("cfg/settings.xml");
                if (!QFileInfo::exists(settingsFile) || !QFileInfo::exists(launcherSettingsFile)) {
                    QStringList missing;
                    if (!QFileInfo::exists(settingsFile)) missing << "cfg/settings.xml";
                    if (!QFileInfo::exists(launcherSettingsFile)) missing << "cfg/launcher/launcher_settings.xml";
                    downloadsStatusLabel->setText("Установка завершена. Не найдены файлы: " + missing.join(", "));
                } else {
                    downloadsStatusLabel->setText(contentReport.summary() + " Списки поездов, ПЕ и маршрутов обновлены.");
                }
                (*renderAddons)();
                if (renderTools && *renderTools) (*renderTools)();
                // Обновляем список PDF после установки симулятора, дополнения или инструмента.
                if (refreshDocumentation && *refreshDocumentation) (*refreshDocumentation)();
                if (refreshDownloads) (*refreshDownloads)();
            });
            QObject::connect(extractor, &QProcess::errorOccurred, windowPtr,
                [extractor, workRoot, downloadsStatusLabel, downloadsProgress, updateSimulatorButton](QProcess::ProcessError) {
                if (extractor->state() == QProcess::NotRunning) {
                    downloadsStatusLabel->setText("Не удалось запустить 7-Zip для распаковки архива.");
                    QDir(workRoot).removeRecursively();
                    downloadsProgress->setVisible(false);
                    updateSimulatorButton->setEnabled(true);
                    extractor->deleteLater();
                }
            });
            extractor->start(sevenZip, {"x", archivePath, "-o" + extractRoot, "-y", "-bsp1"});
        });
    };

    *refreshDownloads = [downloadNetwork, downloadsStatusLabel, checkUpdatesButton, updateSimulatorButton,
        manifestState, assetUrls, renderAddons, renderTools, readRegistry, simulatorVersionLabel, performAssetInstall,
        simulatorRoot, launcherConfigPath, windowPtr = &window]() {
        checkUpdatesButton->setEnabled(false);
        updateSimulatorButton->setEnabled(false);
        QFile sourceConfigFile(launcherConfigPath);
        QString sourceConfigXml;
        if (sourceConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            sourceConfigXml = QString::fromUtf8(sourceConfigFile.readAll());
            sourceConfigFile.close();
        }
        const QString releaseSource = ConfigXml::readXmlSectionValue(
            sourceConfigXml, "Launcher_settings", "DownloadServer", "github").trimmed().toLower();
        const bool useCodeberg = releaseSource == "codeberg";
        const QString sourceName = useCodeberg ? QStringLiteral("Codeberg") : QStringLiteral("GitHub");
        // GitHub и Codeberg содержат одинаковые релизы, но у зеркал могут
        // отличаться имена тегов. Для Codeberg используется тег RM_RRS-releases.
        const QUrl apiUrl = useCodeberg
            ? QUrl("https://codeberg.org/api/v1/repos/RRS-dev/RM_RRS-releases/releases/tags/RM_RRS-releases")
            : QUrl("https://api.github.com/repos/Ulovskii2017/RM_RRS-releases/releases/tags/RRS_launcher_settings");
        downloadsStatusLabel->setText("Получение списка файлов релиза " + sourceName + "...");
        QNetworkRequest request(apiUrl);
        request.setRawHeader("Accept", "application/json");
        request.setRawHeader("User-Agent", "RM-RRS-Launcher");
        // Не оставляем проверку обновлений в вечном состоянии ожидания,
        // если GitHub/Codeberg или прокси не отвечают.
        request.setTransferTimeout(20000);
        auto *releaseReply = downloadNetwork->get(request);
        QObject::connect(releaseReply, &QNetworkReply::finished, windowPtr,
            [releaseReply, downloadNetwork, downloadsStatusLabel, checkUpdatesButton, updateSimulatorButton,
             manifestState, assetUrls, renderAddons, renderTools, readRegistry, simulatorVersionLabel, performAssetInstall,
             simulatorRoot, sourceName, useCodeberg, windowPtr]() {
            const QByteArray body = releaseReply->readAll();
            const QString networkError = releaseReply->errorString();
            const bool ok = releaseReply->error() == QNetworkReply::NoError;
            releaseReply->deleteLater();
            if (!ok) {
                downloadsStatusLabel->setText("Не удалось получить релиз " + sourceName + ": " + networkError);
                checkUpdatesButton->setEnabled(true); return;
            }
            const QJsonDocument releaseDoc = QJsonDocument::fromJson(body);
            if (!releaseDoc.isObject()) {
                downloadsStatusLabel->setText(sourceName + " вернул некорректные данные о релизе.");
                checkUpdatesButton->setEnabled(true); return;
            }
            assetUrls->clear();
            const QJsonArray releaseAssets = releaseDoc.object().value("assets").toArray();
            for (const QJsonValue &v : releaseAssets) {
                const QJsonObject a = v.toObject();
                assetUrls->insert(a.value("name").toString(), QUrl(a.value("browser_download_url").toString()));
            }
            const QUrl manifestUrl = assetUrls->value("manifest.json");
            const QString expectedReleaseHost = useCodeberg ? QStringLiteral("codeberg.org") : QStringLiteral("github.com");
            if (manifestUrl.isEmpty() || !manifestUrl.isValid() || manifestUrl.scheme() != "https" || manifestUrl.host() != expectedReleaseHost) {
                downloadsStatusLabel->setText("В релизе RRS_launcher_settings на " + sourceName + " не найден безопасный manifest.json.");
                checkUpdatesButton->setEnabled(true); return;
            }
            downloadsStatusLabel->setText("Загрузка manifest.json...");
            QNetworkRequest manifestRequest(manifestUrl);
            manifestRequest.setRawHeader("User-Agent", "RM-RRS-Launcher");
            manifestRequest.setTransferTimeout(20000);
            auto *manifestReply = downloadNetwork->get(manifestRequest);
            QObject::connect(manifestReply, &QNetworkReply::finished, windowPtr,
                [manifestReply, downloadsStatusLabel, checkUpdatesButton, updateSimulatorButton,
                 manifestState, assetUrls, renderAddons, renderTools, readRegistry, simulatorVersionLabel, performAssetInstall,
                 simulatorRoot, sourceName, windowPtr]() {
                const QByteArray json = manifestReply->readAll();
                const QString errorText = manifestReply->errorString();
                const bool networkOk = manifestReply->error() == QNetworkReply::NoError;
                manifestReply->deleteLater();
                if (!networkOk) {
                    downloadsStatusLabel->setText("Не удалось скачать manifest.json с " + sourceName + ": " + errorText);
                    checkUpdatesButton->setEnabled(true); return;
                }
                QJsonParseError parseError;
                const QJsonDocument doc = QJsonDocument::fromJson(json, &parseError);
                if (!doc.isObject() || !doc.object().value("files").isArray()) {
                    downloadsStatusLabel->setText("manifest.json повреждён или имеет неизвестную структуру: " + parseError.errorString());
                    checkUpdatesButton->setEnabled(true); return;
                }
                *manifestState = doc.object();
                QJsonArray enriched;
                for (const QJsonValue &v : doc.object().value("files").toArray()) {
                    QJsonObject asset = v.toObject();
                    const QString name = asset.value("name").toString();
                    asset.insert("download_url", assetUrls->value(name).toString());
                    enriched.append(asset);
                }
                manifestState->insert("files", enriched);
                const QString remoteVersion = manifestState->value("version").toString();
                const bool simulatorInstalled = QFileInfo::exists(QDir(simulatorRoot).filePath("bin/simulator.exe"));
                const QString localVersion = readRegistry().value("simulator").toObject().value("version").toString("не определена");
                const QVersionNumber local = QVersionNumber::fromString(localVersion);
                const QVersionNumber remote = QVersionNumber::fromString(remoteVersion);
                bool coreArchiveAvailable = false;
                for (const QJsonValue &v : manifestState->value("files").toArray()) {
                    const QJsonObject a = v.toObject();
                    if (a.value("role").toString() == "core" && !a.value("download_url").toString().isEmpty()) {
                        coreArchiveAvailable = true;
                        break;
                    }
                }
                const bool updateAvailable = simulatorInstalled && !remote.isNull() &&
                    (local.isNull() || QVersionNumber::compare(remote, local) > 0);
                // Уведомляем и о доступной первой установке, и об обновлении.
                // Диалог показываем только после завершения проверки и отображения главного окна.
                const bool freshInstallAvailable = !simulatorInstalled && coreArchiveAvailable;

                // Дополнения проверяются по тем же правилам версий, что и сам симулятор:
                // уведомляем о новой версии установленного пакета и о несовместимости
                // установленного пакета с текущей версией RRS.
                QStringList addonUpdateMessages;
                QStringList addonIncompatibleMessages;
                const QJsonArray installedAddonRecords = readRegistry().value("installed_addons").toArray();
                const QVersionNumber installedSimulatorVersion = QVersionNumber::fromString(localVersion);
                const QVersionNumber targetSimulatorVersion = (!remote.isNull() && (installedSimulatorVersion.isNull() || QVersionNumber::compare(remote, installedSimulatorVersion) > 0))
                    ? remote : installedSimulatorVersion;
                for (const QJsonValue &installedValue : installedAddonRecords) {
                    const QJsonObject installedAddon = installedValue.toObject();
                    const QString installedId = installedAddon.value("id").toString();
                    const QString installedAddonVersion = installedAddon.value("version").toString();
                    for (const QJsonValue &manifestValue : manifestState->value("files").toArray()) {
                        const QJsonObject manifestAddon = manifestValue.toObject();
                        if (manifestAddon.value("role").toString() != "addon") continue;
                        const QString archiveName = manifestAddon.value("name").toString();
                        const QString remoteAddonVersion = manifestAddon.value("addon_version").toString();
                        QString remoteId = QFileInfo(archiveName).completeBaseName();
                        const QString versionSuffix = "-" + remoteAddonVersion;
                        if (!remoteAddonVersion.isEmpty() && remoteId.endsWith(versionSuffix)) remoteId.chop(versionSuffix.size());
                        if (remoteId != installedId) continue;
                        const QString addonName = manifestAddon.value("display_name_ru").toString(installedId);
                        const QVersionNumber installedAddonSemver = QVersionNumber::fromString(installedAddonVersion);
                        const QVersionNumber remoteAddonSemver = QVersionNumber::fromString(remoteAddonVersion);
                        if (!remoteAddonSemver.isNull() && (installedAddonSemver.isNull() || QVersionNumber::compare(remoteAddonSemver, installedAddonSemver) > 0))
                            addonUpdateMessages.append(QString("%1: установлена %2, доступна %3").arg(addonName, installedAddonVersion, remoteAddonVersion));
                        const QJsonObject compat = manifestAddon.value("compatible_with").toObject();
                        const QVersionNumber minRrs = QVersionNumber::fromString(compat.value("min").toString());
                        const QVersionNumber maxRrs = QVersionNumber::fromString(compat.value("max").toString());
                        const bool worksWithTargetRrs = !simulatorInstalled ||
                            ((minRrs.isNull() || (!targetSimulatorVersion.isNull() && QVersionNumber::compare(targetSimulatorVersion, minRrs) >= 0)) &&
                             (maxRrs.isNull() || (!targetSimulatorVersion.isNull() && QVersionNumber::compare(targetSimulatorVersion, maxRrs) <= 0)));
                        if (simulatorInstalled && !worksWithTargetRrs)
                            addonIncompatibleMessages.append(QString("%1: дополнение не совместимо с версией RRS %2 (%3–%4)")
                                .arg(addonName, targetSimulatorVersion.toString(),
                                     compat.value("min").toString("любая"), compat.value("max").toString("любая")));
                        break;
                    }
                }
                if (!addonUpdateMessages.isEmpty() || !addonIncompatibleMessages.isEmpty()) {
                    const QString updateText = addonUpdateMessages.isEmpty() ? QString() :
                        QStringLiteral("Доступны обновления дополнений:\n• ") + addonUpdateMessages.join(QStringLiteral("\n• "));
                    const QString incompatibleText = addonIncompatibleMessages.isEmpty() ? QString() :
                        QStringLiteral("Установленные дополнения несовместимы с текущей версией симулятора:\n• ") + addonIncompatibleMessages.join(QStringLiteral("\n• "));
                    QString combined = updateText;
                    if (!combined.isEmpty() && !incompatibleText.isEmpty()) combined += QStringLiteral("\n\n");
                    combined += incompatibleText;
                    QTimer::singleShot(400, windowPtr, [windowPtr, combined]() {
                        QMessageBox box(windowPtr);
                        box.setIcon(QMessageBox::Information);
                        box.setWindowTitle(QStringLiteral("Обновления дополнений RRS"));
                        box.setText(QStringLiteral("Для установленных дополнений обнаружены изменения."));
                        box.setInformativeText(combined + QStringLiteral("\n\nОткройте раздел «Загрузки» или «Дополнения» для управления пакетами."));
                        box.setStandardButtons(QMessageBox::Ok);
                        box.exec();
                    });
                }
                if (updateAvailable || freshInstallAvailable) {
                    QTimer::singleShot(250, windowPtr, [windowPtr, localVersion, remoteVersion, updateAvailable, freshInstallAvailable]() {
                        QMessageBox messageBox;
                        messageBox.setIcon(QMessageBox::Information);
                        if (freshInstallAvailable) {
                            messageBox.setWindowTitle(QStringLiteral("Доступно скачивание RRS"));
                            messageBox.setText(QStringLiteral("Russian Railway Simulator доступен для скачивания."));
                            messageBox.setInformativeText(
                                QStringLiteral("Доступная версия: %1\n\nОткройте раздел «Загрузки», чтобы скачать и установить симулятор.")
                                    .arg(remoteVersion));
                        } else {
                            messageBox.setWindowTitle(QStringLiteral("Доступно обновление RRS"));
                            messageBox.setText(QStringLiteral("Вышла новая версия Russian Railway Simulator."));
                            messageBox.setInformativeText(
                                QStringLiteral("Установленная версия: %1\nНовая версия: %2\n\nОткройте раздел «Загрузки», чтобы установить обновление.")
                                    .arg(localVersion, remoteVersion));
                        }
                        messageBox.setStandardButtons(QMessageBox::Ok);
                        messageBox.exec();
                    });
                }
                if (!simulatorInstalled) {
                    simulatorVersionLabel->setText("Симулятор RRS не установлен");
                    updateSimulatorButton->setText("Скачать симулятор");
                    updateSimulatorButton->setEnabled(coreArchiveAvailable);
                    updateSimulatorButton->setStyleSheet("QPushButton { background:#27834a; border:1px solid #43ad68; color:white; font-weight:bold; } QPushButton:hover { background:#329b5a; }");
                    downloadsStatusLabel->setText(coreArchiveAvailable ? ("Доступно скачивание симулятора версии " + remoteVersion + ".") : "Архив симулятора пока недоступен.");
                } else {
                    simulatorVersionLabel->setText(updateAvailable
                        ? "Установленная версия RRS: " + localVersion + " · Доступна: " + remoteVersion
                        : "Установленная версия RRS: " + localVersion);
                    updateSimulatorButton->setText(updateAvailable ? "Обновить симулятор" : "Симулятор актуален");
                    updateSimulatorButton->setEnabled(updateAvailable);
                    updateSimulatorButton->setStyleSheet(updateAvailable
                        ? "QPushButton { background:#27834a; border:1px solid #43ad68; color:white; font-weight:bold; } QPushButton:hover { background:#329b5a; }"
                        : QString());
                    downloadsStatusLabel->setText(updateAvailable ? "Доступно обновление симулятора." : "Установлена актуальная версия симулятора.");
                }
                checkUpdatesButton->setEnabled(true);
                (*renderAddons)();
                if (renderTools && *renderTools) (*renderTools)();
                QObject::disconnect(updateSimulatorButton, nullptr, nullptr, nullptr);
                QObject::connect(updateSimulatorButton, &QPushButton::clicked, updateSimulatorButton,
                    [manifestState, performAssetInstall, updateSimulatorButton, simulatorRoot]() {
                    const bool alreadyInstalled = QFileInfo::exists(QDir(simulatorRoot).filePath("bin/simulator.exe"));
                    // The verified manifest's top-level version is the canonical simulator version.
                    // Some older manifests also carry a version on the core archive entry, so use
                    // that only as a compatibility fallback.
                    QString simulatorVersion = manifestState->value("version").toString().trimmed();
                    if (simulatorVersion.isEmpty()) {
                        for (const QJsonValue &value : manifestState->value("files").toArray()) {
                            const QJsonObject item = value.toObject();
                            if (item.value("role").toString() == "core") {
                                simulatorVersion = item.value("version").toString().trimmed();
                                break;
                            }
                        }
                    }
                    const QString confirmationText = QString("Вы хотите скачать и установить Russian Railway Simulator версии %1?")
                        .arg(simulatorVersion.isEmpty() ? QStringLiteral("не определена в манифесте") : simulatorVersion);
                    const auto answer = QMessageBox::question(updateSimulatorButton, alreadyInstalled ? "Обновление RRS" : "Установка RRS",
                        confirmationText + (alreadyInstalled ? "\n\nПеред обновлением закройте симулятор и все его дополнительные окна." : QString()),
                        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
                    if (answer != QMessageBox::Yes) return;
                    for (const QJsonValue &v : manifestState->value("files").toArray()) {
                        const QJsonObject a = v.toObject();
                        if (a.value("role").toString() == "core") { (*performAssetInstall)(a, true); return; }
                    }
                });
            });
        });
    };

    QObject::connect(checkUpdatesButton, &QPushButton::clicked, &window, [refreshDownloads] { (*refreshDownloads)(); });
    downloadsLayout->addWidget(downloadsPanel, 1);
    pages->addWidget(downloadsPage);

    pages->addWidget(screenshotsPage);
    pages->addWidget(settingsPage);

    // OpenGL-просмотрщик встроен в QWidget-иерархию страницы;
    // QOpenGLWidget самостоятельно управляет контекстом при показе/скрытии страницы.

    QObject::connect(loginButton, &QPushButton::clicked, &window, [&window] {
        QMessageBox::information(&window, "Учётная запись RRS",
            "Окно авторизации будет подключено после определения официального сервиса учётных записей RRS.");
    });

    for (int i = 0; i < mainMenuButtons.size(); ++i) {
        QObject::connect(mainMenuButtons[i], &QPushButton::clicked, pages,
            [pages, i, settingsPage, mainMenuButtons, confirmSettingsLeave, unitPreview, trainsPage] {
            if (pages->currentWidget() == settingsPage && !confirmSettingsLeave()) {
                if (mainMenuButtons.size() > 9) mainMenuButtons[9]->setChecked(true);
                return;
            }
            if (i >= 0 && i < pages->count()) {
                // Прячем native surface до смены страницы, чтобы она не успела
                // перекрыть первый кадр интерфейса следующей вкладки.
                // QOpenGLWidget автоматически управляет контекстом при показе и скрытии страницы.
                pages->setCurrentIndex(i);
            }
        });
    }

    auto updateFreeRideDescription = [detailsTitle, detailsText, scenarios,
                                      routeSelector, addedTrainsList, scenarioStartPoint,
                                      scenarioStartDirection, scenarioTrajectory,
                                      scenarioTrajectoryDirection, scenarioCoordinate,
                                      scenarioDate, scenarioTime, scenarioSystemTime]() {
        auto currentText = [](QComboBox *combo) {
            return combo->currentIndex() > 0 ? combo->currentText() : QString("не выбрано");
        };
        QListWidgetItem *item = scenarios->currentItem();
        const bool savedScenarioSelected = (item != nullptr);
        if (savedScenarioSelected) {
            detailsTitle->setText(item->text());
            const QString scenarioDescription = item->data(Qt::UserRole + 1).toString();
            detailsText->setText(scenarioDescription.isEmpty()
                ? QString("Сценарий RRS (Lua).") : scenarioDescription);
        } else {
            // В режиме свободной поездки описание не отображается.
            detailsTitle->clear();
            detailsText->clear();
        }
    };

    QObject::connect(scenarios, &QListWidget::currentItemChanged, &window,
        [updateFreeRideDescription](QListWidgetItem *, QListWidgetItem *) {
            updateFreeRideDescription();
        });

    // Любое изменение параметров свободной поездки переключает лаунчер
    // из режима сохранённого сценария в режим собственной конфигурации.
    auto switchToFreeRideMode = [scenarios, updateFreeRideDescription]() {
        if (scenarios->currentRow() >= 0) {
            const QSignalBlocker blocker(scenarios);
            scenarios->setCurrentRow(-1);
            scenarios->clearSelection();
        }
        updateFreeRideDescription();
    };

    // Точки старта читаются из topology/waypoints.conf выбранного маршрута.
    // Формат строки: название, имя траектории, код направления, координата, доп. поле.
    auto loadRouteWaypoints = [routeSelector, scenarioStartPoint, scenarioStartDirection]() {
        const QSignalBlocker pointBlocker(scenarioStartPoint);
        scenarioStartPoint->clear();
        scenarioStartPoint->addItem(QString(), QString());

        const QString routePath = routeSelector->currentData().toString();
        if (routePath.isEmpty()) return;

        const QString waypointsPath = QDir(routePath).filePath("topology/waypoints.conf");
        QFile waypointsFile(waypointsPath);
        if (!waypointsFile.open(QIODevice::ReadOnly | QIODevice::Text)) return;

        const int selectedDirectionCode = scenarioStartDirection->currentIndex() == 1 ? -1 : 1;
        QTextStream stream(&waypointsFile);
        while (!stream.atEnd()) {
            QString line = stream.readLine().trimmed();
            if (line.startsWith(QChar(0xFEFF))) line.remove(0, 1);
            if (line.isEmpty() || line.startsWith('#')) continue;

            const QStringList fields = line.split(QRegularExpression("\\t+"), Qt::KeepEmptyParts);
            if (fields.size() < 4) continue;

            const QString pointName = fields.at(0).trimmed();
            const QString trajectoryName = fields.at(1).trimmed();
            bool directionOk = false;
            const int directionCode = fields.at(2).trimmed().toInt(&directionOk);
            bool coordinateOk = false;
            const double coordinate = fields.at(3).trimmed().toDouble(&coordinateOk);
            if (pointName.isEmpty() || trajectoryName.isEmpty() || !directionOk || !coordinateOk)
                continue;
            if (directionCode != selectedDirectionCode) continue;

            const int row = scenarioStartPoint->count();
            scenarioStartPoint->addItem(pointName);
            scenarioStartPoint->setItemData(row, trajectoryName, Qt::UserRole);
            scenarioStartPoint->setItemData(row, directionCode, Qt::UserRole + 1);
            scenarioStartPoint->setItemData(row, coordinate, Qt::UserRole + 2);
        }
        scenarioStartPoint->setCurrentIndex(0);
    };

    // При выборе точки автоматически заполняем связанную траекторию,
    // направление на ней и координату из четвёртого столбца конфигурации.
    QObject::connect(scenarioStartPoint, QOverload<int>::of(&QComboBox::currentIndexChanged), &window,
        [routeSelector, scenarioStartPoint, scenarioTrajectory, scenarioTrajectoryDirection, scenarioCoordinate](int index) {
            if (index <= 0) return;

            const QString trajectoryName = scenarioStartPoint->itemData(index, Qt::UserRole).toString();
            const int directionCode = scenarioStartPoint->itemData(index, Qt::UserRole + 1).toInt();
            const double coordinate = scenarioStartPoint->itemData(index, Qt::UserRole + 2).toDouble();

            int trajectoryIndex = -1;
            for (int i = 1; i < scenarioTrajectory->count(); ++i) {
                const QString path = scenarioTrajectory->itemData(i).toString();
                if (QFileInfo(path).completeBaseName() == trajectoryName ||
                    scenarioTrajectory->itemText(i) == trajectoryName) {
                    trajectoryIndex = i;
                    break;
                }
            }
            if (trajectoryIndex < 0) {
                const QString routePath = routeSelector->currentData().toString();
                const QString trajectoryDirectory = QDir(routePath).filePath("topology/trajectories");
                const QString trajectoryPath = QDir(trajectoryDirectory).filePath(trajectoryName + ".traj");
                scenarioTrajectory->addItem(trajectoryName, trajectoryPath);
                trajectoryIndex = scenarioTrajectory->count() - 1;
            }
            // Автоматическая установка траектории из точки старта не должна
            // восприниматься как ручное изменение траектории пользователем.
            {
                const QSignalBlocker trajectoryBlocker(scenarioTrajectory);
                scenarioTrajectory->setCurrentIndex(trajectoryIndex);
            }
            scenarioTrajectoryDirection->setCurrentIndex(directionCode == 1 ? 1 : 2);
            scenarioCoordinate->setValue(coordinate);
            // Точка старта из waypoints.conf сама задаёт корректную координату,
            // даже если значение совпало с уже установленным и valueChanged не сработал.
            scenarioCoordinate->setProperty("coordinateConfirmed", true);
        });

    // Если пользователь вручную меняет стартовую траекторию после выбора
    // точки старта, сбрасываем точку: её координата и направление относятся
    // к прежней траектории.
    QObject::connect(scenarioTrajectory, QOverload<int>::of(&QComboBox::currentIndexChanged), &window,
        [scenarioStartPoint](int) {
            if (scenarioStartPoint->currentIndex() > 0)
                scenarioStartPoint->setCurrentIndex(0);
        });

    QObject::connect(scenarioStartDirection, QOverload<int>::of(&QComboBox::currentIndexChanged), &window,
        [loadRouteWaypoints](int) { loadRouteWaypoints(); });

    QObject::connect(addedTrainsList, &QListWidget::itemChanged, &window,
        [switchToFreeRideMode](QListWidgetItem *) { switchToFreeRideMode(); });
    QObject::connect(addedTrainsList->model(), &QAbstractItemModel::rowsInserted, &window,
        [switchToFreeRideMode](const QModelIndex &, int, int) { switchToFreeRideMode(); });
    QObject::connect(addedTrainsList->model(), &QAbstractItemModel::rowsRemoved, &window,
        [switchToFreeRideMode](const QModelIndex &, int, int) { switchToFreeRideMode(); });

    for (auto *combo : {static_cast<QComboBox *>(scenarioTrain),
                        static_cast<QComboBox *>(scenarioStartPoint), static_cast<QComboBox *>(scenarioStartDirection),
                        static_cast<QComboBox *>(scenarioTrajectory), static_cast<QComboBox *>(scenarioTrajectoryDirection)}) {
        QObject::connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged), &window,
            [switchToFreeRideMode](int) { switchToFreeRideMode(); });
    }
    QObject::connect(scenarioCoordinate, QOverload<double>::of(&QDoubleSpinBox::valueChanged), &window,
        [switchToFreeRideMode](double) { switchToFreeRideMode(); });
    QObject::connect(scenarioDate, &QDateEdit::dateChanged, &window,
        [switchToFreeRideMode](const QDate &) { switchToFreeRideMode(); });
    QObject::connect(scenarioTime, &QTimeEdit::timeChanged, &window,
        [switchToFreeRideMode](const QTime &) { switchToFreeRideMode(); });
    QObject::connect(scenarioSystemTime, &QCheckBox::toggled, &window,
        [switchToFreeRideMode](bool) { switchToFreeRideMode(); });

    // Загружаем реальные Lua-сценарии выбранного маршрута.
    auto loadRouteScenarios = [routeSelector, scenarios, scenarioTrajectory, updateFreeRideDescription]() {
        scenarios->clear();
        scenarioTrajectory->clear();
        scenarioTrajectory->addItem(QString(), QString());
        const QString routePath = routeSelector->currentData().toString();
        if (routePath.isEmpty()) {
            updateFreeRideDescription();
            return;
        }

        // Загружаем все файлы траекторий выбранного маршрута.
        const QString trajectoriesPath = QDir(routePath).filePath("topology/trajectories");
        const QFileInfoList trajectoryFiles = QDir(trajectoriesPath).entryInfoList(
            {"*.traj"}, QDir::Files, QDir::Name | QDir::IgnoreCase);
        for (const QFileInfo &trajectoryInfo : trajectoryFiles) {
            scenarioTrajectory->addItem(trajectoryInfo.completeBaseName(), trajectoryInfo.absoluteFilePath());
        }

        const QDir scenariosDir(QDir(routePath).filePath("scenarios"));
        const QFileInfoList scenarioDirs = scenariosDir.entryInfoList(
            QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name | QDir::IgnoreCase);

        for (const QFileInfo &scenarioDirInfo : scenarioDirs) {
            // startup используется лаунчером для временного сценария свободной поездки
            // и не должен появляться в списке пользовательских сценариев.
            if (scenarioDirInfo.fileName().compare(QStringLiteral("startup"), Qt::CaseInsensitive) == 0)
                continue;
            const QString mainLuaPath = QDir(scenarioDirInfo.absoluteFilePath()).filePath("main.lua");
            if (!QFileInfo::exists(mainLuaPath))
                continue;

            QString displayName = scenarioDirInfo.fileName();
            QString description;
            QFile readmeFile(QDir(scenarioDirInfo.absoluteFilePath()).filePath("README.md"));
            if (readmeFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                const QString readme = QString::fromUtf8(readmeFile.readAll()).trimmed();
                const QStringList lines = readme.split(QRegularExpression("\\r?\\n"));
                if (!lines.isEmpty()) {
                    const QRegularExpression headingExpression("^\\s*#+\\s*(.+?)\\s*$");
                    const auto headingMatch = headingExpression.match(lines.first());
                    if (headingMatch.hasMatch()) {
                        displayName = headingMatch.captured(1).trimmed();
                        description = lines.mid(1).join("\n").trimmed();
                    } else {
                        description = readme;
                    }
                }
            }

            auto *item = new QListWidgetItem(displayName, scenarios);
            item->setData(Qt::UserRole, mainLuaPath);
            item->setData(Qt::UserRole + 1, description);
        }

        scenarios->setCurrentRow(-1);
        scenarios->clearSelection();
        updateFreeRideDescription();
    };

    // При смене маршрута сбрасываем конфигурацию свободной поездки:
    // параметры, выбранные для предыдущего маршрута, не должны переноситься
    // на новый маршрут. Список уже добавленных поездов также очищается.
    QObject::connect(routeSelector, QOverload<int>::of(&QComboBox::currentIndexChanged), &window,
        [loadRouteScenarios, loadRouteWaypoints, scenarioTrain, scenarioStartPoint,
         scenarioStartDirection, scenarioTrajectoryDirection, scenarioCoordinate,
         scenarioDate, scenarioTime, scenarioSystemTime, addedTrainsList,
         removeConfiguredTrainButton, updateScenarioDateTimeEnabled](int) {
            const QSignalBlocker trainBlocker(scenarioTrain);
            const QSignalBlocker pointBlocker(scenarioStartPoint);
            const QSignalBlocker directionBlocker(scenarioStartDirection);
            const QSignalBlocker trajectoryDirectionBlocker(scenarioTrajectoryDirection);
            const QSignalBlocker coordinateBlocker(scenarioCoordinate);
            const QSignalBlocker dateBlocker(scenarioDate);
            const QSignalBlocker timeBlocker(scenarioTime);
            const QSignalBlocker systemTimeBlocker(scenarioSystemTime);

            scenarioTrain->setCurrentIndex(0);
            scenarioStartDirection->setCurrentIndex(0);
            scenarioStartPoint->setCurrentIndex(0);
            scenarioTrajectoryDirection->setCurrentIndex(0);
            scenarioCoordinate->setValue(0.0);
            scenarioCoordinate->setProperty("coordinateConfirmed", false);
            scenarioDate->setDate(QDate::currentDate());
            scenarioTime->setTime(QTime::currentTime());
            scenarioSystemTime->setChecked(true);
            updateScenarioDateTimeEnabled(true);

            addedTrainsList->clear();
            removeConfiguredTrainButton->setEnabled(false);

            loadRouteScenarios();
            loadRouteWaypoints();
        });

    loadRouteWaypoints();
    updateFreeRideDescription();

    auto *serverProcess = new QProcess(&window);
    auto *viewerProcess = new QProcess(&window);
    auto *routeMapProcess = new QProcess(&window);

    const QString companionBinDirectory = QDir(simulatorRoot).filePath("bin");
    auto startCompanion = [&window, companionBinDirectory](QProcess *process,
                                                            const QString &fileName,
                                                            const QString &displayName) {
        if (process->state() != QProcess::NotRunning)
            return;
        const QString executable = QDir(companionBinDirectory).filePath(fileName);
        if (!QFileInfo::exists(executable)) {
            QMessageBox::warning(&window, "Запуск дополнительного приложения",
                QString("Не найден файл %1:\n%2").arg(displayName, executable));
            return;
        }
        process->setWorkingDirectory(companionBinDirectory);
        process->setProgram(executable);
        process->setArguments({});
        process->start();
        if (!process->waitForStarted(3000)) {
            QMessageBox::warning(&window, "Запуск дополнительного приложения",
                QString("Не удалось запустить %1:\n%2").arg(displayName, process->errorString()));
        }
    };
    QObject::connect(launchViewerAction, &QAction::triggered, &window,
        [startCompanion, viewerProcess] { startCompanion(viewerProcess, "viewer.exe", "viewer.exe"); });
    QObject::connect(launchRouteMapAction, &QAction::triggered, &window,
        [startCompanion, routeMapProcess] { startCompanion(routeMapProcess, "route-map.exe", "route-map.exe"); });

    // Вспомогательные приложения работают вместе с сервером и закрываются при его остановке.
    auto stopCompanionProcesses = [viewerProcess, routeMapProcess] {
        const auto stopProcess = [](QProcess *process) {
            if (process->state() != QProcess::NotRunning) {
                process->terminate();
                if (!process->waitForFinished(2000)) {
                    process->kill();
                    process->waitForFinished(1000);
                }
            }
        };
        stopProcess(viewerProcess);
        stopProcess(routeMapProcess);
    };

    auto setLaunchButtonStopped = [launch, more] {
        // Обновляем исходный текст перевода вместе с видимым текстом.
        // Иначе обработчик QEvent::Show может восстановить устаревшее
        // состояние «Остановить сервер» после возврата на главную вкладку.
        launch->setProperty("rrsSourceText", "Запустить сервер");
        launch->setText(launcherTranslation("Запустить сервер", gLauncherEnglish));
        launch->setStyleSheet("QPushButton#launchMain { background:#2878c7; color:white; border:1px solid #398bd9; border-right:0; border-top-left-radius:6px; border-bottom-left-radius:6px; border-top-right-radius:0; border-bottom-right-radius:0; font-weight:bold; font-size:14px; padding:6px 12px; } QPushButton#launchMain:hover { background:#398bd9; border-color:#62a7e8; } QPushButton#launchMain:pressed { background:#2166a8; border-color:#398bd9; }");
        more->setStyleSheet("QToolButton#launchArrow { background:#2878c7; color:white; border:1px solid #398bd9; border-left:0; border-top-right-radius:6px; border-bottom-right-radius:6px; border-top-left-radius:0; border-bottom-left-radius:0; padding:0; text-align:right; } QToolButton#launchArrow::menu-indicator { subcontrol-origin: padding; subcontrol-position: right bottom; right:8px; bottom:5px; } QToolButton#launchArrow:hover { background:#398bd9; border-color:#62a7e8; } QToolButton#launchArrow:pressed { background:#2166a8; border-color:#398bd9; }");
    };
    QObject::connect(serverProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
        &window, [setLaunchButtonStopped, stopCompanionProcesses, reloadSelectedJournal](int, QProcess::ExitStatus) {
            stopCompanionProcesses();
            setLaunchButtonStopped();
            // После завершения simulator.exe перечитываем выбранный журнал:
            // сервер мог дописать в него последние строки при остановке.
            reloadSelectedJournal();
        });
    QObject::connect(serverProcess, &QProcess::errorOccurred, &window,
        [&window, setLaunchButtonStopped, serverProcess](QProcess::ProcessError error) {
            if (error == QProcess::FailedToStart) {
                setLaunchButtonStopped();
                QMessageBox::critical(&window, "Запуск сервера",
                    QString("Не удалось запустить simulator.exe:\n%1").arg(serverProcess->errorString()));
            }
        });

    QObject::connect(launch, &QPushButton::clicked, &window,
        [&window, launch, more, serverProcess, viewerProcess, routeMapProcess, routeSelector, scenarios,
         addedTrainsList, scenarioDate, scenarioTime, scenarioSystemTime, simulatorRoot,
         setLaunchButtonStopped, stopCompanionProcesses, startCompanion, reloadSelectedJournal] {
            // Повторное нажатие останавливает уже работающий сервер.
            if (serverProcess->state() != QProcess::NotRunning) {
                stopCompanionProcesses();
                serverProcess->terminate();
                if (!serverProcess->waitForFinished(3000)) {
                    serverProcess->kill();
                    serverProcess->waitForFinished(1000);
                }
                setLaunchButtonStopped();
                reloadSelectedJournal();
                return;
            }

            const QString routePath = routeSelector->currentData().toString();
            if (routePath.isEmpty()) {
                QMessageBox::warning(&window, "Запуск сервера", "Сначала выберите маршрут.");
                return;
            }

            QListWidgetItem *scenarioItem = scenarios->currentItem();
            const bool isFreeRide = (scenarioItem == nullptr);
            QString mainLuaPath;
            QString scenarioFolderName;
            if (scenarioItem) {
                // Обычный сценарий запускается прежним способом без изменений.
                mainLuaPath = scenarioItem->data(Qt::UserRole).toString();
                scenarioFolderName = QFileInfo(mainLuaPath).dir().dirName();
                if (mainLuaPath.isEmpty() || !QFileInfo::exists(mainLuaPath)) {
                    QMessageBox::warning(&window, "Запуск сервера",
                        "Не удалось определить файл main.lua выбранного сценария.");
                    return;
                }
            } else {
                // Если сценарий не выбран, формируем временный startup/main.lua
                // из поездов, добавленных в генераторе свободной поездки.
                if (!addedTrainsList || addedTrainsList->count() == 0) {
                    QMessageBox::warning(&window, "Запуск сервера",
                        "Выберите сценарий или добавьте хотя бы один поезд в генераторе свободной поездки.");
                    return;
                }

                const QString startupDirectory = QDir(routePath).filePath("scenarios/startup");
                if (!QDir().mkpath(startupDirectory)) {
                    QMessageBox::critical(&window, "Генерация свободной поездки",
                        QString("Не удалось создать каталог временного сценария:\n%1").arg(startupDirectory));
                    return;
                }

                QString luaSource;
                QTextStream lua(&luaSource);
                lua.setLocale(QLocale::c());
                for (int i = 0; i < addedTrainsList->count(); ++i) {
                    const QListWidgetItem *item = addedTrainsList->item(i);
                    if (!item) continue;
                    const QString configPath = item->data(Qt::UserRole).toString();
                    const QString configName = QFileInfo(configPath).completeBaseName();
                    const QString trajectoryName = item->data(Qt::UserRole + 1).toString();
                    const QString directionText = item->data(Qt::UserRole + 2).toString();
                    const double coordinate = item->data(Qt::UserRole + 3).toDouble();
                    if (configName.isEmpty() || trajectoryName.isEmpty()) {
                        QMessageBox::warning(&window, "Генерация свободной поездки",
                            QString("У поезда №%1 отсутствует конфигурация или стартовая траектория.").arg(i));
                        return;
                    }
                    const int direction = directionText == QStringLiteral("Обратное") ? -1 : 1;
                    lua << "train" << i << " = TrainData.new()\n";
                    lua << "train" << i << ".name = \"" << i << "\"\n";
                    lua << "train" << i << ".config = \"" << configName << "\"\n";
                    lua << "train" << i << ".traj = \"" << trajectoryName << "\"\n";
                    lua << "train" << i << ".coord = " << QString::number(coordinate, 'f', 3) << "\n";
                    lua << "train" << i << ".dir = " << direction << "\n";
                    lua << "setTrain(train" << i << ")\n\n";
                }

                mainLuaPath = QDir(startupDirectory).filePath("main.lua");
                QSaveFile generatedScenario(mainLuaPath);
                if (!generatedScenario.open(QIODevice::WriteOnly | QIODevice::Text)) {
                    QMessageBox::critical(&window, "Генерация свободной поездки",
                        QString("Не удалось записать временный сценарий:\n%1\n%2")
                            .arg(mainLuaPath, generatedScenario.errorString()));
                    return;
                }
                const QByteArray luaBytes = luaSource.toUtf8();
                if (generatedScenario.write(luaBytes) != luaBytes.size() || !generatedScenario.commit()) {
                    QMessageBox::critical(&window, "Генерация свободной поездки",
                        QString("Не удалось сохранить временный сценарий:\n%1\n%2")
                            .arg(mainLuaPath, generatedScenario.errorString()));
                    return;
                }
                scenarioFolderName = QStringLiteral("startup");
            }

            const QString binDirectory = QDir(simulatorRoot).filePath("bin");
            const QString simulatorExecutable = QDir(binDirectory).filePath("simulator.exe");
            if (!QFileInfo::exists(simulatorExecutable)) {
                QMessageBox::critical(&window, "Запуск сервера",
                    QString("Не найден исполняемый файл:\n%1").arg(simulatorExecutable));
                return;
            }

            const QString routeFolderName = QFileInfo(routePath).fileName();
            serverProcess->setWorkingDirectory(binDirectory);
            serverProcess->setProgram(simulatorExecutable);

            QStringList simulatorArguments;
            simulatorArguments << QString("--route=%1").arg(routeFolderName);

            // Дата и время старта применяются только к сгенерированной свободной поездке.
            // При выборе обычного сценария параметр --start не передаётся.
            // При включённом системном времени симулятор использует системные часы.
            if (isFreeRide && !scenarioSystemTime->isChecked()) {
                const QDate startDate = scenarioDate->date();
                const QTime startTime = scenarioTime->time();
                const quint64 dateValue = (static_cast<quint64>(startDate.year()) << 16)
                                        | (static_cast<quint64>(startDate.month()) << 8)
                                        | static_cast<quint64>(startDate.day());
                // datetime.h хранит время в десятитысячных долях секунды от полуночи.
                const quint64 timeValue = static_cast<quint64>(startTime.msecsSinceStartOfDay()) * 10ULL;
                const quint64 simulatorStart = dateValue * 4294967296ULL + timeValue;
                simulatorArguments << QString("--start=%1").arg(QString::number(simulatorStart));
            }

            simulatorArguments << QString("--scenario=%1").arg(scenarioFolderName);
            serverProcess->setArguments(simulatorArguments);
            serverProcess->start();
            if (!serverProcess->waitForStarted(3000)) {
                // errorOccurred покажет подробную причину; здесь возвращаем кнопку в исходное состояние.
                setLaunchButtonStopped();
                return;
            }

            launch->setProperty("rrsSourceText", "Остановить сервер");
            launch->setText(launcherTranslation("Остановить сервер", gLauncherEnglish));
            launch->setStyleSheet("QPushButton#launchMain { background:#c73535; color:white; border:1px solid #e04b4b; border-right:0; border-top-left-radius:6px; border-bottom-left-radius:6px; border-top-right-radius:0; border-bottom-right-radius:0; font-weight:bold; font-size:14px; padding:6px 12px; } QPushButton#launchMain:hover { background:#df4545; border-color:#ef6666; } QPushButton#launchMain:pressed { background:#a92b2b; border-color:#c73535; }");
            more->setStyleSheet("QToolButton#launchArrow { background:#c73535; color:white; border:1px solid #e04b4b; border-left:0; border-top-right-radius:6px; border-bottom-right-radius:6px; border-top-left-radius:0; border-bottom-left-radius:0; padding:0; text-align:right; } QToolButton#launchArrow::menu-indicator { subcontrol-origin: padding; subcontrol-position: right bottom; right:8px; bottom:5px; } QToolButton#launchArrow:hover { background:#df4545; border-color:#ef6666; } QToolButton#launchArrow:pressed { background:#a92b2b; border-color:#c73535; }");

            // Автозапуск дополнительных приложений читается из актуального launcher_settings.xml.
            const QString launcherXmlPath = QDir(simulatorRoot).filePath("cfg/launcher/launcher_settings.xml");
            QFile launcherConfigFile(launcherXmlPath);
            QString launcherConfigXml;
            if (launcherConfigFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                launcherConfigXml = QString::fromUtf8(launcherConfigFile.readAll());
                launcherConfigFile.close();
                if (ConfigXml::readXmlSectionValue(launcherConfigXml, "Launcher_settings", "AutoStartViewer", "1") == "1")
                    startCompanion(viewerProcess, "viewer.exe", "viewer.exe");
                if (ConfigXml::readXmlSectionValue(launcherConfigXml, "Launcher_settings", "AutoStartRouteMap", "1") == "1")
                    startCompanion(routeMapProcess, "route-map.exe", "route-map.exe");
            } else {
                QMessageBox::warning(&window, "Настройки Launcher",
                    QString("Не удалось прочитать конфигурацию автозапуска:\n%1").arg(launcherXmlPath));
            }
        });

    window.setCentralWidget(root);
    if (interfaceLanguageCombo) {
        QObject::connect(interfaceLanguageCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                         &window, [&window](int index) { applyLauncherLanguage(&window, index == 1); });
        applyLauncherLanguage(&window, interfaceLanguageCombo->currentIndex() == 1);
    }
    const QString simulatorPath = QDir(simulatorRoot).filePath("bin/simulator.exe");
    auto *simulatorFooterLabel = new QLabel;
    auto *repositoryFooterLabel = new QLabel;
    auto *websiteFooterLabel = new QLabel;
    auto *installedContentFooterLabel = new QLabel;
    simulatorFooterLabel->setStyleSheet("QLabel { color:#9fb1c6; padding-left:6px; }");
    repositoryFooterLabel->setText(QStringLiteral(
        "<a href=\"https://github.com/maisvendoo/RRS\">"
        "<span style=\"font-weight:700;\">● GitHub</span> "
        "Репозиторий проекта RRS</a>"));
    repositoryFooterLabel->setOpenExternalLinks(true);
    repositoryFooterLabel->setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    repositoryFooterLabel->setAlignment(Qt::AlignCenter);
    repositoryFooterLabel->setToolTip(QStringLiteral("Открыть репозиторий проекта RRS на GitHub"));
    repositoryFooterLabel->setStyleSheet("QLabel { padding-left:6px; padding-right:8px; }");
    websiteFooterLabel->setText(QStringLiteral("<a href=\"https://www.rusrailsim.ru\">www.rusrailsim.ru</a>"));
    websiteFooterLabel->setOpenExternalLinks(true);
    // Разрешаем только нажатие на ссылку: текст не будет выделяться после клика.
    websiteFooterLabel->setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    websiteFooterLabel->setAlignment(Qt::AlignCenter);
    websiteFooterLabel->setFixedWidth(140);
    websiteFooterLabel->setToolTip(QStringLiteral("Открыть сайт Russian Railway Simulator"));
    websiteFooterLabel->setStyleSheet("QLabel { padding-left:2px; padding-right:2px; }");
    installedContentFooterLabel->setStyleSheet("QLabel { color:#9fb1c6; padding-right:8px; }");
    window.statusBar()->addWidget(simulatorFooterLabel, 1);
    window.statusBar()->addPermanentWidget(repositoryFooterLabel);
    window.statusBar()->addPermanentWidget(websiteFooterLabel);
    window.statusBar()->addPermanentWidget(installedContentFooterLabel);

    // Постоянная нижняя строка: версия симулятора слева, количество
    // установленных дополнений и инструментов справа. Читаем реестр повторно,
    // чтобы счётчик обновлялся после установки и удаления без перезапуска.
    auto updateFooterInfo = [&window, simulatorFooterLabel, installedContentFooterLabel,
                             simulatorPath, registryPath, readRegistry]() {
        // Версия установленного пакета уже фиксируется в реестре лаунчера
        // при установке из релиза. У simulator.exe может отсутствовать ресурс
        // VERSIONINFO, поэтому используем его только как резервный источник.
        QString version = readRegistry().value(QStringLiteral("simulator")).toObject()
                              .value(QStringLiteral("version")).toString().trimmed();
        if (version.isEmpty() || version == QStringLiteral("не определена"))
            version = simulatorProductVersion(simulatorPath).trimmed();
        if (version.isEmpty()) version = QStringLiteral("не определена");
        if (version.endsWith(QStringLiteral(".0"))) version.chop(2);
        simulatorFooterLabel->setText(
            QStringLiteral("Russian Railway Simulator · Версия %1").arg(version));

        int installedCount = 0;
        QFile registryFile(registryPath);
        if (registryFile.open(QIODevice::ReadOnly)) {
            const QJsonDocument registryDocument = QJsonDocument::fromJson(registryFile.readAll());
            if (registryDocument.isObject()) {
                const QJsonObject registry = registryDocument.object();
                installedCount = registry.value(QStringLiteral("installed_addons")).toArray().size()
                               + registry.value(QStringLiteral("installed_tools")).toArray().size();
            }
        }
        installedContentFooterLabel->setText(
            QStringLiteral("Установлено %1 DLC").arg(installedCount));
    };
    updateFooterInfo();
    auto *footerRefreshTimer = new QTimer(&window);
    footerRefreshTimer->setInterval(2000);
    QObject::connect(footerRefreshTimer, &QTimer::timeout, &window, updateFooterInfo);
    footerRefreshTimer->start();
    // Однократная первичная инициализация оформления всех контролов после
    // создания страниц. Это не связано с кнопкой «Применить».
    if (applyActions.size() > 2 && applyActions[2]) applyActions[2]();

    // Заранее создаём карточки установленных дополнений и загружаем их Markdown
    // до показа окна. При первом переходе на вкладку описания уже готовы к отображению.
    if (renderAddons && *renderAddons) (*renderAddons)();
    if (renderTools && *renderTools) (*renderTools)();

    window.show();
    // Запускаем сетевую проверку после показа окна: так уведомление не теряется
    // из-за попытки открыть модальный диалог до отображения главного окна.
    QTimer::singleShot(0, &window, [refreshDownloads, launcherConfigPath]() {
        // Автоматическая проверка при запуске управляется только launcher_settings.xml.
        QFile configFile(launcherConfigPath);
        QString configXml;
        if (configFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            configXml = QString::fromUtf8(configFile.readAll());
            configFile.close();
        }
        const QString autoCheck = ConfigXml::readXmlSectionValue(
            configXml, "Launcher_settings", "AutomaticUpdateCheck", "1").trimmed();
        if (autoCheck != "0")
            (*refreshDownloads)();
    });
    return app.exec();
}
