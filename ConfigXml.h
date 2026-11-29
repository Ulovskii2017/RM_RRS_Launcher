#pragma once

#include <QHash>
#include <QString>

namespace ConfigXml {

QString readXmlSectionValue(const QString &xml, const QString &section, const QString &tag,
                            const QString &fallback = QString());
bool writeViewerSettings(const QString &path, const QHash<QString, QString> &values,
                         QString *errorMessage = nullptr);
bool writeLauncherSettings(const QString &path, const QHash<QString, QString> &values,
                           QString *errorMessage = nullptr);

} // namespace ConfigXml
