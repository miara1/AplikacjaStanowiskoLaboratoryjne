#ifndef LOADINGWINDOW_HH
#define LOADINGWINDOW_HH

#include <QWidget>
#include <QLabel>
#include <QTimer>

class LoadingWindow : public QWidget
{
    Q_OBJECT

public:
    explicit LoadingWindow(QWidget *parent = nullptr);
    ~LoadingWindow();

public slots:
    void updateLoadingText(); // Animacja kropek

private:
    QLabel *label;
    QTimer *timer;
    int dotCount;
};

#endif // LOADINGWINDOW_HH
