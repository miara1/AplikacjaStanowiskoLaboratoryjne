#include "../inc/MenadzerWykresow.hh"

MenadzerWykresow::MenadzerWykresow(QWidget* widgetStatyczny, QWidget* widgetDynamiczny, QWidget* widgetCheckBox, QFrame* frameEdycjaStylu,
                                    QFrame* frameOddzielenie, QObject* parent)
    : QObject(parent),
    wykresStatyczny(new QChart()),
    wykresDynamiczny(new QChart()),
    widokStatyczny(new QChartView(wykresStatyczny)),
    widokDynamiczny(new QChartView(wykresDynamiczny)),
    serieDynamiczne(new SerieDynamiczne(widgetCheckBox, this)),
    serieStatyczne(new SerieStatyczne(this, wykresStatyczny)),
    ptrFrameEdycjaStylu{frameEdycjaStylu},
    ptrFrameOddzielenie{ frameOddzielenie },
    ptrWidgetCharStatyczna{ widgetStatyczny }
{
    // Inicjalizacja wykresu statycznego
    inicjalizujWykresStatyczny(widgetStatyczny, tr(TYTUL_WYKRES_STATYCZNY));
    // Inicjalizacja wykresu dynamicznego
    inicjalizujWykresDynamiczny(widgetDynamiczny, tr(TYTUL_WYKRES_DYNAMICZNY));

    serieStatyczne = new SerieStatyczne(this, wykresStatyczny);
    stylWykresu = new StylWykresu(this, frameEdycjaStylu,
                                  serieDynamiczne->getptrWSerieCheckBox(),
                                  serieStatyczne->getPtrWDaneSerii());



}
/*********************************************************
 *
 *
 *  Definicja inicjalizacji obu wykresow
 *
 *
 * *******************************************************/
void MenadzerWykresow::inicjalizujWykresStatyczny(QWidget* widget, const QString& tytul)
{
    // Usuń istniejący układ z widgetu, jeśli istnieje
    if (widget->layout()) {
        delete widget->layout();
    }

    // Tworzymy nowy wykres
    wykresStatyczny = new QChart();
    wykresStatyczny->setTitle(tytul);
    //wykresStatyczny->legend()->hide();


    // Tworzymy serie
    //QScatterSeries* seriaPom = new QScatterSeries();
    //QBoxPlotSeries* boxPlotSeria = new QBoxPlotSeries();
    //wykresStatyczny->addSeries(seriaPom);
    //wykresStatyczny->addSeries(boxPlotSeria);
    // seriaPom->append(100, 100); // Przykładowy punkt

    // Konfiguracja osi
    QValueAxis* axisXwyk = new QValueAxis();
    axisXwyk->setRange(0, MAX_OSI_X_STATYCZNA);
    axisXwyk->setTickCount(13);
    axisXwyk->setTitleText(tr("Masa [g]"));
    axisXwyk->setLabelFormat("%d");      // Formatowanie etykiet

    QValueAxis* axisYwyk = new QValueAxis();
    axisYwyk->setRange(0, 4100);
    axisYwyk->setTickCount(5);
    axisYwyk->setTitleText(tr("Wartość ADC [12bit]"));

    wykresStatyczny->addAxis(axisXwyk, Qt::AlignBottom);
    wykresStatyczny->addAxis(axisYwyk, Qt::AlignLeft);

    // Podłączanie serii do osi
    //seriaPom->attachAxis(axisXwyk);
    //seriaPom->attachAxis(axisYwyk);

    // Tworzenie widoku wykresu
    widokStatyczny = new QChartView(wykresStatyczny);
    widokStatyczny->setRenderHint(QPainter::Antialiasing);
    widokStatyczny->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Konfiguracja układu
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->addWidget(widokStatyczny);
    widget->setLayout(layout);

    // Ustawienie stylu
    ustawStylWykresu(Qt::black, Qt::white, QFont("Arial", 10, QFont::Bold), wykresStatyczny);
}



void MenadzerWykresow::inicjalizujWykresDynamiczny(QWidget* widget, const QString& tytul)
{
    // Dodajemy serie w celu ustawienia wygladu wykresu
    QLineSeries* seriaPom = new QLineSeries();

    wykresDynamiczny = new QChart();
    wykresDynamiczny->setTitle(tytul);
    wykresDynamiczny->addSeries(seriaPom);

    wykresDynamiczny->legend()->hide();
    //wykresDynamiczny->createDefaultAxes();
    QValueAxis* axisXwyk = new QValueAxis();
    axisXwyk->setTitleText(tr("Czas [ms]"));
    axisXwyk->setTickCount(22);
    axisXwyk->setRange(-0.1,2.0);

    QValueAxis* axisYwyk = new QValueAxis();
    axisYwyk->setTitleText(tr("Wartość ADC [12bit]"));

    wykresDynamiczny->setAxisX(axisXwyk,seriaPom);
    wykresDynamiczny->setAxisY(axisYwyk,seriaPom);
    //wykresDynamiczny->axes(Qt::Horizontal).first()->setRange(0, 500);
    //wykresDynamiczny->axes(Qt::Vertical).first()->setRange(0, 4100);


    // Inicjujowanie widoku
    widokDynamiczny = new QChartView(wykresDynamiczny, widget);
    widokDynamiczny->setRenderHint(QPainter::Antialiasing);
    widokDynamiczny->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Tworzenie layoutu i przypisanie go do widgetu
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->addWidget(widokDynamiczny);
    widget->setLayout(layout);

    // Ustawianie stylu
    ustawStylWykresu(Qt::black, Qt::white, QFont("Arial", 10, QFont::Bold), wykresDynamiczny);
}


