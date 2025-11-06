#include "mainwindow.h"
#include <QPainter>
#include <QMouseEvent>
#include <QPainterPath>
#include <QFont>
#include <QTimeZone>
#include <QLinearGradient>
#include <QSettings>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowFlags(Qt::FramelessWindowHint |
                   Qt::WindowStaysOnTopHint |
                   Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    resize(240, 150); // enough space for shadow

    loadSettings();

    connect(&m_timer, &QTimer::timeout, this, &MainWindow::updateTimes);
    m_timer.start(1000);
    updateTimes();
}

void MainWindow::setZones(const QString &tz1, const QString &tz2)
{
    m_zone1 = tz1;
    m_zone2 = tz2;
    saveSettings();
    updateTimes();
}

void MainWindow::updateTimes()
{
    // Get current UTC time and safely convert to the selected zones
    QDateTime now = QDateTime::currentDateTimeUtc();

    QTimeZone zone1(m_zone1.toUtf8());
    if (!zone1.isValid()) {
        qDebug() << "Invalid Zone1:" << m_zone1 << " -> Using default Asia/Tokyo";
        zone1 = QTimeZone("Asia/Tokyo");
    }

    QTimeZone zone2(m_zone2.toUtf8());
    if (!zone2.isValid()) {
        qDebug() << "Invalid Zone2:" << m_zone2 << " -> Using default Europe/London";
        zone2 = QTimeZone("Europe/London");
    }

    QDateTime t1 = now.toTimeZone(zone1);
    QDateTime t2 = now.toTimeZone(zone2);

    m_time1 = t1.toString("HH:mm:ss");
    m_time2 = t2.toString("HH:mm:ss");

    update();
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Fonts
    QFont titleFont("Segoe UI", 12, QFont::Bold);
    QFont timeFont("Segoe UI", 12, QFont::Bold);

    // Measure text widths
    QFontMetrics titleMetrics(titleFont);
    QFontMetrics timeMetrics(timeFont);
    int titleWidth = titleMetrics.horizontalAdvance("World Clock");
    int timeWidth = qMax(timeMetrics.horizontalAdvance(m_zone1 + ": " + m_time1),
                         timeMetrics.horizontalAdvance(m_zone2 + ": " + m_time2));

    int contentWidth = qMax(titleWidth, timeWidth) + 40;
    int contentHeight = 30 + 30 + 30 + 20;

    int shadowMargin = 10;
    int rectWidth = contentWidth + shadowMargin;
    int rectHeight = contentHeight + shadowMargin;

    resize(rectWidth, rectHeight);

    QRectF r(0, 0, contentWidth, contentHeight);
    r.moveTo(shadowMargin / 2.0, shadowMargin / 2.0);

    // ---- Draw background shadow ----
    QPainterPath shadowPath;
    shadowPath.addRoundedRect(r.translated(5, 5), 15, 15);
    QLinearGradient shadowGrad(r.topLeft(), r.bottomRight());
    shadowGrad.setColorAt(0.0, QColor(0, 0, 0, 90));
    shadowGrad.setColorAt(1.0, QColor(0, 0, 0, 50));
    p.fillPath(shadowPath, shadowGrad);

    // ---- Draw main rounded rectangle ----
    QPainterPath path;
    path.addRoundedRect(r, 15, 15);
    QLinearGradient grad(r.topLeft(), r.bottomRight());
    grad.setColorAt(0.0, QColor(60, 180, 255));
    grad.setColorAt(1.0, QColor(40, 220, 180));
    p.fillPath(path, grad);

    QPen border(Qt::white, 2);
    p.setPen(border);
    p.drawPath(path);

    // ---- Draw text ----
    p.setFont(titleFont);
    p.setPen(Qt::white);
    p.drawText(QRectF(r.left(), r.top() + 10, r.width(), 30),
               Qt::AlignCenter, "World Clock");

    p.setFont(timeFont);
    p.drawText(QRectF(r.left(), r.top() + 40, r.width(), 30),
               Qt::AlignCenter, m_zone1 + ": " + m_time1);
    p.drawText(QRectF(r.left(), r.top() + 70, r.width(), 30),
               Qt::AlignCenter, m_zone2 + ": " + m_time2);
}

// ---- Mouse dragging ----
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragPos = event->globalPos() - frameGeometry().topLeft();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton))
        move(event->globalPos() - m_dragPos);
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    m_dragging = false;
}

// ---- Persistent settings ----
void MainWindow::loadSettings()
{
    QSettings settings("MyCompany", "WorldClockApp");
    m_zone1 = settings.value("Zone1", "Asia/Tokyo").toString();
    m_zone2 = settings.value("Zone2", "Europe/London").toString();
}

void MainWindow::saveSettings()
{
    QSettings settings("MyCompany", "WorldClockApp");
    settings.setValue("Zone1", m_zone1);
    settings.setValue("Zone2", m_zone2);
}
