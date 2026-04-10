#include "../inc/SerieStatyczne.hh"



SerieStatyczne::SerieStatyczne(QObject *parent, QChart* chartStatyczna)
    : QObject{ parent }
    , indexSeriiStatycznych( 0 )
    , ptrChartStatyczna{ chartStatyczna }
    , ptrParent { parent }
{
}


QScatterSeries* SerieStatyczne::dodajPunktStatyczna(int index_serii, QPointF punkt, QString informacjeOPomiarze, int najmniejsza, int najwieksza,
                                                    double odchylenieSredniokwadratowe)
{
    if ( informacjeOPomiarze.isEmpty() )
    {
        qDebug()<<"Błąd we wczytywaniu punktu statycznego. Brakuje informacji";
        return nullptr;
    }

    if (index_serii == -1) {
        index_serii = indexSeriiStatycznych; // Użyj zmiennej prywatnej
    }
    /************************************************************************************/

    // Dopasuj rozmiar wSerie do potrzeb
    if (index_serii >= wSerie.size()) {
        wSerie.resize(index_serii + 1);
    }

    // Jeśli seria na indeksie nie istnieje, twórz nową
    if (!wSerie[index_serii].seria) {
        QScatterSeries* seria = new QScatterSeries(this);
        if(index_serii == INDEX_WYKRES_STAT_ROSNACY)
        {
            seria->setName(tr("Obciążanie"));
        } else if(index_serii == INDEX_WYKRES_STAT_MALEJACY)
        {
            seria->setName(tr("Odciążanie"));
        }

        //seria->setName(QString("Seria %1").arg(index_serii + 1));
        ptrChartStatyczna->addSeries(seria);
        seria->attachAxis(ptrChartStatyczna->axisX());
        seria->attachAxis(ptrChartStatyczna->axisY());
        seria->setMarkerSize(2);


        wSerie[index_serii] = DaneSerii(seria);
        qDebug() << "Dodano nową serię na indeksie: " << index_serii;
    }

    if(!wSerie[index_serii].seriaBledow)
    {
        QBoxPlotSeries* boxPlotSeria = new QBoxPlotSeries(this);
        boxPlotSeria->setName(QString(tr("Seria bledow %1")).arg(index_serii + 1));

        QValueAxis* axisXboxPlot = new QValueAxis(this);
        axisXboxPlot->setRange(0,MAX_OSI_X_STATYCZNA);
        axisXboxPlot->setTickInterval(INTERWAL_BOX_PLOT);

        boxPlotSeria->attachAxis(axisXboxPlot);
        boxPlotSeria->attachAxis(ptrChartStatyczna->axisY());
        ptrChartStatyczna->addSeries(boxPlotSeria);

        wSerie[index_serii].seriaBledow = boxPlotSeria;
    }

    // Pobierz strukturę serii
    DaneSerii& strukturaSerii = wSerie[index_serii];
    int punktX = punkt.x();
    int punktY = punkt.y();

    // Dodaj punkt do serii
    if (strukturaSerii.seria) {
        strukturaSerii.seria->append(punktX, punktY);
        int numerPunktu = strukturaSerii.seria->count() - 1;
        strukturaSerii.informacjeOPunktach[numerPunktu] = informacjeOPomiarze;

        QVector<double>tempWektor;
        tempWektor.resize(3);
        tempWektor[0] = najmniejsza; tempWektor[1] = najwieksza; tempWektor[2] = odchylenieSredniokwadratowe;

        strukturaSerii.wartosciInformacjeOPunktach.push_back(tempWektor);

        qDebug() << "Punkt dodany do serii: " << index_serii << ", Informacja: " << informacjeOPomiarze;
    } else {
        qWarning() << tr("Błąd: wskaźnik na serię jest nullptr!");
    }

    if(strukturaSerii.seriaBledow)
    {
        dodajBladStatyczna(punktX, punktY, najmniejsza, najwieksza, wSerie[index_serii].seriaBledow);
    } else {
        qDebug() << "nie ma wskaźnika na serię";
    }

    return strukturaSerii.seria;
}