/*********************************************************
 *
 *
 *  Dodajemy serie dynamiczna na wykres
 *  Wczytujemy dane serii odebrane z pomiaru
 *
 *
 * *******************************************************/
void MenadzerWykresow::dodajSerieDynamiczna(const QVector<int>& wPomiaryDynamiczne)
{

    SerieDynamiczne::SerieCheckBoxType nowaStruktura = serieDynamiczne->utworzNowaSerieDynamiczna();

    connect(nowaStruktura.seria, &QLineSeries::hovered, this, &MenadzerWykresow::gdySeriaNajechana);
    connect(nowaStruktura.seria, &QLineSeries::clicked, this, &MenadzerWykresow::obslugaKliknieciaSerii);
    connect( nowaStruktura.checkBox, &CheckBox::zmienionoInfoPogrubienieSeriiCheckBox, this, &MenadzerWykresow::wczytajStanPogrubieniaSerii );
    connect( nowaStruktura.checkBox,&CheckBox::dostosujOsie , this, &MenadzerWykresow::dostosujOsie);


    stylWykresu->ustawDomyslnyKolorSeriiDynamicznej(&nowaStruktura);

    //wykresDynamiczny->axes(Qt::Horizontal).first()->setRange(0, 500);
    //wykresDynamiczny->axes(Qt::Vertical).first()->setRange(0, 4100);

    wczytajWartosciSeriiDynamicznej(wPomiaryDynamiczne, nowaStruktura.seria);

    float czasMax = static_cast<float>(wPomiaryDynamiczne.size()-50.0f) / 500.0f;
    qDebug()<<"Czas max: " << czasMax;
    int iloscTickow = czasMax*11;

    int maxY = *std::max_element(wPomiaryDynamiczne.begin(), wPomiaryDynamiczne.end());
    int minY = *std::min_element(wPomiaryDynamiczne.begin(), wPomiaryDynamiczne.end());
    qDebug() << "Maksymalna wartość Y: " << maxY;
    qDebug() << "Minimalna wartość Y: " << minY;

    wykresDynamiczny->addSeries(nowaStruktura.seria);

    //wykresDynamiczny->createDefaultAxes();
    QValueAxis* osX = new QValueAxis(this);
    osX->setTickCount(iloscTickow);
    osX->setRange(-0.1,czasMax);

    QValueAxis* osY = new QValueAxis(this);
    osY->setRange(minY, maxY);

    nowaStruktura.seria->attachAxis(osX);
    nowaStruktura.seria->attachAxis(osY);

    wykresDynamiczny->axisX()->setRange(-0.1,czasMax);
    wykresDynamiczny->axisY()->setRange(minY,maxY);

    // ustawStylWykresu(Qt::black, Qt::white, QFont("Arial", 10, QFont::Bold), wykresDynamiczny);
    dostosujOsie();


}

void MenadzerWykresow::dodajPunktSerieStatyczna( int index_serii, QPointF punkt, QString informacjeOPomiarze, int najmniejsza, int najwieksza,
                                                double odchylenieSredniokwadratowe)
{
    QScatterSeries* seria = serieStatyczne->dodajPunktStatyczna( index_serii, punkt, informacjeOPomiarze, najmniejsza, najwieksza,
                                                                odchylenieSredniokwadratowe);
    stylWykresu->ustawDomyslnyKolorSeriiStatycznej(seria);

    if ( seria )
    {
        connect(seria, &QScatterSeries::clicked, this, &MenadzerWykresow::obslugaKliknieciaSerii );
        connect(seria, &QScatterSeries::hovered, this, &MenadzerWykresow::gdySeriaNajechana );
    }
}

void MenadzerWykresow::dodajPunktSerieStatyczna(QPointF punkt, QString informacjeOPomiarze, int najmniejsza, int najwieksza,
                                                double odchylenieSredniokwadratowe)
{
    QScatterSeries* seria = serieStatyczne->dodajPunktStatyczna( punkt, informacjeOPomiarze, najmniejsza, najwieksza,
                                                                odchylenieSredniokwadratowe);
    stylWykresu->ustawDomyslnyKolorSeriiStatycznej(seria);

    if ( seria )
    {
        connect(seria, &QScatterSeries::clicked, this, &MenadzerWykresow::obslugaKliknieciaSerii );
        connect(seria, &QScatterSeries::hovered, this, &MenadzerWykresow::gdySeriaNajechana );
    }
}

