#include "system_monitor.h"

#include <QProcess>
#include <QFile>
#include <QTextStream>
#include <QDir>

QString SystemMonitor::runCommand(const QString &cmd) const
{
    QProcess process;

    process.start("bash", QStringList() << "-c" << cmd);

    if (!process.waitForFinished(2000)) {
        process.kill();
        process.waitForFinished();
        return "timeout";
    }

    QString output = QString::fromLocal8Bit(process.readAllStandardOutput()).trimmed();
    QString error = QString::fromLocal8Bit(process.readAllStandardError()).trimmed();

    if (!output.isEmpty()) {
        return output;
    }

    if (!error.isEmpty()) {
        return error;
    }

    return "";
}

QString SystemMonitor::getTemperature()
{
    QDir thermalDir("/sys/class/thermal");

    QStringList zones = thermalDir.entryList(
        QStringList() << "thermal_zone*",
        QDir::Dirs | QDir::NoDotAndDotDot
    );

    for (const QString &zone : zones) {
        QString tempPath = "/sys/class/thermal/" + zone + "/temp";
        QFile file(tempPath);

        if (!file.open(QIODevice::ReadOnly)) {
            continue;
        }

        QString data = QString(file.readAll()).trimmed();

        bool ok = false;
        int value = data.toInt(&ok);

        if (ok && value > 0) {
            double temp = value / 1000.0;
            return QString::number(temp, 'f', 1) + " ℃";
        }
    }

    return "--";
}

QString SystemMonitor::getIpAddress()
{
    QString ip = runCommand("hostname -I | awk '{print $1}'");

    if (ip.isEmpty()) {
        return "--";
    }

    return ip;
}

QString SystemMonitor::getSshStatus()
{
    QString status = runCommand("systemctl is-active ssh");

    if (status == "active") {
        return "运行中";
    }

    if (status == "inactive") {
        return "未运行";
    }

    if (status == "failed") {
        return "异常";
    }

    if (status.isEmpty()) {
        return "--";
    }

    return status;
}

bool SystemMonitor::readCpuTimes(quint64 &idleAll, quint64 &total) const
{
    QFile file("/proc/stat");

    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QString line = file.readLine();
    QTextStream stream(&line);

    QString cpu;
    quint64 user = 0;
    quint64 nice = 0;
    quint64 system = 0;
    quint64 idle = 0;
    quint64 iowait = 0;
    quint64 irq = 0;
    quint64 softirq = 0;
    quint64 steal = 0;

    stream >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;

    idleAll = idle + iowait;

    quint64 nonIdle = user + nice + system + irq + softirq + steal;
    total = idleAll + nonIdle;

    return true;
}

QString SystemMonitor::getCpuUsage()
{
    quint64 idleAll = 0;
    quint64 total = 0;

    if (!readCpuTimes(idleAll, total)) {
        return "--";
    }

    if (lastTotal == 0) {
        lastTotal = total;
        lastIdle = idleAll;
        return "--";
    }

    quint64 totalDiff = total - lastTotal;
    quint64 idleDiff = idleAll - lastIdle;

    lastTotal = total;
    lastIdle = idleAll;

    if (totalDiff == 0) {
        return "--";
    }

    double usage = (double)(totalDiff - idleDiff) * 100.0 / totalDiff;

    return QString::number(usage, 'f', 1) + " %";
}