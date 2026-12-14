#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QTimer>
#include "QueryClient.h"

namespace monitor {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow() = default;

private slots:
    // slot for when data arrives from the server
    void onSamplesReceived(const QJsonArray& samples);

    // slot for when an error occurs
    void onErrorOccurred(const QString& message);

    // slot for timer (each 2 seconds)
    void refreshData();

    void onClientConnected();

private:
    void setupUi();

    QTableWidget* table_;
    QTimer* timer_;
    QueryClient* client_;

    // The ID of the host we want to monitor (currently hardcoded)
    QString targetHostId_;

    QChartView* chartView_;
    QLineSeries* cpuSeries_;
    QLineSeries* memSeries_;
    QDateTimeAxis* axisX_;
};

} // namespace monitor