int MenadzerWykresow::usunPunktStatyczna()
{
    int zwrot = serieStatyczne->usunPunktStatyczna();

    if( zwrot == 0 ){ inkrStatPomoc--; }
    if( zwrot == 2 ){ inkrStatPomoc = 0; }

    return zwrot;
}

void MenadzerWykresow::inkrementujIndexSeriiStatycznych()
{
    if( !serieStatyczne->inkrementujIndexSeriiStatycznych() )
    {
        if ( ptrWidgetCharStatyczna )
        {
            QMessageBox::warning( ptrWidgetCharStatyczna, tr("Uwaga!"), tr("Tę akcję można wykonać tylko raz!\nNaciśnij przycisk ,,Od nowa'', aby wykonać nowe badanie") );
        }
    }
}

void MenadzerWykresow::resetujPomiarStatyczny()
{
    qDebug() << "========================RESET STATYCZNY================================";

    // Usuń wszystkie serie z wykresu statycznego
    while (!wykresStatyczny->series().isEmpty()) {
        QAbstractSeries* seria = wykresStatyczny->series().first();
        wykresStatyczny->removeSeries(seria);
        delete seria; // Usuń serie z pamięci
    }

    // Usuń istniejący układ z widgetu
    if (ptrWidgetCharStatyczna->layout()) {
        delete ptrWidgetCharStatyczna->layout();
    }

    // Tworzenie nowego wykresu i widoku
    delete wykresStatyczny;  // Usuń poprzedni wykres
    wykresStatyczny = new QChart();

    delete widokStatyczny;  // Usuń poprzedni widok
    widokStatyczny = new QChartView(wykresStatyczny, ptrWidgetCharStatyczna);
    widokStatyczny->setRenderHint(QPainter::Antialiasing);

    // Ponowna konfiguracja układu
    QVBoxLayout* layout = new QVBoxLayout(ptrWidgetCharStatyczna);
    layout->addWidget(widokStatyczny);
    ptrWidgetCharStatyczna->setLayout(layout);



    // Konfiguracja wykresu na nowo
    inicjalizujWykresStatyczny(ptrWidgetCharStatyczna, tr(TYTUL_WYKRES_STATYCZNY));



    // Inicjalizacja serii statycznych
    delete serieStatyczne;
    serieStatyczne = new SerieStatyczne(this, wykresStatyczny);

    // Inicjalizacja stylu
    delete stylWykresu;
    stylWykresu = new StylWykresu(this, ptrFrameEdycjaStylu,
                                  serieDynamiczne->getptrWSerieCheckBox(),
                                  serieStatyczne->getPtrWDaneSerii());

    qDebug() << "Reset statycznego wykresu zakończony.";
}

SerieStatyczne *MenadzerWykresow::getSerieStatyczne() const
{
    return serieStatyczne;
}

SerieDynamiczne *MenadzerWykresow::getSerieDynamiczne() const
{
    return serieDynamiczne;
}

void MenadzerWykresow::aktywujSerieRoznic()
{
    serieStatyczne->aktywujSerieRoznic();
}