QScatterSeries* SerieStatyczne::dodajPunktStatyczna(QPointF punkt, QString informacjeOPomiarze, int najmniejsza, int najwieksza,
                                                    double odchylenieSredniokwadratowe)
{
    if ( informacjeOPomiarze.isEmpty() )
    {
        qDebug()<<"Błąd we wczytywaniu punktu statycznego. Brakuje informacji";
        return nullptr;
    }
    int index_serii = indexSeriiStatycznych;

    qDebug()<<"ilosc serii: " << ptrChartStatyczna->series().size();

    /************************************************************************************/

    // Dopasuj rozmiar wSerie do potrzeb
    if (index_serii >= wSerie.size()) {
        wSerie.resize(index_serii + 1);
    }

    // Jeśli seria na indeksie nie istnieje, twórz nową
    if (!wSerie[index_serii].seria) {
        QScatterSeries* seria = new QScatterSeries(this);

        if(index_serii == INDEX_WYKRES_STAT_ROSNACY)
        {
            seria->setName(tr("Obciążanie"));
        } else if(index_serii == INDEX_WYKRES_STAT_MALEJACY)
        {
            seria->setName(tr("Odciążanie"));
        }

        //seria->setName(QString("Seria %1").arg(index_serii + 1));
        ptrChartStatyczna->addSeries(seria);
        seria->attachAxis(ptrChartStatyczna->axisX());
        seria->attachAxis(ptrChartStatyczna->axisY());
        seria->setMarkerSize(10);

        wSerie[index_serii] = DaneSerii(seria);
        qDebug() << "Dodano nową serię na indeksie: " << index_serii;
    }

    // if(!wSerie[index_serii].seriaBledow)
    // {
    //     QBoxPlotSeries* boxPlotSeria = new QBoxPlotSeries(this);
    //     boxPlotSeria->setName(QString("Seria bledow %1").arg(index_serii + 1));

    //     QValueAxis* axisXboxPlot = new QValueAxis(ptrChartStatyczna);
    //     axisXboxPlot->setRange(0,MAX_OSI_X_STATYCZNA);
    //     axisXboxPlot->setTickInterval(INTERWAL_BOX_PLOT);
    //     //axisXboxPlot->setTickCount(100);

    //     boxPlotSeria->attachAxis(axisXboxPlot);
    //     boxPlotSeria->attachAxis(ptrChartStatyczna->axisY());

    //     for (int i = 0; i < MAX_OSI_X_STATYCZNA; ++i)
    //     {
    //         QBoxSet* boxSet = new QBoxSet("", this); // Tworzenie nowego QBoxSet
    //         boxPlotSeria->append(boxSet);
    //     }

    //     QPen pen = boxPlotSeria->pen();
    //     QBrush brush = boxPlotSeria->brush();

    //     brush.setColor(Qt::blue);
    //     pen.setColor(Qt::red);
    //     pen.setWidthF(2.0);

    //     boxPlotSeria->setPen(pen);
    //     boxPlotSeria->setBrush(brush);

    //     ptrChartStatyczna->addSeries(boxPlotSeria);
    //     ptrChartStatyczna->createDefaultAxes();

    //     wSerie[index_serii].seriaBledow = boxPlotSeria;
    // }

    // Zakres dla osi X
    // QValueAxis* axisX = new QValueAxis(ptrChartStatyczna);
    // axisX->setRange(0, MAX_OSI_X_STATYCZNA);
    // //axisX->setTickInterval(INTERWAL_BOX_PLOT);  // Opcjonalnie: kontrola odstępów między tickami
    // axisX->setTickCount(11);
    // axisX->setLabelFormat("%d");
    // ptrChartStatyczna->setAxisX(axisX);

    // // Zakres dla osi Y
    // QValueAxis* axisY = new QValueAxis(ptrChartStatyczna);
    // axisY->setRange(0, 4100);  // Dostosuj zakres Y do swoich danych
    // ptrChartStatyczna->setAxisY(axisY);

    // static_cast<QValueAxis*>(ptrChartStatyczna->axisX())->setGridLineVisible(true);
    // static_cast<QValueAxis*>(ptrChartStatyczna->axisY())->setGridLineVisible(true);

    // wSerie[index_serii].seria->attachAxis(ptrChartStatyczna->axisX());
    // wSerie[index_serii].seria->attachAxis(ptrChartStatyczna->axisY());

    // wSerie[index_serii].seriaBledow->attachAxis(ptrChartStatyczna->axisX());
    // wSerie[index_serii].seriaBledow->attachAxis(ptrChartStatyczna->axisY());


    // Pobierz strukturę serii
    DaneSerii& strukturaSerii = wSerie[index_serii];
    int punktX = punkt.x();
    int punktY = punkt.y();

    // Dodaj punkt do serii
    if (strukturaSerii.seria) {
        strukturaSerii.seria->append(punktX, punktY);
        int numerPunktu = strukturaSerii.seria->count() - 1;
        strukturaSerii.informacjeOPunktach[numerPunktu] = informacjeOPomiarze;
        QVector<double>tempWektor;
        if( index_serii == INDEX_WYKRES_STAT_ROSNACY )
        {
            tempWektor.resize(3);
            tempWektor[0] = najmniejsza; tempWektor[1] = najwieksza; tempWektor[2] = odchylenieSredniokwadratowe;

        } else if( index_serii == INDEX_WYKRES_STAT_MALEJACY ) {
            qDebug()<<"Resize do 4";
            tempWektor.resize(4);
            tempWektor[0] = najmniejsza; tempWektor[1] = najwieksza; tempWektor[2] = odchylenieSredniokwadratowe;
            qDebug()<<"Dodano już 3";
            qDebug() << "rozmiar seriarozmic: " << seriaRoznic->points().count();
            if(seriaRoznic->points().count())
            {
                tempWektor[3] = seriaRoznic->at(2*numerPunktu-2).y();
            } else  { tempWektor[3] = (strukturaSerii.seria->at(0).y()) -
                                wSerie[INDEX_WYKRES_STAT_ROSNACY].seria->at(wSerie[INDEX_WYKRES_STAT_ROSNACY].seria->count()-1).y();}
            qDebug()<<"Dodalem wartosci na wektor siz 4";
        }

        strukturaSerii.wartosciInformacjeOPunktach.push_back(tempWektor);

        qDebug() << "Punkt dodany do serii: " << index_serii << ", Informacja: " << informacjeOPomiarze;
    } else {
        qWarning() << tr("Błąd: wskaźnik na serię jest nullptr!");
    }

    // if(strukturaSerii.seriaBledow)
    // {
    //     dodajBladStatyczna(punktX, punktY, najmniejsza, najwieksza, wSerie[index_serii].seriaBledow);
    // } else {
    //     qDebug() << "nie ma wskaźnika na serię";
    // }

    return strukturaSerii.seria;

}

