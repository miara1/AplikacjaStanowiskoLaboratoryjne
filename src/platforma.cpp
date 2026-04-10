#include "../inc/platforma.hh"

Platforma::Platforma(QWidget *parent):
    QWidget{parent}
{
    if(zaladujFunkcjeZPluginu(DOMYSLNY_PLUGIN))
    {
        qDebug() << "Pomyślnie wczytano domyślny plugin fukncji";
    } else {
        qDebug() << "Błąd czytania pluginu funkcji";
    }


    qDebug() << "Tworzę platformę!";
    ptrScena = new QGraphicsScene(this);
    qDebug() << "Utworzyłem scenę.";
}

QRadialGradient Platforma::generuj_gradient(double sigma, double cx, double cy, QGraphicsScene *scena) {
    scena->setSceneRect(0, 0, 400, 400);
    double promien = 400 * sqrt(2);
    QImage image(400, 400, QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    //qDebug() << "Tworzę obraz gradientu o wymiarach 400x400";

    QPainter painter(&image);
    QRadialGradient gradient(cx, cy, promien);
    //qDebug() << "Generuję gradient o promieniu = " << promien;

    for (int i = 0; i <= 100; i += 1) {
        double x = i / 100.0;
        double wartosc = ptrWyliczEkstrapolowaneObciazenie(x, 0.0, sigma);
        int colorValue = static_cast<int>(std::max((1.0 - wartosc) * 255, 1.0));
        gradient.setColorAt(x, QColor(255, colorValue, colorValue, 255));
        //if (i % 20 == 0) qDebug() << "Poziom jasności dla x = " << x << ": " << colorValue;
    }

    gradient.setColorAt(1.0, QColor(255, 255, 255, 0));
    painter.setBrush(QBrush(gradient));
    painter.drawRect(0, 0, 400, 400);

    //qDebug()<<"Scena width i height: "<< scena->width() << " " << scena->height();
    QImage scenaImage(scena->width(), scena->height(), QImage::Format_ARGB32);
    scenaImage.fill(Qt::transparent);

    QPainter scenaPainter(&scenaImage);
    scena->render(&scenaPainter);
    scenaPainter.end();
    //qDebug() << "Renderuję scenę do obrazu";

    //qDebug() << "Wymiary image: " << image.width() << "x" << image.height();
    //qDebug() << "Wymiary scenaImage: " << scenaImage.width() << "x" << scenaImage.height();

    for (int x = 0; x < image.width(); ++x) {
        for (int y = 0; y < image.height(); ++y) {
            QColor kolorGradientu = image.pixelColor(x, y);

            QColor kolorSceny = scenaImage.pixelColor(x, y);
            if (kolorGradientu.blue() > 0) {
                int g = qMax(kolorGradientu.green() - kolorSceny.green(), 0);
                int b = qMax(kolorGradientu.blue() - kolorSceny.blue(), 0);
                scenaImage.setPixelColor(x, y, QColor(0, abs(255-g), abs(255-b), kanalAlfa));
            }
        }
    }

    scena->setBackgroundBrush(QBrush(QPixmap::fromImage(scenaImage)));
    //qDebug()<<"===AdresSceny z platforma: " << scena;
    //qDebug() << "Zaktualizowano tło sceny i sceny debugowania.";

    return gradient;
}



double Platforma::funkcja_gaussa(double x, double mu, double sigma)
{
    //return (1 / sqrt(2 * M_PI) * sigma) * exp(-0.5 * pow((x - mu) / sigma, 2.0));
    return exp(-0.5 * pow((x - mu) / sigma, 2.0));
}

// Funkcja Gaussa
double Platforma::funkcja_gaussa_tab(int x, int y, int x0, int y0, double sigma) {
    double exponenta = -((x - x0) * (x - x0) + (y - y0) * (y - y0)) / (2 * sigma * sigma);
    return exp(exponenta);
}

void Platforma::wylicz_tablice_z_gaussem(double **tablica, double sigma)
{
    int srodekX = ROZMIAR_TAB / 2;
    int srodekY = ROZMIAR_TAB / 2;

    // Wypełnianie tablicy wartościami funkcji Gaussa
    for (int i = 0; i < ROZMIAR_TAB; ++i) {
        for (int j = 0; j < ROZMIAR_TAB; ++j) {
            tablica[i][j] = funkcja_gaussa_tab(i, j, srodekX, srodekY, sigma);
        }
    }
}

void Platforma::narysuj_funkcje_gaussa(int startX, int startY, QGraphicsScene *scena)
{
    QImage image(400, 400, QImage::Format_ARGB32);  // Tworzymy obraz, na którym umieścimy gradient
    image.fill(Qt::transparent);  // Wypełniamy obraz przezroczystością

    QPainter painter(&image);
}

void Platforma::aktualizujSigmy(float sigmaC1, float sigmaC2, float sigmaC3, float sigmaC4)
{
    SigmaC1 = sigmaC1;
    SigmaC2 = sigmaC2;
    SigmaC3 = sigmaC3;
    SigmaC4 = sigmaC4;

    wyczyscScene(ptrScena);

    generuj_gradient(SigmaC1, POLOZENIE_CX_CZUJNIK_1, POLOZENIE_CY_CZUJNIK_1, ptrScena);
    generuj_gradient(SigmaC2, POLOZENIE_CX_CZUJNIK_2, POLOZENIE_CY_CZUJNIK_2, ptrScena);
    generuj_gradient(SigmaC3, POLOZENIE_CX_CZUJNIK_3, POLOZENIE_CY_CZUJNIK_3, ptrScena);
    generuj_gradient(SigmaC4, POLOZENIE_CX_CZUJNIK_4, POLOZENIE_CY_CZUJNIK_4, ptrScena);

    update();
}

void Platforma::wczytajPluginRozpoznawaniaGestow()
{
    // Otwórz okno dialogowe do wyboru pliku pluginu
    QString pluginPath = QFileDialog::getOpenFileName(
        this,
        tr("Wybierz plugin do załadowania"),
        "",
        tr("Pliki pluginów (*.so *.dll *.dylib)"));

    // Sprawdź, czy użytkownik wybrał plik
    if (pluginPath.isEmpty()) {
        QMessageBox::information(this, tr("Brak pliku"), tr("Nie wybrano żadnego pliku pluginu."));
        return;
    }

    // Załaduj bibliotekę dynamiczną
    QLibrary pluginLibrary(pluginPath);

    // Sprawdź, czy biblioteka została poprawnie załadowana
    if (!pluginLibrary.load()) {
        QMessageBox::critical(this, tr("Błąd ładowania pluginu"),
                              tr("Nie udało się załadować pluginu.\n\nBłąd: %1")
                                  .arg(pluginLibrary.errorString()));
        return;
    }

    // Pobierz wskaźnik na funkcję z biblioteki
    ptrPluginRozpoznawanieGestow = reinterpret_cast<char* (*)()>(
        pluginLibrary.resolve("pluginGestow2"));

    // Sprawdź, czy funkcja została poprawnie zidentyfikowana
    if (!ptrPluginRozpoznawanieGestow) {
        QMessageBox::critical(this, tr("Błąd ładowania funkcji"),
                              tr("Nie udało się znaleźć funkcji 'rozpoznawanieGestow' w pluginie."));
        pluginLibrary.unload();
        return;
    }

    // Funkcja została pomyślnie załadowana
    QMessageBox::information(this, tr("Sukces"),
                             tr("Plugin został pomyślnie załadowany, a funkcja 'rozpoznawanieGestow' jest dostępna."));

    // Wywołanie funkcji (opcjonalnie)
    qDebug() << "Wywołanie funkcji z pluginu...";
    qDebug()<<ptrPluginRozpoznawanieGestow();
}

void Platforma::paintEvent(QPaintEvent * )
{
}

void Platforma::wyczyscScene(QGraphicsScene *scena) {
    if (!scena) {
        qDebug() << "Scena jest nullptr!";
        return;
    }
    // Usuń wszystkie elementy ze sceny
    scena->clear();

    // Ustaw przezroczyste tło
    scena->setBackgroundBrush(Qt::transparent);

    //qDebug() << "Scena została wyczyszczona.";
}

QGraphicsScene *Platforma::getPtrScena() const
{
    return ptrScena;
}

bool Platforma::zaladujFunkcjeZPluginu(const QString &nazwaFunkcji) {
    QString sciezkaDoPluginu = QString(SCIEZKA_FOLDERU_PLUGIN) + nazwaFunkcji + ".so";

    QLibrary biblioteka(sciezkaDoPluginu);
    if (!biblioteka.load()) {
        qDebug() << "Nie udało się załadować pluginu:" << biblioteka.errorString();
        return false;
    }

    typedef double (*PluginFunc)(double, double, double);
    PluginFunc funkcja = reinterpret_cast<PluginFunc>(biblioteka.resolve(nazwaFunkcji.toUtf8().constData()));
    if (!funkcja) {
        qDebug() << "Nie udało się odnaleźć funkcji w pluginie.";
        return false;
    }

    ptrWyliczEkstrapolowaneObciazenie = funkcja;
    qDebug() << "Funkcja z pluginu została załadowana pomyślnie.";
    return true;
}
