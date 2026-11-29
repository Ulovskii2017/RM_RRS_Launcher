#pragma once

#include <QString>
#include <QStringList>

struct SimulatorContentReport
{
    int trainConfigs = 0;
    int validTrainConfigs = 0;
    int vehicleConfigs = 0;
    int validVehicleConfigs = 0;
    int routes = 0;
    int modelsReferenced = 0;
    int modelsFound = 0;
    int missingModels = 0;
    int missingTrainVehicleRefs = 0;
    QStringList issues;

    QString summary() const;
};

class SimulatorContentScanner
{
public:
    static SimulatorContentReport scan(const QString &simulatorRoot);
};
