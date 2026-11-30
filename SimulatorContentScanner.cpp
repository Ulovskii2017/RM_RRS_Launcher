#include "SimulatorContentScanner.h"

#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QXmlStreamReader>
#include <QSet>

namespace {
QString readTag(const QString &xmlText, const QString &tag)
{
    const QRegularExpression re(QStringLiteral("<%1(?:\\s[^>]*)?>([\\s\\S]*?)</%1>").arg(QRegularExpression::escape(tag)), QRegularExpression::CaseInsensitiveOption);
    const auto match = re.match(xmlText);
    return match.hasMatch() ? match.captured(1).trimmed() : QString();
}

bool validVehicleConfig(const QString &path, QStringList *models = nullptr)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    QXmlStreamReader xml(&f);
    int depth = 0;
    bool root = false, vehicle = false, model = false;
    QString currentModel;
    while (!xml.atEnd()) {
        xml.readNext();
        if (xml.isStartElement()) {
            const QString n = xml.name().toString();
            if (depth == 0 && n == "Config") root = true;
            if (depth == 1 && n == "Vehicle") vehicle = true;
            if (depth == 1 && n == "Model") model = true;
            if (n == "ModelName") {
                const QString value = xml.readElementText().trimmed();
                if (!value.isEmpty()) {
                    if (models) models->append(value);
                    if (depth >= 2) currentModel = value;
                }
                continue;
            }
            ++depth;
        } else if (xml.isEndElement()) --depth;
    }
    return !xml.hasError() && root && vehicle && model;
}
}

QString SimulatorContentReport::summary() const
{
    return QStringLiteral("Проверка содержимого: поезда %1/%2, ПЕ %3/%4, маршруты %5, модели %6/%7, отсутствуют модели %8, неразрешённые ссылки поездов %9.")
        .arg(validTrainConfigs).arg(trainConfigs).arg(validVehicleConfigs).arg(vehicleConfigs)
        .arg(routes).arg(modelsFound).arg(modelsReferenced).arg(missingModels).arg(missingTrainVehicleRefs);
}

SimulatorContentReport SimulatorContentScanner::scan(const QString &rootPath)
{
    SimulatorContentReport r;
    const QDir root(rootPath);
    if (!root.exists()) { r.issues << "Корневая папка симулятора недоступна: " + rootPath; return r; }

    const QString trainsDir = root.filePath("cfg/trains");
    QDirIterator trains(trainsDir, {"*.xml"}, QDir::Files, QDirIterator::Subdirectories);
    QSet<QString> trainVehicleKeys;
    while (trains.hasNext()) {
        const QString path = trains.next(); ++r.trainConfigs;
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) { r.issues << "Не удалось прочитать поезд: " + path; continue; }
        QXmlStreamReader xml(&f); bool hasCommon = false, hasTitle = false, valid = false;
        QString module, folder; int depth = 0;
        while (!xml.atEnd()) {
            xml.readNext();
            if (xml.isStartElement()) {
                const QString n = xml.name().toString();
                if (depth == 1 && n == "Common") hasCommon = true;
                if (n == "Title" && hasCommon) {
                    if (!xml.readElementText().trimmed().isEmpty()) hasTitle = true;
                    continue;
                } else if (n == "ModuleConfig") { module = xml.readElementText().trimmed(); continue; }
                else if (n == "ModuleConfigDir") { folder = xml.readElementText().trimmed(); continue; }
                ++depth;
            } else if (xml.isEndElement()) --depth;
        }
        valid = !xml.hasError() && hasTitle;
        if (valid) ++r.validTrainConfigs; else r.issues << "Некорректная конфигурация поезда: " + path;
        if (!module.isEmpty()) trainVehicleKeys.insert(QDir::cleanPath(folder + "/" + module + ".xml"));
    }

    const QString vehiclesDir = root.filePath("cfg/vehicles");
    QSet<QString> vehiclePaths;
    QDirIterator vehicles(vehiclesDir, {"*.xml"}, QDir::Files, QDirIterator::Subdirectories);
    while (vehicles.hasNext()) {
        const QString path = vehicles.next(); ++r.vehicleConfigs;
        QStringList modelNames;
        if (!validVehicleConfig(path, &modelNames)) continue;
        ++r.validVehicleConfigs;
        vehiclePaths.insert(QDir::cleanPath(QDir(vehiclesDir).relativeFilePath(path)));
        for (const QString &model : modelNames) {
            ++r.modelsReferenced;
            const QString modelPath = QDir(root.filePath("data/models")).filePath(model);
            if (QFileInfo::exists(modelPath)) ++r.modelsFound;
            else { ++r.missingModels; r.issues << "Не найдена модель " + model + " (конфиг " + path + ")"; }
        }
    }
    for (const QString &key : trainVehicleKeys)
        if (!vehiclePaths.contains(QDir::cleanPath(key))) { ++r.missingTrainVehicleRefs; r.issues << "Поезд ссылается на отсутствующую ПЕ: " + key; }

    const QString routesDir = root.filePath("routes");
    const QFileInfoList routeDirs = QDir(routesDir).entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QFileInfo &route : routeDirs) {
        ++r.routes;
        QString desc = QDir(route.absoluteFilePath()).filePath("description.xml");
        if (!QFileInfo::exists(desc)) desc = QDir(route.absoluteFilePath()).filePath("description");
        if (!QFileInfo::exists(desc)) r.issues << "У маршрута нет description.xml/description: " + route.fileName();
    }

    const QString launcherCfg = root.filePath("cfg/launcher/launcher_settings.xml");
    if (!QFileInfo::exists(launcherCfg)) r.issues << "Не найден cfg/launcher/launcher_settings.xml";
    if (!QFileInfo::exists(root.filePath("cfg/settings.xml"))) r.issues << "Не найден cfg/settings.xml";
    return r;
}
