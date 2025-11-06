#ifndef AUTOSTART_H
#define AUTOSTART_H

#include <QCoreApplication>
#include <QSettings>
#include <QDir>

inline void setAutoRun(bool enable)
{
#ifdef Q_OS_WIN
    QSettings reg("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run", QSettings::NativeFormat);
    QString appName = "WorldClockApp";
    QString appPath = QDir::toNativeSeparators(QCoreApplication::applicationFilePath());
    if(enable)
        reg.setValue(appName, appPath);
    else
        reg.remove(appName);
#endif
}

#endif // AUTOSTART_H
