#include "inc/mainwindow.hh"
#include "inc/LoadingWindow.hh"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QTimer>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "Praca_inzynierska_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            qDebug()<<baseName;
            a.installTranslator(&translator);
            break;
        }
    }

    // Tworzenie okna ładowania
    LoadingWindow *loadingWindow = new LoadingWindow();
    loadingWindow->show();


    // Utworzenie timera do opóźnienia ładowania MainWindow
    // QTimer::singleShot(5000, [&]() {
    //    qDebug() << "Ładowanie zakończone, uruchamiamy MainWindow";

        // Po 5 sekundach zamknij okno ładowania i otwórz MainWindow
        loadingWindow->close();
        delete loadingWindow;

        MainWindow *w = new MainWindow();
        w->setWindowTitle("Praca inżynierska");
        w->showMaximized();
    // });

    return a.exec();
}