void MenadzerWykresow::dodajPunktSeriaRoznic(float x, float y)
{
    if(!serieStatyczne->getIndexSeriiStatycznych()){ return; }
    QVector<SerieStatyczne::DaneSeriiType> struktura = serieStatyczne->getWSerie();

    QScatterSeries* seriaRosnaca = struktura[INDEX_WYKRES_STAT_ROSNACY].seria;
    QScatterSeries* seriaMalejaca = struktura[INDEX_WYKRES_STAT_MALEJACY].seria;

    float yRosnaca = 0, yMalejaca = 0, yWyp = 0;

    for ( const QPointF& punkt : seriaRosnaca->points() )
    {
        if(qFuzzyCompare(punkt.x(),x)) yRosnaca = punkt.y();
    }

    for ( const QPointF& punkt : seriaMalejaca->points() )
    {
        if(qFuzzyCompare(punkt.x(),x)) yMalejaca = punkt.y();
    }


    yWyp = yMalejaca - yRosnaca;


    QScatterSeries* seriaRoznic = serieStatyczne->getSeriaRoznic();
    seriaRoznic->setMarkerShape(QScatterSeries::MarkerShapeTriangle);
    seriaRoznic->setMarkerSize(10);
    //seriaRoznic->append(x, yWyp); // Dodanie nowego punktu do serii różnic

    // Wyliczanie min i max wartości Y dla seriaRoznic
    float minY = std::numeric_limits<float>::max();
    float maxY = std::numeric_limits<float>::lowest();

    for (const QPointF& punkt : seriaRoznic->points())
    {
        if (punkt.y() < minY)
            minY = punkt.y()-200;
        if (punkt.y() > maxY)
            maxY = punkt.y()+200;

        auto osiePionowe = wykresStatyczny->axes(Qt::Vertical);
        for (QAbstractAxis* os : osiePionowe) {
            if(os!=osiePionowe.first())
            {
            wykresStatyczny->removeAxis(os);
            delete os; // Zwolnienie pamięci
            }
        }
    }

    // Dostosowanie zakresu, aby obejmował 0, jeśli to konieczne
    if (minY > 0)
        minY = 0;
    if (maxY < 0)
        maxY = 0;

    // Tworzenie osi Y i X
    QValueAxis* osYRoz = new QValueAxis(this);
    //QValueAxis* osXRoz = new QValueAxis(this);


    QFont axisFont("Segoe UI", 12); // Czcionka Arial, rozmiar 16, pogrubienie
    QBrush axisBrush(Qt::white); // Kolor biały

    // Konfiguracja pionowych osi (Vertical Axes)
        osYRoz->setLabelsColor(Qt::white);   // Ustaw kolor etykiet
        osYRoz->setLabelsFont(axisFont);     // Ustaw czcionkę etykiet
        osYRoz->setGridLinePen(QPen(QColor(90,90,90,120))); // Opcjonalnie: Kolor siatki
        osYRoz->setTitleFont(axisFont);
        osYRoz->setTitleBrush(axisBrush);
        osYRoz->setTitleText(tr("Różnica ADC [12bit]"));

    osYRoz->setRange(minY, maxY);
    auto osiePoziome = wykresStatyczny->axes(Qt::Horizontal);

    if (!osiePoziome.isEmpty()) {
        seriaRoznic->attachAxis(osiePoziome.first());
    }
    // Dodanie osi i serii do wykresu
    wykresStatyczny->addAxis(osYRoz, Qt::AlignRight);
    //wykresStatyczny->addAxis(osXRoz, Qt::AlignBottom);
    wykresStatyczny->addSeries(seriaRoznic);

    // Łączenie osi z serią

    seriaRoznic->attachAxis(osYRoz);
    seriaRoznic->setName(tr("Rożnice wartości ADC"));
    //seriaRoznic->attachAxis(osXRoz);

    // Aktualizacja serii statycznych
    //serieStatyczne->dodajOsieSeriaRoznic(osXRoz, osYRoz);
    // Dodanie punktu do serii po przypisaniu osi

    seriaRoznic->append(x, yWyp);

    static bool isConnected = false;
    if (!isConnected) {
        connect(seriaRoznic, &QScatterSeries::clicked, this, [seriaRoznic](const QPointF& punktKlikniety) {
            QList<QPointF> punkty = seriaRoznic->points();

            int index = -1;
            for (int i = 0; i < punkty.size(); ++i) {
                if (qFuzzyCompare(punkty[i].x(), punktKlikniety.x()) &&
                    qFuzzyCompare(punkty[i].y(), punktKlikniety.y())) {
                    index = i;
                    break;
                }
            }

            if (index != -1) {
                // Formatowanie z HTML dla kolorów
                QString message = QString(tr(
                                      "<p>"
                                      "<span style='color:green;'>Odciążanie (x = %1)</span> - "
                                      "<span style='color:red;'>Obciążanie (x = %1)</span> = "
                                      "<b>%2</b>"
                                      "</p>"))
                                      .arg(punktKlikniety.x())
                                      .arg(punktKlikniety.y());

                QMessageBox msgBox;
                msgBox.setWindowTitle(tr("Informacja o punkcie"));
                msgBox.setText(message);
                msgBox.exec();
            }
        });
        isConnected = true;
    }


        connect(seriaRoznic, &QScatterSeries::hovered, this, &MenadzerWykresow::gdySeriaNajechana );
}

void MenadzerWykresow::dodajOsieSeriaRoznic(QValueAxis *osX, QValueAxis *osY)
{
    serieStatyczne->dodajOsieSeriaRoznic( osX, osY );
}

void MenadzerWykresow::usunOstatniZSeriiRoznic()
{
    serieStatyczne->usunOstatniZSeriiRoznic();
}

void MenadzerWykresow::zmienTytulDynam(QString nowyTytul, QString osX, QString osY)
{
    wykresDynamiczny->setTitle(nowyTytul);

    // Zmiana opisu osi X
    wykresDynamiczny->axes(Qt::Horizontal).first()->setTitleText(osX);

    // Zmiana opisu osi Y
    wykresDynamiczny->axes(Qt::Vertical).first()->setTitleText(osY);
}

