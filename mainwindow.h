#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QTimer>
#include <QDateTime>
#include <QString>

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    void setZones(const QString &tz1, const QString &tz2);
    void loadSettings();
    void saveSettings();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void updateTimes();

private:
    QPoint m_dragPos;
    bool m_dragging = false;
    QString m_zone1 = "Asia/Tokyo";
    QString m_zone2 = "Europe/London";
    QString m_time1;
    QString m_time2;
    QTimer m_timer;
};
#endif // MAINWINDOW_H
