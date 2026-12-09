#include "MainWindow.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QDateTime>
#include <QHeaderView>
#include <QJsonObject>

namespace monitor {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      table_(new QTableWidget(this)),
      timer_(new QTimer(this)),
      targetHostId_("0f581027f07a432685b2e843f9abe733")
{
    setupUi();

    // 1. Creat a network client
    client_ = new QueryClient("127.0.0.1", 9001, this);

    // 2. Connect client signals to slots in this window
    connect(client_, &QueryClient::samplesReceived, this, &MainWindow::onSamplesReceived);
    connect(client_, &QueryClient::errorOccurred, this, &MainWindow::onErrorOccurred);
    connect(client_, &QueryClient::connected, this, &MainWindow::onClientConnected);
    // 3. Set timer for every 2 seconds
    connect(timer_, &QTimer::timeout, this, &MainWindow::refreshData);
    //timer_->start(2000);

    // 4. Once at the start, get the data
    //refreshData();
}

void MainWindow::setupUi() {
    setWindowTitle("Server Monitor Dashboard");
    resize(800, 600);

    // Create a central widget (each QMainWindow has a central widget)
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout* layout = new QVBoxLayout(centralWidget);

    QLabel* statusLabel = new QLabel("Monitoring Host: " + targetHostId_, this);
    statusLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    layout->addWidget(statusLabel);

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