void MenadzerWykresow::zmienTytulStat(QString nowyTytul, QString osX, QString osY)
{
    wykresStatyczny->setTitle(nowyTytul);

    // Zmiana opisu osi X
    wykresStatyczny->axes(Qt::Horizontal).first()->setTitleText(osX);

    // Zmiana opisu osi Y
    wykresStatyczny->axes(Qt::Vertical).first()->setTitleText(osY);
}


void MenadzerWykresow::wczytajStanPogrubieniaSerii(QLineSeries *seria, bool czyPogrubiona)
{
    SerieDynamiczne::SerieCheckBoxType* structSerie = serieDynamiczne->znajdzStruktureDlaSerii(seria);

    structSerie->czyPogrubiona = czyPogrubiona;

    ptrFrameEdycjaStylu->setVisible(czyPogrubiona);
    ptrFrameOddzielenie->setVisible(czyPogrubiona);
}

void MenadzerWykresow::aktualizujWartosciXSeriiDynam()
{
    qDebug() << "Aktualizacja punktów dla wszystkich widocznych serii.";

    qreal startX = -0.1; // Początkowa wartość dla X
    qreal stepX = 0.002;  // Przyrost wartości X

    // Iteracja po seriach dynamicznych
    for (auto& struktura : serieDynamiczne->getWSerieCheckBox()) {
        if (struktura.seria->isVisible()) {
            qDebug() << "Aktualizacja punktów dla serii: " << struktura.seria->name();

            QList<QPointF> nowePunkty; // Lista nowych punktów

            // Resetujemy startX dla każdej serii, aby wszystkie miały wspólny punkt początkowy
            qreal aktualnyX = startX;

            for (const QPointF& punkt : struktura.seria->points()) {
                // Zamiast Y ustawiamy wartości X od aktualnyX, inkrementując o stepX
                nowePunkty.append(QPointF(aktualnyX, punkt.y())); // Zmieniamy tylko X, zachowując Y
                aktualnyX += stepX; // Zwiększ X o krok
            }

            // Podmieniamy punkty w serii
            struktura.seria->replace(nowePunkty);
        }
    }
    qDebug() << "Aktualizacja punktów zakończona.";
}



void MenadzerWykresow::dostosujOsie()
{
    aktualizujWartosciXSeriiDynam();
    // Wyznacz zakresy dla wszystkich widocznych serii
    qDebug() << "Zmieniono widoczność serii, dostosowanie osi";

    // Inicjalizacja zakresów
    qreal minX = std::numeric_limits<qreal>::max();
    qreal maxX = std::numeric_limits<qreal>::min();
    qreal minY = std::numeric_limits<qreal>::max();
    qreal maxY = std::numeric_limits<qreal>::min();

    // Iteracja po seriach dynamicznych
    for (const auto& struktura : serieDynamiczne->getWSerieCheckBox()) {
        if (struktura.seria->isVisible())
        {
            for (const QPointF& punkt : struktura.seria->points())
            {
                minX = std::min(minX, punkt.x());
                maxX = std::max(maxX, punkt.x());
                minY = std::min(minY, punkt.y());
                maxY = std::max(maxY, punkt.y());
            }
        }
    }

    float czasMax = static_cast<float>(maxX-50.0f) / 500.0f;
    czasMax = std::round((czasMax*10.0f)/10.0f);
    qDebug()<<"Czas max: " << czasMax;
    int iloscTickow = czasMax*11;

    // Aktualizacja zakresów osi
    if (minX < maxX && minY < maxY) {
        maxX = std::round((maxX*1.0f)/1.0f);

        wykresDynamiczny->axisX()->setRange(-0.1, maxX);
        //wykresDynamiczny->axisX()->; // Ustaw liczbę podziałek (np. 10 równomiernie rozłożonych ticków)
        auto axisX = qobject_cast<QValueAxis *>(wykresDynamiczny->axisX());
        if (axisX) {
            axisX->setTickCount(iloscTickow); // Ustaw liczbę ticków na osi X
        }
        wykresDynamiczny->axisY()->setRange(minY, maxY);

        for (const auto& struktura : serieDynamiczne->getWSerieCheckBox())
        {
            if(wykresDynamiczny->axisX() && wykresDynamiczny->axisY())
            {
            struktura.seria->attachAxis(wykresDynamiczny->axisY());
            struktura.seria->attachAxis(wykresDynamiczny->axisX());
            }
        }
        qDebug() << "Zakres osi zaktualizowany: X(" << minX << "," << maxX << "), Y(" << minY << "," << maxY << ")";
    } else {
        qDebug() << "Brak widocznych danych do dostosowania osi.";
    }
}







/*********************************************************
 *
 *
 *  Ustawiamy styl wykresu: tlo, osie oraz tytul
 *
 *
 * *******************************************************/
void MenadzerWykresow::ustawStylWykresu(const QColor& kolorTla, const QColor& kolorOsi, const QFont& fontOsi, QChart* wykres)
{
    qDebug()<<"Ustaw styl!!";
    stylWykresu->ustawStylTla(wykres, kolorTla);
    stylWykresu->ustawStylOsi(wykres, kolorOsi, fontOsi);
}

