#include "inc/LoadingWindow.hh"

LoadingWindow::LoadingWindow(QWidget *parent)
    : QWidget(parent), dotCount(0)
{
    // Ustawienia okna
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_DeleteOnClose);
    setFixedSize(300, 100);

    // Tworzenie etykiety
    label = new QLabel(tr("Ładowanie"), this);
    label->setAlignment(Qt::AlignCenter);
    label->setGeometry(10, 10, 280, 80);

    // Tworzenie timera do animacji kropek
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &LoadingWindow::updateLoadingText);
    timer->start(500); // 0.5 sekundy
}

LoadingWindow::~LoadingWindow()
{
    timer->stop();
}

void LoadingWindow::updateLoadingText()
{
    // Dodaj kropki (max 3), a potem zacznij od nowa
    dotCount = (dotCount + 1) % 4;
    QString dots(dotCount, '.');
    label->setText(tr("Ładowanie") + dots);
}
