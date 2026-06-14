#ifndef SYSTEM_MONITOR_H
#define SYSTEM_MONITOR_H

#include <QString>

class SystemMonitor
{
public:
    QString getTemperature();
    QString getIpAddress();
    QString getSshStatus();
    QString getCpuUsage();

private:
    QString runCommand(const QString &cmd) const;
    bool readCpuTimes(quint64 &idleAll, quint64 &total) const;

    quint64 lastIdle = 0;
    quint64 lastTotal = 0;
};

#endif