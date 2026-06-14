#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QTimer>
#include <QDateTime>
#include <QFont>

#include "system_monitor.h"

class PanelWindow : public QWidget
{
public:
    PanelWindow(QWidget *parent = nullptr) : QWidget(parent)
    {
        setWindowTitle("ROCK 5 ITX Control Panel");
        resize(800, 480);

        QFont titleFont;
        titleFont.setPointSize(24);
        titleFont.setBold(true);

        QFont textFont;
        textFont.setPointSize(16);

        titleLabel = new QLabel("ROCK 5 ITX 控制面板");
        titleLabel->setFont(titleFont);

        timeLabel = new QLabel("时间: --");
        tempLabel = new QLabel("温度: --");
        cpuLabel = new QLabel("CPU: --");
        ipLabel = new QLabel("IP: --");
        sshLabel = new QLabel("SSH: --");

        timeLabel->setFont(textFont);
        tempLabel->setFont(textFont);
        cpuLabel->setFont(textFont);
        ipLabel->setFont(textFont);
        sshLabel->setFont(textFont);

        QPushButton *refreshButton = new QPushButton("刷新状态");
        QPushButton *exitButton = new QPushButton("退出");

        refreshButton->setMinimumHeight(70);
        exitButton->setMinimumHeight(70);

        refreshButton->setFont(textFont);
        exitButton->setFont(textFont);

        QGridLayout *infoLayout = new QGridLayout;
        infoLayout->addWidget(timeLabel, 0, 0, 1, 2);
        infoLayout->addWidget(tempLabel, 1, 0);
        infoLayout->addWidget(cpuLabel, 1, 1);
        infoLayout->addWidget(ipLabel, 2, 0);
        infoLayout->addWidget(sshLabel, 2, 1);

        QVBoxLayout *mainLayout = new QVBoxLayout;
        mainLayout->addWidget(titleLabel);
        mainLayout->addLayout(infoLayout);
        mainLayout->addStretch();
        mainLayout->addWidget(refreshButton);
        mainLayout->addWidget(exitButton);

        setLayout(mainLayout);

        connect(refreshButton, &QPushButton::clicked, this, [this]() {
            updateStatus();
        });

        connect(exitButton, &QPushButton::clicked, this, [this]() {
            close();
        });

        QTimer *timer = new QTimer(this);

        connect(timer, &QTimer::timeout, this, [this]() {
            updateStatus();
        });

        timer->start(1000);

        updateStatus();
    }

private:
    QLabel *titleLabel;
    QLabel *timeLabel;
    QLabel *tempLabel;
    QLabel *cpuLabel;
    QLabel *ipLabel;
    QLabel *sshLabel;

    SystemMonitor monitor;

    void updateStatus()
    {
        timeLabel->setText("时间: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
        tempLabel->setText("温度: " + monitor.getTemperature());
        cpuLabel->setText("CPU: " + monitor.getCpuUsage());
        ipLabel->setText("IP: " + monitor.getIpAddress());
        sshLabel->setText("SSH: " + monitor.getSshStatus());
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    PanelWindow window;
    window.showFullScreen();

    return app.exec();
}