/*********************************************************
 *
 *
 *  Obsluga klikniecia serii
 *
 *
 * *******************************************************/
void MenadzerWykresow::obslugaKliknieciaSerii(const QPointF &punktKlikniety)
{
    QAbstractSeries *seria = qobject_cast<QAbstractSeries*>(sender());
    if (!seria) {
        qDebug() << "\tNie udało się zidentyfikować serii.";
        return;
    }

    if (auto *lineSeries = qobject_cast<QLineSeries*>(seria)) {
        // Znajdź strukturę klikniętej serii
        SerieDynamiczne::SerieCheckBoxType* structSerie = serieDynamiczne->znajdzStruktureDlaSerii(lineSeries);

        if (!structSerie) {
            qDebug() << "\tNie ma serii";
            return;
        }

        zresetujPogrubienieSeriiDynamicznych(lineSeries); // Reset pogrubienia dla innych serii

        // Zmień stan klikniętej serii
        structSerie->czyPogrubiona = !structSerie->czyPogrubiona;
        structSerie->checkBox->zmienInfoStanPogrubieniaSerii(structSerie->czyPogrubiona);

        // Aktualizacja grubości linii
        QPen pen = lineSeries->pen();
        pen.setWidthF(structSerie->czyPogrubiona ? structSerie->grubosc + 2.0 : structSerie->grubosc);
        lineSeries->setPen(pen);
        qDebug()<<"\tCzyPogrubiona????: " << structSerie->czyPogrubiona;

        qDebug() << "\tZmieniono grubość linii na:"
                 << (structSerie->czyPogrubiona ? structSerie->grubosc + 2.0 : structSerie->grubosc);

        // Ustaw widoczność edycji stylu tylko dla pogrubionej serii
        ustawWartosciFrameWybranejSerii(structSerie);
        ptrFrameEdycjaStylu->setVisible(structSerie->czyPogrubiona);
        ptrFrameOddzielenie->setVisible(structSerie->czyPogrubiona);

    } else if (auto *scatterSeries = qobject_cast<QScatterSeries*>(seria)) {

        int inkr = inkrStatPomoc;
        qDebug()<<"!!!!!!!!!!!!!!!!Ilosc punktów aktualna!!!!!!!!!!!!!!!!!!!\n\t\t\t" << scatterSeries->points().count();
        qDebug() << "!!!!!!!inkrStatPom!!!!!!!!\n\t\t"<< inkrStatPomoc;
        int ilePomiarow = (inkr)%(scatterSeries->points().count());
        ++inkrStatPomoc;

        qDebug()<<"\tIle Pomiarów: " << ilePomiarow;

        if (!ilePomiarow) {

            qDebug() << "\tKliknięto serię typu QScatterSeries:" << scatterSeries->name();

            for (auto& struktura : serieStatyczne->getWSerie()) {
                if (struktura.seria == scatterSeries) {
                    // Znalezienie numeru punktu w serii
                    const auto& punkty = scatterSeries->points();
                    int numerPunktu = -1;

                    for (int i = 0; i < punkty.size(); ++i) {
                        if (qFuzzyCompare(punkty[i].x(), punktKlikniety.x()) &&
                            qFuzzyCompare(punkty[i].y(), punktKlikniety.y())) {
                            numerPunktu = i;
                            break;
                        }
                    }

                    if (numerPunktu != -1) {
                        QString informacja = struktura.informacjeOPunktach.value(numerPunktu, tr("Brak informacji dla tego punktu"));

                        // Tworzenie okienka informacyjnego
                        QMessageBox msgBox;
                        msgBox.setWindowTitle(tr("Informacje o punkcie"));
                        msgBox.setText(QString(tr("Numer punktu: %1\n%2")).arg(numerPunktu).arg(informacja));

                        // Ustawienie pozycji okienka przy myszce
                        QPoint globalPos = QCursor::pos(); // Pobiera globalną pozycję kursora
                        msgBox.move(globalPos);

                        // Wyświetlenie okienka
                        inkrStatPomoc = 1;
                        msgBox.exec();
                        qDebug() << "MSGBOX EXEC";
                    } else {
                        QMessageBox msgBox;
                        msgBox.setWindowTitle(tr("Błąd"));
                        msgBox.setText(tr("Nie znaleziono klikniętego punktu w serii."));

                        // Ustawienie pozycji okienka przy myszce
                        QPoint globalPos = QCursor::pos();
                        msgBox.move(globalPos);

                        // Wyświetlenie okienka
                        msgBox.exec();
                    }
                    break;
                }
            }
        }
    } else {
        qDebug() << "Kliknięto serię innego typu.";
    }
}

