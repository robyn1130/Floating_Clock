#include "mainwindow.h"
#include "settingsdialog.h"
#include "autostart.h"
#include <QApplication>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindow w;
    w.show();

    // System Tray
    QSystemTrayIcon tray;
    tray.setIcon(QIcon("://icon.png"));
    // tray.setIcon(QIcon::fromTheme("clock")); // cross-platform fallback icon
    QMenu menu;
    QAction *showAction = menu.addAction("Show Clock");
    QAction *settingsAction = menu.addAction("Settings...");
    QAction *autoRunAction = menu.addAction("Run at startup");
    autoRunAction->setCheckable(true);
    autoRunAction->setChecked(true); // default

    QAction *quitAction = menu.addAction("Quit");

    QObject::connect(showAction, &QAction::triggered, [&](){ w.showNormal(); w.raise(); });
    QObject::connect(settingsAction, &QAction::triggered, [&](){
        SettingsDialog dlg(&w);  // pass parent
        if(dlg.exec() == QDialog::Accepted)
            w.setZones(dlg.tz1(), dlg.tz2());
    });
    QObject::connect(autoRunAction, &QAction::toggled, [](bool checked){ setAutoRun(checked); });
    QObject::connect(quitAction, &QAction::triggered, &a, &QApplication::quit);

    tray.setContextMenu(&menu);
    tray.setToolTip("World Clock");
    tray.show();

    return a.exec();
}