int SerieStatyczne::usunPunktStatyczna()
{
    qDebug()<<"Usuwam ostani pomiar";
    DaneSeriiType aktualnaStruktura = wSerie[indexSeriiStatycznych];
    int indexOstatnia = aktualnaStruktura.seria->points().count() - 1;

    aktualnaStruktura.seria->remove(indexOstatnia);
    aktualnaStruktura.informacjeOPunktach.remove(indexOstatnia);

    //sprawdzamy czy zostało coś po usunięciu
    if ( indexOstatnia  == 0) { return 2; }
    return 0;
}

void SerieStatyczne::dodajBladStatyczna(int x, int y, int najmniejsza, int najwieksza, QBoxPlotSeries* boxPlotSeries)
{
    int iloscPustychSerii = x / INTERWAL_BOX_PLOT;
    //int iloscPustychSerii = 100;
    qDebug()<<"IloscPustychSerii: " << iloscPustychSerii;
    qDebug()<<"Najmniejsza, najwieksza: " << najmniejsza << " " << najwieksza;

        qDebug()<<"Tyle mamy serii przed forem: " << boxPlotSeries->boxSets().count();

    QBoxSet* boxSet = boxPlotSeries->boxSets().at(x-1);


    qDebug()<<"Tyle mamy serii po forze: " << boxPlotSeries->boxSets().count();
    QString imie = QString("%1").arg(boxPlotSeries->boxSets().count());
    QBoxSet* pasekBledu = new QBoxSet(imie, this);

    pasekBledu->setValue(QBoxSet::LowerExtreme,najmniejsza+1000);
    pasekBledu->setValue(QBoxSet::LowerQuartile,y);
    pasekBledu->setValue(QBoxSet::Median,y);
    pasekBledu->setValue(QBoxSet::UpperQuartile, y);
    pasekBledu->setValue(QBoxSet::UpperExtreme, najwieksza+1000);
    ptrChartStatyczna->createDefaultAxes();
    boxSet = pasekBledu;
    wSerie[indexSeriiStatycznych].wBledyPunktow.push_back(pasekBledu);
    qDebug()<<"Zakonczenie dodajBladStatyczna";
}