void MenadzerWykresow::wczytajWartosciSeriiDynamicznej(const QVector<int>& wektorPomiarow, QLineSeries* seria)
{
    int rozmiarWektora = wektorPomiarow.size();

    for (int i = 0 ; i <rozmiarWektora; i++)
    {
        seria->append(QPointF(i, wektorPomiarow[i]));
    }
}

void MenadzerWykresow::ustawWartosciFrameWybranejSerii(SerieDynamiczne::SerieCheckBoxType* structSerie)
{
    if (ptrFrameEdycjaStylu) {
        // Ustaw aktualną grubość na ComboBox
        QComboBox* comboGrubosc = ptrFrameEdycjaStylu->findChild<QComboBox*>("comboBoxGruboscSeriiCz1");
        if ( comboGrubosc ) {
        if (comboGrubosc) {
            comboGrubosc->setCurrentText(QString::number(structSerie->grubosc));
            qDebug() << "Zaktualizowano ComboBox grubości na:" << structSerie->grubosc;
        } else {
            qDebug() << "Nie znaleziono ComboBox grubości w ptrFrameEdycjaStylu!";
        }

        // Ustaw aktualny kolor na QPushButton lub inny widget
        QPushButton* btnKolor = ptrFrameEdycjaStylu->findChild<QPushButton*>("btnKolorSeriaDynamCz1");
        if (btnKolor) {
            QPen pen = structSerie->seria->pen();
            QColor kolor = pen.color(); // Pobierz aktualny kolor z pióra
            QString styl = QString("background-color: %1;").arg(kolor.name());
            btnKolor->setStyleSheet(styl);
            qDebug() << "Zaktualizowano kolor na przycisku:" << kolor.name();
        } else {
            qDebug() << "Nie znaleziono przycisku koloru w ptrFrameEdycjaStylu!";
        }

        QComboBox* comboStyl = ptrFrameEdycjaStylu->findChild<QComboBox*>("comboBoxStyl");
        if (comboStyl) {
            // Pobierz aktualny styl linii
            QPen pen = structSerie->seria->pen();
            Qt::PenStyle stylLinii = pen.style();
            QPixmap pixmap1(":/new/platforma_sily/ciaglaLinia.png");
            QColor color = QColor(80, 80, 80, 255);

            // Ustaw odpowiedni tekst w ComboBox na podstawie stylu
            switch (stylLinii) {
            case Qt::SolidLine:
                comboStyl->setCurrentText(tr("Linia ciągła"));
                comboStyl->setItemIcon(0, QIcon(stylWykresu->pokolorujPixmap(pixmap1, color)));
                break;
            case Qt::DashLine:
                comboStyl->setCurrentText(tr("Linia przerywana"));
                comboStyl->setItemIcon(1, QIcon(":/new/platforma_sily/liniaPrzerywana.png"));
                break;
            case Qt::DotLine:
                comboStyl->setCurrentText(tr("Linia kropkowana"));
                break;
            case Qt::DashDotLine:
                comboStyl->setCurrentText(tr("Linia kreska - kropka"));
                break;
            case Qt::DashDotDotLine:
                comboStyl->setCurrentText(tr("Linia kreska - dwie kropki"));
                break;
            default:
                comboStyl->setCurrentText(tr("Nieznany styl"));
                break;
            }

            QLineEdit* lineEditNazwa = ptrFrameEdycjaStylu->findChild<QLineEdit*>("lineEditNazwaSeriiDynam");

            if(lineEditNazwa)
            {
                lineEditNazwa->setText(QString("%1").arg(structSerie->seria->name()));
            }

            qDebug() << "Zaktualizowano ComboBox stylu linii na:" << comboStyl->currentText();
        } else {
            qDebug() << "Nie znaleziono ComboBox stylu linii w ptrFrameEdycjaStylu!";
        }
        } else {
            qDebug()<<"Nie ma combo grubosc";

            QComboBox* comboGrubosc = ptrFrameEdycjaStylu->findChild<QComboBox*>("comboBoxGruboscSeriiCz2");
            if ( comboGrubosc ) {
                if (comboGrubosc) {
                    comboGrubosc->setCurrentText(QString::number(structSerie->grubosc));
                    qDebug() << "Zaktualizowano ComboBox grubości na:" << structSerie->grubosc;
                } else {
                    qDebug() << "Nie znaleziono ComboBox grubości w ptrFrameEdycjaStylu!";
                }

                // Ustaw aktualny kolor na QPushButton lub inny widget
                QPushButton* btnKolor = ptrFrameEdycjaStylu->findChild<QPushButton*>("btnKolorSeriaDynamCz2");
                if (btnKolor) {
                    QPen pen = structSerie->seria->pen();
                    QColor kolor = pen.color(); // Pobierz aktualny kolor z pióra
                    QString styl = QString("background-color: %1;").arg(kolor.name());
                    btnKolor->setStyleSheet(styl);
                    qDebug() << "Zaktualizowano kolor na przycisku:" << kolor.name();
                } else {
                    qDebug() << "Nie znaleziono przycisku koloru w ptrFrameEdycjaStylu!";
                }

                QComboBox* comboStyl = ptrFrameEdycjaStylu->findChild<QComboBox*>("comboBoxStylCz2");
                if (comboStyl) {
                    // Pobierz aktualny styl linii
                    QPen pen = structSerie->seria->pen();
                    Qt::PenStyle stylLinii = pen.style();
                    QPixmap pixmap1(":/new/platforma_sily/ciaglaLinia.png");
                    QColor color = QColor(80, 80, 80, 255);

                    // Ustaw odpowiedni tekst w ComboBox na podstawie stylu
                    switch (stylLinii) {
                    case Qt::SolidLine:
                        comboStyl->setCurrentText(tr("Linia ciągła"));
                        comboStyl->setItemIcon(0, QIcon(stylWykresu->pokolorujPixmap(pixmap1, color)));
                        break;
                    case Qt::DashLine:
                        comboStyl->setCurrentText(tr("Linia przerywana"));
                        comboStyl->setItemIcon(1, QIcon(":/new/platforma_sily/liniaPrzerywana.png"));
                        break;
                    case Qt::DotLine:
                        comboStyl->setCurrentText(tr("Linia kropkowana"));
                        break;
                    case Qt::DashDotLine:
                        comboStyl->setCurrentText(tr("Linia kreska - kropka"));
                        break;
                    case Qt::DashDotDotLine:
                        comboStyl->setCurrentText(tr("Linia kreska - dwie kropki"));
                        break;
                    default:
                        comboStyl->setCurrentText(tr("Nieznany styl"));
                        break;
                    }

                    QLineEdit* lineEditNazwa = ptrFrameEdycjaStylu->findChild<QLineEdit*>("lineEditNazwaSeriiDynamCz2");

                    if(lineEditNazwa)
                    {
                        lineEditNazwa->setText(QString("%1").arg(structSerie->seria->name()));
                    }

                    qDebug() << "Zaktualizowano ComboBox stylu linii na:" << comboStyl->currentText();


                }
            }
        }
    }
}



