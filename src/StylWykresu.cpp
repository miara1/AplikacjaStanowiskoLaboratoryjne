#include "../inc/StylWykresu.hh"

StylWykresu::StylWykresu(QObject* parent, QFrame* ramkaEdycjiStylu,
                         QVector<SerieDynamiczne::SerieCheckBoxType>* wektorSerieDynam,
                            QVector<SerieStatyczne::DaneSeriiType>* wektorSerieStat)
    : QObject(parent), ptrRamkaEdycjiStylu{ramkaEdycjiStylu},
    ptrWektorSerieCheckBox{ wektorSerieDynam }, ptrWektorDaneSerii{ wektorSerieStat }
{
    wKolory = kolory.get_wektor_kolorow();
    inicjujPrzyciskiFrame();
}


QPixmap StylWykresu::pokolorujPixmap(const QPixmap &pixmap, const QColor &color)
{
    QPixmap newPixmap(pixmap.size());
    newPixmap.fill(Qt::transparent); // Przezroczyste tło

    QPainter painter(&newPixmap);
    painter.drawPixmap(0, 0, pixmap); // Narysuj oryginalną ikonę
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(newPixmap.rect(), color); // Nałóż kolor
    painter.end();

    return newPixmap;
}

void StylWykresu::UstawStylOsi(QAbstractSeries* seria)
{
    QScatterSeries* seriaScatter = qobject_cast<QScatterSeries*>(seria);
    QLineSeries* seriaLine = qobject_cast<QLineSeries*>(seria);

    if (seriaScatter) {
        qDebug() << "Scatter";
        // Specyficzne style dla ScatterSeries (jeśli potrzeba)
    }

    if (seriaLine) {
        qDebug() << "Line";

        // Definiowanie stylów osi
        QFont axisFont("Segoe UI", 12);      // Czcionka etykiet
        QBrush axisBrush(Qt::white);         // Kolor czcionki tytułu
        QColor labelsColor(Qt::yellow);     // Kolor etykiet
        QPen gridPen(QColor(90, 90, 90, 120)); // Siatka: półprzezroczysty szary

        // Pobranie osi przypisanych do serii
        QList<QAbstractAxis*> attachedAxes = seria->attachedAxes();
        qDebug()<<"Rozmiar listy: " << attachedAxes.size();

        for (auto* axis : attachedAxes) {
            if (auto* valueAxis = qobject_cast<QValueAxis*>(axis)) {
                // Ustawienia specyficzne dla osi wartości (QValueAxis)
                valueAxis->setLabelsColor(labelsColor);         // Ustawienie koloru etykiet
                valueAxis->setLabelsFont(axisFont);            // Ustawienie czcionki etykiet
                valueAxis->setGridLinePen(gridPen);            // Ustawienie stylu siatki
                valueAxis->setTitleFont(axisFont);             // Ustawienie czcionki tytułu
                valueAxis->setTitleBrush(axisBrush);           // Ustawienie koloru tytułu
            }
        }
    }
}


void StylWykresu::ustawStylOsi(QChart* chart, const QColor& kolor, const QFont& font)
{
    if (!chart) {
        return; // Bezpieczne wyjście, jeśli wskaźnik wykresu jest nullptr
    }
    //konfiguracja stylu tytulu
    QFont titleFont("Segoe UI", 18, QFont::Bold); // Czcionka Arial, rozmiar 16, pogrubienie
    chart->setTitleFont(titleFont);
    QBrush titleBrush(Qt::white); // Kolor biały
    chart->setTitleBrush(titleBrush); // Ustawiamy kolor tytułu
    QFont axisFont("Segoe UI", 12); // Czcionka Arial, rozmiar 16, pogrubienie
    QBrush axisBrush(Qt::white); // Kolor biały

    // Konfiguracja poziomych osi (Horizontal Axes)
    for (auto* axis : chart->axes(Qt::Horizontal)) {
        axis->setLabelsColor(kolor);   // Ustaw kolor etykiet
        axis->setLabelsFont(font);     // Ustaw czcionkę etykiet
        axis->setGridLinePen(QPen(QColor(90,90,90,120))); // Opcjonalnie: Kolor siatki
        axis->setTitleFont(axisFont);
        axis->setTitleBrush(axisBrush);
    }

    // Konfiguracja pionowych osi (Vertical Axes)
    for (auto* axis : chart->axes(Qt::Vertical)) {
        axis->setLabelsColor(kolor);   // Ustaw kolor etykiet
        axis->setLabelsFont(font);     // Ustaw czcionkę etykiet
        axis->setGridLinePen(QPen(QColor(90,90,90,120))); // Opcjonalnie: Kolor siatki
        axis->setTitleFont(axisFont);
        axis->setTitleBrush(axisBrush);
    }
}


