#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <QTimeZone>
#include <QCompleter>
#include <QDateTime>
#include <cmath>

class SettingsDialog : public QDialog
{
    Q_OBJECT
public:
    SettingsDialog(QWidget *parent = nullptr)
        : QDialog(parent)
    {
        setWindowTitle("Select Time Zones");
        resize(350, 150);

        auto *layout = new QVBoxLayout(this);
        zone1 = new QComboBox;
        zone2 = new QComboBox;

        // make searchable
        zone1->setEditable(true);
        zone2->setEditable(true);
        zone1->completer()->setFilterMode(Qt::MatchContains);
        zone2->completer()->setFilterMode(Qt::MatchContains);
        zone1->completer()->setCompletionMode(QCompleter::PopupCompletion);
        zone2->completer()->setCompletionMode(QCompleter::PopupCompletion);

        // fill with formatted time zones
        for (const QByteArray &id : QTimeZone::availableTimeZoneIds()) {
            QTimeZone tz(id);
            int offsetSecs = tz.standardTimeOffset(QDateTime::currentDateTime());
            int hours = offsetSecs / 3600;
            int minutes = std::abs(offsetSecs % 3600) / 60;
            QString offset = QString("%1%2:%3")
                                 .arg(hours >= 0 ? "+" : "-")
                                 .arg(std::abs(hours), 2, 10, QChar('0'))
                                 .arg(minutes, 2, 10, QChar('0'));

            QString displayText = QString("(%1) %2").arg(offset, QString(id));
            zone1->addItem(displayText, QString(id)); // store real ID
            zone2->addItem(displayText, QString(id));
        }

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

        layout->addWidget(zone1);
        layout->addWidget(zone2);
        layout->addWidget(buttons);
    }

    QString tz1() const { return zone1->currentData().toString(); }
    QString tz2() const { return zone2->currentData().toString(); }

private:
    QComboBox *zone1;
    QComboBox *zone2;
};

#endif // SETTINGSDIALOG_H