void MenadzerWykresow::gdySeriaNajechana(const QPointF &wspolrzedne, bool czyNajechane)
{
    if (QLineSeries *lineSeries = qobject_cast<QLineSeries*>(sender())) {
        int iloscPunktow = lineSeries->points().count();
        qDebug()<<iloscPunktow;
        float przeliczoneX = 0;
        przeliczoneX = wspolrzedne.x();
        // if((wspolrzedne.x())>=0)
        // {
        //     // przeliczoneX = (2.0f*((float)(wspolrzedne.x()))-50.0f)/((float)iloscPunktow);

        // }

        if (czyNajechane) {
            QString text = QString("<b>%1</b><br>t: %2<br>y: %3")
            .arg(lineSeries->name())
                .arg(przeliczoneX)
                .arg(wspolrzedne.y());

            // Wyświetlenie QToolTip w miejscu kursora
            QToolTip::showText(QCursor::pos(), text);

        } else {
            //qDebug() << "Kursor opuścił linię.";
            QToolTip::hideText(); // Ukryj tooltip, jeśli kursor opuści serię
        }
        return;
    }

    if (QScatterSeries *scatterSeries = qobject_cast<QScatterSeries*>(sender())) {
        if (czyNajechane) {
            QString text = QString("<b>%1</b><br>x: %2<br>y: %3")
            .arg(scatterSeries->name())
                .arg(wspolrzedne.x())
                .arg(wspolrzedne.y());

            // Wyświetlenie QToolTip w miejscu kursora
            QToolTip::showText(QCursor::pos(), text);

        } else {
            //qDebug() << "Kursor opuścił punkty.";
            QToolTip::hideText(); // Ukryj tooltip, jeśli kursor opuści serię
        }
        return;
    }

    qDebug() << "Nadawca sygnału nie jest ani QLineSeries, ani QScatterSeries.";
    QToolTip::hideText();
}

/*********************************************************
 *
 *
 *  Zresetuj pogrubienie wszystkich serii
 *
 *
 * *******************************************************/
void MenadzerWykresow::zresetujPogrubienieSeriiDynamicznych(QLineSeries* lineSeries)
{
    for (auto& serieCheckBox : serieDynamiczne->getWSerieCheckBox()) {
        if (serieCheckBox.seria != lineSeries && serieCheckBox.czyPogrubiona) {
            serieCheckBox.czyPogrubiona = false;
            serieCheckBox.checkBox->zmienInfoStanPogrubieniaSerii(false); // Aktualizuj CheckBox
            QPen pen = serieCheckBox.seria->pen();
            pen.setWidthF(serieCheckBox.grubosc); // Przywróć oryginalną grubość
            serieCheckBox.seria->setPen(pen);
            //qDebug() << "Odznaczono serię:" << serieCheckBox.seria->name();
        }
    }
}