void StylWykresu::ustawStylTla(QChart* chart, const QColor& kolor)
{
    if (!chart) {
        return; // Bezpieczne wyjście, jeśli wskaźnik wykresu jest nullptr
    }

    // Ustaw tło wykresu
    chart->setBackgroundBrush(QBrush(kolor));

    // Ustaw tło obszaru wykresu
    chart->setPlotAreaBackgroundBrush(QBrush(kolor));
    chart->setPlotAreaBackgroundVisible(true); // Upewnij się, że tło obszaru wykresu jest widoczne
}

void StylWykresu::ustawWlasnyKolorSeriiDynamicznej(QLineSeries* seria, const QColor& kolor)
{
        if (seria) {
            QPen pen = seria->pen(); // Pobierz obecne pióro
            pen.setColor(kolor);          // Zmień tylko kolor
            seria->setPen(pen);      // Zastosuj zmodyfikowane pióro
            qDebug() << "Kolor ustawiony dla QLineSeries:" << kolor;
        }


        QScatterSeries* scatterSeries = qobject_cast<QScatterSeries*>(seria);
        if (scatterSeries) {
            scatterSeries->setColor(kolor); // Zmień kolor punktów
            qDebug() << "Kolor ustawiony dla QScatterSeries:" << kolor;
        }
    }


void StylWykresu::ustawDomyslnyKolorSeriiDynamicznej(SerieDynamiczne::SerieCheckBoxType* serieCheckBox)
{
        if (!serieCheckBox) {
            qDebug() << "Wskaźnik na SerieCheckBox jest nullptr!";
            return;
        }

        if (wKolory.isEmpty()) {
            qDebug() << "Brak kolorów w wektorze!";
            return;
        }

        int index = serieCheckBox->index;
        if (index < 0) {
            qDebug() << "Nieprawidłowy indeks w strukturze SerieCheckBox!";
            return;
        }

        QColor kolor = wKolory[index % wKolory.size()];

        if (serieCheckBox->seria) {
            QPen pen = serieCheckBox->seria->pen();
            pen.setColor(kolor);
            serieCheckBox->seria->setPen(pen);
            qDebug() << "Kolor ustawiony dla QLineSeries:" << kolor;
        } else {    // wSerie[index_serii].seria->attachAxis(ptrChartStatyczna->axisX());
            // wSerie[index_serii].seria->attachAxis(ptrChartStatyczna->axisY());
            qDebug() << "Brak wskaźnika na serię!";
        }

        if (serieCheckBox->checkBox) {
            serieCheckBox->checkBox->aktualizujKolor(kolor);
            qDebug() << "Kolor ustawiony dla CheckBox:" << kolor;
        } else {
            qDebug() << "Brak wskaźnika na CheckBox!";
        }
    }

