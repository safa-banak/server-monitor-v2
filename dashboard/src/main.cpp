#include <QApplication>
#include "MainWindow.h"
int main(int argc, char* argv[]) {
    // 1. Creating the main Qt application object (managing the event loop and general settings)
    QApplication app(argc, argv);

    // 2. Creating the main window
    monitor::MainWindow window;

    // 3. Show window
    window.show();

    // 4. Entering the event loop: This line blocks execution and does not return until the window is closed.
    return app.exec();
}
