#include "ConfigXml.h"

#include <QFile>
#include <QRegularExpression>
#include <QSaveFile>

namespace ConfigXml {

// Читает значение элемента внутри указанной секции XML.
QString readXmlSectionValue(const QString &xml, const QString &section, const QString &tag,
                                   const QString &fallback)
{
    const QRegularExpression sectionRx(QStringLiteral("<%1\\b[^>]*>([\\s\\S]*?)</%1>").arg(QRegularExpression::escape(section)));
    const auto sectionMatch = sectionRx.match(xml);
    if (!sectionMatch.hasMatch()) return fallback;
    const QRegularExpression valueRx(QStringLiteral("<%1\\b[^>]*>([\\s\\S]*?)</%1>").arg(QRegularExpression::escape(tag)));
    const auto valueMatch = valueRx.match(sectionMatch.captured(1));
    return valueMatch.hasMatch() ? valueMatch.captured(1).trimmed() : fallback;
}

// Обновляет только перечисленные элементы Viewer, сохраняя остальные данные settings.xml.
bool writeViewerSettings(const QString &path, const QHash<QString, QString> &values,
                                QString *errorMessage)
{
    QFile input(path);
    if (!input.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (errorMessage) *errorMessage = QStringLiteral("Не удалось открыть %1: %2").arg(path, input.errorString());
        return false;
    }
    QString xml = QString::fromUtf8(input.readAll());
    input.close();

    const QRegularExpression viewerRx(QStringLiteral("(<Viewer\\b[^>]*>)([\\s\\S]*?)(</Viewer>)"));
    auto viewerMatch = viewerRx.match(xml);
    if (!viewerMatch.hasMatch()) {
        if (errorMessage) *errorMessage = QStringLiteral("В settings.xml не найдена секция Viewer.");
        return false;
    }
    QString viewerBody = viewerMatch.captured(2);
    for (auto it = values.cbegin(); it != values.cend(); ++it) {
        const QString tag = QRegularExpression::escape(it.key());
        const QRegularExpression elementRx(QStringLiteral("(<%1\\b[^>]*>)([\\s\\S]*?)(</%1>)").arg(tag));
        auto elementMatch = elementRx.match(viewerBody);
        if (!elementMatch.hasMatch()) {
            // Новые параметры графики добавляются в Viewer, не ломая старые settings.xml.
            viewerBody += QStringLiteral("\n        <%1>%2</%1>").arg(it.key(), it.value().toHtmlEscaped());
        } else {
            const QString replacement = elementMatch.captured(1) + it.value().toHtmlEscaped() + elementMatch.captured(3);
            viewerBody.replace(elementMatch.capturedStart(), elementMatch.capturedLength(), replacement);
        }
    }
    xml.replace(viewerMatch.capturedStart(), viewerMatch.capturedLength(),
                viewerMatch.captured(1) + viewerBody + viewerMatch.captured(3));

    QSaveFile output(path);
    if (!output.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (errorMessage) *errorMessage = QStringLiteral("Не удалось записать %1: %2").arg(path, output.errorString());
        return false;
    }
    output.write(xml.toUtf8());
    if (!output.commit()) {
        if (errorMessage) *errorMessage = QStringLiteral("Не удалось сохранить %1: %2").arg(path, output.errorString());
        return false;
    }
    return true;
}

// Обновляет только перечисленные элементы Launcher_settings, сохраняя остальные данные launcher_settings.xml.
bool writeLauncherSettings(const QString &path, const QHash<QString, QString> &values,
                                  QString *errorMessage)
{
    QFile input(path);
    if (!input.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (errorMessage) *errorMessage = QStringLiteral("Не удалось открыть %1: %2").arg(path, input.errorString());
        return false;
    }
    QString xml = QString::fromUtf8(input.readAll());
    input.close();

    const QRegularExpression sectionRx(QStringLiteral("(<Launcher_settings\\b[^>]*>)([\\s\\S]*?)(</Launcher_settings>)"));
    const auto sectionMatch = sectionRx.match(xml);
    if (!sectionMatch.hasMatch()) {
        if (errorMessage) *errorMessage = QStringLiteral("В launcher_settings.xml не найдена секция Launcher_settings.");
        return false;
    }
    QString sectionBody = sectionMatch.captured(2);
    for (auto it = values.cbegin(); it != values.cend(); ++it) {
        const QString tag = QRegularExpression::escape(it.key());
        const QRegularExpression elementRx(QStringLiteral("(<%1\\b[^>]*>)([\\s\\S]*?)(</%1>)").arg(tag));
        const auto elementMatch = elementRx.match(sectionBody);
        if (!elementMatch.hasMatch()) {
            if (errorMessage) *errorMessage = QStringLiteral("В Launcher_settings не найден параметр <%1>.").arg(it.key());
            return false;
        }
        const QString replacement = elementMatch.captured(1) + it.value().toHtmlEscaped() + elementMatch.captured(3);
        sectionBody.replace(elementMatch.capturedStart(), elementMatch.capturedLength(), replacement);
    }
    xml.replace(sectionMatch.capturedStart(), sectionMatch.capturedLength(),
                sectionMatch.captured(1) + sectionBody + sectionMatch.captured(3));

    QSaveFile output(path);
    if (!output.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (errorMessage) *errorMessage = QStringLiteral("Не удалось записать %1: %2").arg(path, output.errorString());
        return false;
    }
    output.write(xml.toUtf8());
    if (!output.commit()) {
        if (errorMessage) *errorMessage = QStringLiteral("Не удалось сохранить %1: %2").arg(path, output.errorString());
        return false;
    }
    return true;
}




} // namespace ConfigXml