int SerieStatyczne::getIndexSeriiStatycznych() const
{
    return indexSeriiStatycznych;
}

bool SerieStatyczne::inkrementujIndexSeriiStatycznych()
{
    if ( indexSeriiStatycznych == 1)
    {
        return false;
    }
    indexSeriiStatycznych = 1;
    return true;
}

void SerieStatyczne::aktywujSerieRoznic()
{
    seriaRoznic = new QScatterSeries(this);
}

QScatterSeries *SerieStatyczne::getSeriaRoznic() const
{
    return seriaRoznic;
}

void SerieStatyczne::setSeriaRoznic(QScatterSeries *newSeriaRoznic)
{
    seriaRoznic = newSeriaRoznic;
}

void SerieStatyczne::dodajPunktSeriaRoznic(float x, float y)
{
    seriaRoznic->append(x,y);
}

void SerieStatyczne::dodajOsieSeriaRoznic(QValueAxis* osX, QValueAxis* osY)
{
    seriaRoznic->attachAxis(osX);
    seriaRoznic->attachAxis(osY);
}

void SerieStatyczne::usunOstatniZSeriiRoznic()
{
    if (!seriaRoznic|| seriaRoznic->points().isEmpty()) {
        qDebug() << "seriaRoznic jest pusta lub nie istnieje.";
        return;
    }

    // Pobierz wszystkie punkty z serii
    QList<QPointF> punkty = seriaRoznic->points();

    // Usuń ostatni punkt
    punkty.removeLast();

    // Wyczyść serię i zaktualizuj ją
    seriaRoznic->clear();
    seriaRoznic->append(punkty);
}

void SerieStatyczne::zmienOpisyNaAngielski()
{
    int rozmiar = wSerie.size();
    if (seriaRoznic) {
        seriaRoznic->setName(NAZWA_SERIA_ROZNIC_ANG);

        // Pobierz listę przypiętych osi
        auto axes = seriaRoznic->attachedAxes();
        for (QAbstractAxis *axis : axes) {
            // Sprawdź, czy oś jest pionowa
            if (axis->orientation() == Qt::Vertical) {
                axis->setTitleText(OPIS_OS_Y_ROZNICE_ANG);
            }
        }
    }

    if(rozmiar == 1)
    {
        wSerie[INDEX_WYKRES_STAT_ROSNACY].seria->setName(NAZWA_SERIA_OBCIAZANIA_ANG);

    } else if(rozmiar == 2) {

        wSerie[INDEX_WYKRES_STAT_ROSNACY].seria->setName(NAZWA_SERIA_OBCIAZANIA_ANG);
        wSerie[INDEX_WYKRES_STAT_MALEJACY].seria->setName(NAZWA_SERIA_ODCIAZANIA_ANG);
    }
}

void SerieStatyczne::zmienOpisyNaPolski()
{
    int rozmiar = wSerie.size();
    if (seriaRoznic) {
        seriaRoznic->setName(NAZWA_SERIA_ROZNIC);

        // Pobierz listę przypiętych osi
        auto axes = seriaRoznic->attachedAxes();
        for (QAbstractAxis *axis : axes) {
            // Sprawdź, czy oś jest pionowa
            if (axis->orientation() == Qt::Vertical) {
                axis->setTitleText(OPIS_OS_Y_ROZNICE);
            }
        }
    }

    if(rozmiar == 1)
    {
        wSerie[INDEX_WYKRES_STAT_ROSNACY].seria->setName(NAZWA_SERIA_OBCIAZANIA);

    } else if(rozmiar == 2) {

        wSerie[INDEX_WYKRES_STAT_ROSNACY].seria->setName(NAZWA_SERIA_OBCIAZANIA);
        wSerie[INDEX_WYKRES_STAT_MALEJACY].seria->setName(NAZWA_SERIA_ODCIAZANIA);
    }
}