bool StylWykresu::ustawDomyslnyKolorSeriiStatycznej(QScatterSeries *seria)
{
    if (!ptrWektorDaneSerii) {
        qDebug() << "Wskaźnik ptrWektorDaneSerii jest nullptr!";
        return false;
    }

    if (wKolory.isEmpty()) {
        qDebug() << "Wektor kolorów jest pusty!";
        return false;
    }

    qDebug() << "Ustawiam kolorrrr";

    // Znajdź iterator odpowiadający serii
    auto it = std::find_if(std::begin(*ptrWektorDaneSerii), std::end(*ptrWektorDaneSerii),
                           [seria](const SerieStatyczne::DaneSeriiType& daneSerii) {
                               return daneSerii.seria == seria;
                           });

    if (it != std::end(*ptrWektorDaneSerii)) {
        // Oblicz indeks znalezionego elementu
        int index = std::distance(std::begin(*ptrWektorDaneSerii), it);
        if (index < static_cast<int>(wKolory.size())) {
            seria->setColor(wKolory[index]);
            qDebug() << "Kolor ustawiony dla serii o indeksie:" << index;
            return true;
        }
    }

    qDebug() << "Nie znaleziono odpowiedniej serii!";
    return false;
}




    void StylWykresu::inicjujPrzyciskiFrame()
    {
        if (!ptrRamkaEdycjiStylu) {
            qDebug() << "Nie znaleziono ptrRamkaEdycjiStylu!";
            return;
        }

        // Znajdź przycisk
        QPushButton* btnKolorSeriaDynam = ptrRamkaEdycjiStylu->findChild<QPushButton*>("btnKolorSeriaDynamCz1");

        if ( !btnKolorSeriaDynam ) btnKolorSeriaDynam = ptrRamkaEdycjiStylu->findChild<QPushButton*>("btnKolorSeriaDynamCz2");

        obslugaPrzyciskuZmianyKoloruDynam(btnKolorSeriaDynam);

        // Znajdź pierwszy ComboBox
        QComboBox* comboGruboscSerii = ptrRamkaEdycjiStylu->findChild<QComboBox*>("comboBoxGruboscSeriiCz1");

        if ( !comboGruboscSerii ) comboGruboscSerii = ptrRamkaEdycjiStylu->findChild<QComboBox*>("comboBoxGruboscSeriiCz2");

        obslugaComboGruboscDynam(comboGruboscSerii);

        // Znajdź drugi ComboBox
        QComboBox* comboStyl = ptrRamkaEdycjiStylu->findChild<QComboBox*>("comboBoxStyl");

        if ( !comboStyl ) comboStyl = ptrRamkaEdycjiStylu->findChild<QComboBox*>("comboBoxStylCz2");

        obslugaComboStylLiniiDynam(comboStyl);

    }






    void StylWykresu::obslugaPrzyciskuZmianyKoloruDynam(QPushButton* btnKolorSeriaDynam)
    {
        if (btnKolorSeriaDynam)
        {
            connect(btnKolorSeriaDynam, &QPushButton::clicked, this, [this, btnKolorSeriaDynam]()
            {
                for( SerieDynamiczne::SerieCheckBoxType& struktura : *ptrWektorSerieCheckBox )
                {
                    if( struktura.czyPogrubiona )
                    {
                        QPen pen = struktura.seria->pen();
                        QColor wybranyKolor = QColorDialog::getColor(pen.color(), ptrRamkaEdycjiStylu, tr("Wybierz kolor"));
                        if(!wybranyKolor.isValid()) return;
                        pen.setColor(wybranyKolor);
                        struktura.seria->setPen(pen);

                        struktura.checkBox->aktualizujKolor(wybranyKolor);

                        btnKolorSeriaDynam->setStyleSheet(QString("background-color: %1;").arg(wybranyKolor.name()));
                    }
                }
                qDebug() << "Przycisk Kolor Serii został kliknięty!";
            });
        } else {
            qDebug() << "Nie znaleziono btnKolorSeriaDynamCz1!";
        }
    }





    void StylWykresu::obslugaComboGruboscDynam(QComboBox* comboGruboscSerii)
    {
        if (comboGruboscSerii)
        {
            connect(comboGruboscSerii, &QComboBox::currentIndexChanged, this, [this,comboGruboscSerii](int index) {

                if (!ptrWektorSerieCheckBox) {
                    qDebug() << "Wskaźnik na wektor SerieCheckBox jest nullptr!";
                    return;
                }

                float nowaGrubosc = comboGruboscSerii->currentText().toFloat();
                //auto* aktualnaStruktura = nullptr;

                for( SerieDynamiczne::SerieCheckBoxType& struktura : *ptrWektorSerieCheckBox )
                {
                    if( struktura.czyPogrubiona )
                    {
                        struktura.grubosc = nowaGrubosc;

                        QPen pen = struktura.seria->pen();

                        pen.setWidthF(struktura.grubosc + 2.0);
                        struktura.seria->setPen(pen);
                        qDebug()<<"Znalazlem i ustawilem grubosc na: " << struktura.grubosc;
                        break;
                    }
                }

                qDebug() << "Wybrano nową grubość serii, indeks:" << index;
            });
        } else {
            qDebug() << "Nie znaleziono comboBoxGruboscSeriiCz1!";
        }
    }



    void StylWykresu::obslugaComboStylLiniiDynam(QComboBox *comboStyl)
    {
        if (comboStyl) {
            connect(comboStyl, &QComboBox::currentIndexChanged, this, [this](int index) {

                QLineSeries* seria;

                for( SerieDynamiczne::SerieCheckBoxType& struktura : *ptrWektorSerieCheckBox )
                {
                    if( struktura.czyPogrubiona )
                    {
                        seria = struktura.seria;
                    }
                }

                QPen pen = seria->pen();
                switch ( index )
                {
                case INDEX_LINIA_CIAGLA:


                    pen.setStyle(Qt::SolidLine);
                    seria->setPen(pen);
                    break;

                case INDEX_LINIA_PRZERYWANA:

                    pen.setStyle(Qt::DashLine);
                    seria->setPen(pen);
                    break;

                case INDEX_LINIA_KROPKOWANA:

                    pen.setStyle(Qt::DotLine);
                    seria->setPen(pen);
                    break;

                case INDEX_LINIA_KRESKA_KROPKA:

                    pen.setStyle(Qt::DashDotLine);
                    seria->setPen(pen);
                    break;

                case INDEX_LINIA_KRESKA_PRODWOJNA_KROPKA:

                    pen.setStyle(Qt::DashDotDotLine);
                    seria->setPen(pen);
                    break;

                default:

                    qDebug()<<"Nie wybrano stylu linii lub brak wybranego stylu";
                    break;
                }

                qDebug() << "Wybrano nowy styl linii, indeks:" << index;
            });
        } else {
            qDebug() << "Nie znaleziono comboBoxStyl!";
        }
    }






