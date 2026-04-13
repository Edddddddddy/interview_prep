#include <QApplication>
#include <QCoreApplication>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow() {
        auto* central = new QWidget(this);
        auto* layout = new QVBoxLayout(central);
        label_ = new QLabel("count = 0", central);
        auto* button = new QPushButton("Add", central);

        layout->addWidget(label_);
        layout->addWidget(button);
        setCentralWidget(central);

        connect(button, &QPushButton::clicked, this, &MainWindow::increase);

        auto* timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &MainWindow::increase);
        timer->start(1000);

        resize(240, 120);
    }

private slots:
    void increase() {
        ++count_;
        label_->setText(QString("count = %1").arg(count_));
    }

private:
    QLabel* label_ = nullptr;
    int count_ = 0;
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.show();

    if (QCoreApplication::arguments().contains("--auto-quit")) {
        QTimer::singleShot(1200, &app, &QCoreApplication::quit);
    }

    return app.exec();
}

#include "main.moc"
