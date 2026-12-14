#include "MainWindow.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QDateTime>
#include <QHeaderView>
#include <QtCharts/QChart>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
#include <QJsonObject>

namespace monitor {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      table_(new QTableWidget(this)),
      timer_(new QTimer(this)),
      targetHostId_("7e3fdaf1525b")
{
    // 1. Creating data series (line graphs)
    cpuSeries_ = new QLineSeries();
    cpuSeries_->setName("CPU %");

    memSeries_ = new QLineSeries();
    memSeries_->setName("RAM %");

    setupUi();

    // 2. Creat a network client
    client_ = new QueryClient("127.0.0.1", 9001, this);

    // 3. Connect client signals to slots in this window
    connect(client_, &QueryClient::samplesReceived, this, &MainWindow::onSamplesReceived);
    connect(client_, &QueryClient::errorOccurred, this, &MainWindow::onErrorOccurred);
    connect(client_, &QueryClient::connected, this, &MainWindow::onClientConnected);
    // 4. Set timer for every 2 seconds
    connect(timer_, &QTimer::timeout, this, &MainWindow::refreshData);
}

void MainWindow::setupUi() {
    setWindowTitle("Server Monitor Dashboard");
    resize(1000, 800);

    // Create a central widget (each QMainWindow has a central widget)
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout* layout = new QVBoxLayout(centralWidget);

    QLabel* statusLabel = new QLabel("Monitoring Host: " + targetHostId_, this);
    statusLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    layout->addWidget(statusLabel);

    // ==============================
    // Making a diagram (Chart)
    // ==============================
    QChart* chart = new QChart();
    chart->setTitle("Live System Metrics");
    chart->addSeries(cpuSeries_);
    chart->addSeries(memSeries_);

    // X axis settings (time)
    axisX_ = new QDateTimeAxis;
    axisX_->setTickCount(5);                   // The number of X-axis labels
    axisX_->setFormat("HH:mm:ss");             // Time display format
    chart->addAxis(axisX_, Qt::AlignBottom);
    cpuSeries_->attachAxis(axisX_);            // Connect the series to the X-axis
    memSeries_->attachAxis(axisX_);

    // Y axis settings (percentage - from 0 to 100)
    QValueAxis* axisY = new QValueAxis;
    axisY->setRange(0, 100);
    axisY->setTitleText("Percentage (%)");
    chart->addAxis(axisY, Qt::AlignLeft);                   
    cpuSeries_->attachAxis(axisY);           // Connect the series to the Y-axis
    memSeries_->attachAxis(axisY);

    // Creating a chart widget and adding it to Layout
    chartView_ = new QChartView(chart);
    chartView_->setRenderHint(QPainter::Antialiasing); // Smoothing the graph lines
    layout->addWidget(chartView_);
    // ==========================================

    // Table settings
    table_->setColumnCount(4);
    table_->setHorizontalHeaderLabels({"Time", "CPU %", "Memory Used (MB)", "Load 1m"});
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);

    layout->addWidget(table_);
}

void MainWindow::refreshData() {
    // This method is called every 2 seconds and sends the request
    if (client_) {
    client_->queryLast(targetHostId_, 100);
    }
}
void MainWindow::onSamplesReceived(const QJsonArray& samples) {

    // 1. Clearing the table before the new update
    table_->setRowCount(0);

   // ================================
   // Update chart
   // ================================
    cpuSeries_->clear();
    memSeries_->clear();

    // Since the database returns data from newest to oldest (DESC), we need to iterate in reverse (from the end to the beginning) to plot the chart from left to right.
    for (int i = samples.size() - 1; i >= 0; --i) {
        QJsonObject sample = samples[i].toObject();

        qint64 ts = sample["ts_ms"].toVariant().toLongLong();
        double cpu = sample["cpu_pct"].toDouble();
        qint64 memUsed = sample["mem_used"].toVariant().toLongLong();
        qint64 memTotal = sample["mem_total"].toVariant().toLongLong();

        double memPct = (memTotal > 0) ? ((double)memUsed / memTotal * 100.0) : 0.0;

	// Adding a point to the graph (X = time, Y = value)
	cpuSeries_->append(ts, cpu);
	memSeries_->append(ts, memPct);
    }

    // Adjusting the X-axis range based on the received timestamps
    if (!samples.isEmpty()) {
        qint64 maxTs = samples.first().toObject()["ts_ms"].toVariant().toLongLong();
	qint64 minTs = samples.last().toObject()["ts_ms"].toVariant().toLongLong();

	// If we have only one sample or zero interval, give a little margin
	if (minTs == maxTs) {
        minTs -= 10000;
	maxTs += 10000;
        }
	axisX_->setRange(
	    QDateTime::fromMSecsSinceEpoch(minTs),
	    QDateTime::fromMSecsSinceEpoch(maxTs)
	);
    }
    // 2. Set the number of rows based on the number of records received
    table_->setRowCount(samples.size());

    // 3. Fill in the table
    for (int i = 0; i < samples.size(); ++i) {
        QJsonObject sample = samples[i].toObject();
    // Convert time (milliseconds) to a readable format (e.g. 2024-05-10 14:30:00
    qint64 ts =  sample["ts_ms"].toVariant().toLongLong();
    QString timeStr = QDateTime::fromMSecsSinceEpoch(ts).toString("yyyy-MM-dd HH:mm:ss");

    // Extract the remaining values
    double cpu = sample["cpu_pct"].toDouble();
    qint64 memUsed = sample["mem_used"].toVariant().toLongLong();
    double load1 = sample["load1"].toDouble();

    // Convert bytes to megabytes for readability
    double memMb = memUsed / (1024.0 * 1024.0);
 
    // Creating table items (Qt manages their memory automatically)
    table_->setItem(i, 0, new QTableWidgetItem(timeStr));
    table_->setItem(i, 1, new QTableWidgetItem(QString::number(cpu, 'f', 2)));
    table_->setItem(i, 2, new QTableWidgetItem(QString::number(memMb, 'f', 2)));
    table_->setItem(i, 3, new QTableWidgetItem(QString::number(load1, 'f', 2)));
    }
}

void MainWindow::onErrorOccurred(const QString& message) {
    // In case of an error (e.g. server outage), we change the window title
    setWindowTitle("Server Monitor - ERROR: " + message);
}

void MainWindow::onClientConnected() {
    setWindowTitle("Server Monitor Dashboard");
    timer_->start(2000);
    refreshData();
}
} // namespace monitor
