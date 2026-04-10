#include "../inc/zapiszotworz.hh"

ZapiszOtworz::ZapiszOtworz(QObject *parent)
    : QObject{parent}
{
    //qDebug()<<"Doszedlem do zapisz otworz";
}

void ZapiszOtworz::zapiszJako(const QVector<Dynam>& wSerieDynamCz1, const QVector<Dynam>& wSerieDynamCz2,
                              const QVector<Stat>& wSerieStatCz1, const QVector<Stat>& wSerieStatCz2)
{
    // Otwórz okno dialogowe do wyboru pliku
    QString fileName = QFileDialog::getSaveFileName(nullptr, tr("Zapisz jako"), "",
                                                    tr(".dat (*.dat);;Wszystkie pliki (*)"));

    // Sprawdź, czy użytkownik wybrał plik
    if (fileName.isEmpty()) {
        return;  // Użytkownik anulował
    }

    // Jeśli użytkownik nie podał rozszerzenia .txt, dodaj je automatycznie
    if (!fileName.endsWith(".dat", Qt::CaseInsensitive)) {
        fileName += ".dat";
    }

    // Przypisz ścieżkę do pliku do zmiennej currentFilePath
    currentFilePath = fileName;

    // Wywołaj funkcję zapisu
    zapisz_do_pliku(wSerieDynamCz1, wSerieDynamCz2, wSerieStatCz1, wSerieStatCz2);
}



void ZapiszOtworz::zapisz_do_pliku(const QVector<Dynam>& wSerieDynamCz1,const QVector<Dynam>& wSerieDynamCz2,
                                   const QVector<Stat>& wSerieStatCz1,const QVector<Stat>& wSerieStatCz2)
{
    qDebug()<<"Zapisz";
    if (currentFilePath.isEmpty()) {
        QMessageBox::warning(nullptr, tr("Błąd"), tr("Nie wybrano pliku do zapisu."));
        return;
    }

    QFile file(currentFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, tr("Błąd"), tr("Nie można otworzyć pliku do zapisu"));
        return;
    }


    //roznice.resize(rozmiar);
    qDebug()<<"Mam wektor roznic zainicjowany";
    QTextStream out(&file);
    int iloscSerii = 0;
    QVector<int> roznice;
    // Zapisywanie punktów z serii QScatterSeries
    // Czujnik CP-150-NS Obciążąnie
    if (!wSerieStatCz1.isEmpty()) {

        qDebug()<<"Przed forem";
        out << tr("# Zapisywanie serii statycznych dla czujnika CP-150-NS\n");
        out << tr("# \tFaza obciążania\n# \tX\tY\tmin\tmax\tśrednia arytmetyczna\tOdchylenie średniokwadratowe\n");
        for (const QPointF& point : wSerieStatCz1[INDEX_WYKRES_STAT_ROSNACY].seria->points())
        {
            out << " \t" << point.x() << "\t" << point.y() << "\t";  // Zapisz współrzędne punktów w formacie tekstowym
            roznice.push_back(point.y());
            out << wSerieStatCz1[INDEX_WYKRES_STAT_ROSNACY].wartosciInformacjeOPunktach[iloscSerii][INDEX_MIN_PKT_STAT] << "\t";
            out << wSerieStatCz1[INDEX_WYKRES_STAT_ROSNACY].wartosciInformacjeOPunktach[iloscSerii][INDEX_MAX_PKT_STAT] << "\t";
            out << point.y()<<"\t\t\t";
            out << wSerieStatCz1[INDEX_WYKRES_STAT_ROSNACY].wartosciInformacjeOPunktach[iloscSerii][INDEX_ODCHYLENIE_PKT_STAT] << "\n\n";
            iloscSerii++;
            qDebug()<<"koniec for nowa wartosc: " << iloscSerii;
        }
        qDebug()<<"Obciążanie mam";
        int i = 0;

        // Czyjnik CP-150-NS odciążanie
        if( wSerieStatCz1.size() > 1 )
        {
            qDebug()<<"If od odciążania";
            out << tr("# \tFaza odciążania\n# \tX\tY\tmin\tmax\tśrednia arytmetyczna\tOdchylenie średniokwadratowe\tRóżnica pomiarów obciążania i odciążania\n");

            for (const QPointF& point : wSerieStatCz1[INDEX_WYKRES_STAT_MALEJACY].seria->points())
            {
                qDebug()<<"W petli for odciazanie";
                out << " \t" << point.x() << "\t" << point.y() << "\t";  // Zapisz współrzędne punktów w formacie tekstowym
                out << wSerieStatCz1[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_MIN_PKT_STAT] << "\t";
                qDebug()<<"Pierwszy mam";
                out << wSerieStatCz1[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_MAX_PKT_STAT] << "\t";
                qDebug()<<"Drugi";
                out << point.y()<<"\t\t\t";
                qDebug()<<"Trzeci";
                out << wSerieStatCz1[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_ODCHYLENIE_PKT_STAT] << "\t\t\t\t";
                //qDebug()<<"Wsartosci punktu roznicy: " << wSerieStatCz1[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_ROZNICA_STAT];
                //out << wSerieStatCz1[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_ROZNICA_STAT] <<"\n\n";
                qDebug() << "czwarty..";
                qDebug() << "Roznice: " << roznice[iloscSerii-(i+1)];
                qDebug()<<"ahah";
                out << point.y() - roznice[iloscSerii - (i+1)] << "\n\n";
                i++;
            }
        }
    } else {
        QMessageBox::information(nullptr, tr("Informacja"), tr("Seria punktów statycznych dla czujnika CP-150-NS jest pusta lub null"));
        out << tr("\n# Brak serii statycznych do zapisania dla czujnika CP-150-NS\n\n");
    }

    // Czujnik CP-154-NS Obciążąnie

    roznice.clear();
    roznice.shrink_to_fit();
        iloscSerii = 0;
    if (!wSerieStatCz2.isEmpty()) {
        out << tr("# Zapisywanie serii statycznych dla czujnika CP-154-NS\n");
        out << tr("#\tFaza obciążania\n# \tX\tY\tmin\tmax\tśrednia arytmetyczna\tOdchylenie średniokwadratowe\n");
        for (const QPointF& point : wSerieStatCz2[INDEX_WYKRES_STAT_ROSNACY].seria->points())
        {

            out << " \t" << point.x() << "\t" << point.y() << "\t";  // Zapisz współrzędne punktów w formacie tekstowym
            roznice.push_back(point.y());
            out << wSerieStatCz2[INDEX_WYKRES_STAT_ROSNACY].wartosciInformacjeOPunktach[iloscSerii][INDEX_MIN_PKT_STAT] << "\t";
            out << wSerieStatCz2[INDEX_WYKRES_STAT_ROSNACY].wartosciInformacjeOPunktach[iloscSerii][INDEX_MAX_PKT_STAT] << "\t";
            out << point.y()<<"\t\t\t";
            out << wSerieStatCz2[INDEX_WYKRES_STAT_ROSNACY].wartosciInformacjeOPunktach[iloscSerii][INDEX_ODCHYLENIE_PKT_STAT] << "\n\n";
            iloscSerii++;
        }
        int i = 0;
        // Czujnik CP-154-NS odciążanie
        if(wSerieStatCz2[INDEX_WYKRES_STAT_MALEJACY].seria->points().count())
        {
            out << tr("#\tFaza odciążania\n# \tX\tY\tmin\tmax\tśrednia arytmetyczna\tOdchylenie średniokwadratowe\tRóżnica pomiarów obciążania i odciążania\n");
        }

        for (const QPointF& point : wSerieStatCz2[INDEX_WYKRES_STAT_MALEJACY].seria->points())
        {

            out << " \t" << point.x() << "\t" << point.y() << "\t";  // Zapisz współrzędne punktów w formacie tekstowym
            out << wSerieStatCz2[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_MIN_PKT_STAT] << "\t";
            out << wSerieStatCz2[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_MAX_PKT_STAT] << "\t";
            out << point.y()<<"\t\t\t";
            out << wSerieStatCz2[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_ODCHYLENIE_PKT_STAT] << "\t\t\t\t";
            qDebug()<<"Wsartosci punktu roznicy: " << wSerieStatCz2[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_ROZNICA_STAT];
            // out << wSerieStatCz2[INDEX_WYKRES_STAT_MALEJACY].wartosciInformacjeOPunktach[i][INDEX_ROZNICA_STAT] <<"\n\n";
            out << point.y() - roznice[iloscSerii - (i+1)] << "\n\n";
            i++;
        }
    } else {
        QMessageBox::information(nullptr, tr("Błąd"), tr("Seria punktów statycznych dla czujnika CP-154-NS jest pusta lub null"));
        out << tr("\n# Brak serii statycznych do zapisania dla czujnika CP-154-NS\n\n");
    }

    // Zapisywanie punktów z serii dynamicznych (QLineSeries)
    if (!wSerieDynamCz1.isEmpty()) {
        out << tr("\n# Zapisywanie serii dynamicznych dla czujnika CP-150\n");
        for (int i = 0; i < wSerieDynamCz1.size(); ++i) {
            QLineSeries* seriaDynamiczna = wSerieDynamCz1[i].seria;
            if (seriaDynamiczna != nullptr) {
                out << "# "<< seriaDynamiczna->name() << ":\n";
                out <<"#\tt\tY\n";
                for (const QPointF& point : seriaDynamiczna->points()) {
                    // float czasObliczony = static_cast<float>(point.x()-50.0f) / 500.0f;
                    float czasObliczony = std::round(point.x() * 1000.0f) / 1000.0f;
                    //czasObliczony = std::round((czasObliczony*10.0f)/10.0f);
                    out << " \t" << czasObliczony << "\t" << point.y() << "\n";  // Zapisz współrzędne punktów dla serii dynamicznych
                }
                out << "\n";  // Dodaj odstęp pomiędzy seriami
            } else {
                out << "# " << seriaDynamiczna->name() << tr(" jest pusta lub null.\n");
            }
        }
    } else {
        out << tr("\n# Brak serii dynamicznych do zapisania dla czujnika CP-150-NS\n");
    }

    if (!wSerieDynamCz2.isEmpty()) {
        out << tr("\n# Zapisywanie serii dynamicznych dla czujnika CP-154-NS\n");
        for (int i = 0; i < wSerieDynamCz2.size(); ++i) {
            QLineSeries* seriaDynamiczna = wSerieDynamCz2[i].seria;
            if (seriaDynamiczna != nullptr) {
                out << "# " << seriaDynamiczna->name() << ":\n";
                out <<"#\tt\tY\n";
                for (const QPointF& point : seriaDynamiczna->points()) {
                    // float czasObliczony = static_cast<float>(point.x()-50.0f) / 500.0f;
                    float czasObliczony = std::round(point.x() * 1000.0f) / 1000.0f;

                    //czasObliczony = std::round((czasObliczony*10.0f)/10.0f);
                    qDebug()<<"Czas obliczony: " << czasObliczony;
                    out << " \t" << czasObliczony << "\t" << point.y() << "\n";  // Zapisz współrzędne punktów dla serii dynamicznych
                }
                out << "\n";  // Dodaj odstęp pomiędzy seriami
            } else {
                out << "# " << seriaDynamiczna->name() << tr(" jest pusta lub null.\n");
            }
        }
    } else {
        out << tr("\n# Brak serii dynamicznych do zapisania dla czujnika CP-154-NS\n");
    }

    // Zamknij plik po zapisaniu
    file.close();
    QMessageBox::information(nullptr, tr("Zapisano"), tr("Dane zostały zapisane pomyślnie"));
}



void ZapiszOtworz::zapisz(const QVector<Dynam>& wSerieDynamCz1, const QVector<Dynam>& wSerieDynamCz2,
                          const QVector<Stat>& wSerieStatCz1,const QVector<Stat>& wSerieStatCz2)
{
    if (currentFilePath.isEmpty()) {
        // Jeśli nie wybrano wcześniej pliku, wywołaj "Zapisz jako"
        zapiszJako(wSerieDynamCz1, wSerieDynamCz2, wSerieStatCz1, wSerieStatCz2);
    } else {
        // Zapisz do pliku, który został wcześniej wybrany
        zapisz_do_pliku(wSerieDynamCz1, wSerieDynamCz2, wSerieStatCz1, wSerieStatCz2);
    }
}



void ZapiszOtworz::otworz(QScatterSeries* series, QVector<QLineSeries*> &serieDynamiczne) {
    qDebug()<<"Kliknięto otwórz";
    // // Otwórz okno dialogowe do wyboru pliku
    // QString fileName = QFileDialog::getOpenFileName(nullptr, tr("Otwórz Plik"), "", tr("Rozszerzenie programu (*.mojeRoz);;Wszystkie pliki (*)"));

    // // Sprawdź, czy użytkownik wybrał plik
    // if (fileName.isEmpty()) {
    //     return;  // Użytkownik anulował
    // }

    // QFile file(fileName);
    // if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    //     QMessageBox::warning(nullptr, tr("Błąd"), tr("Nie można otworzyć pliku"));
    //     return;
    // }

    // QTextStream in(&file);
    // QString line;


    // qDebug()<<"SerieDynamiczne: "<<serieDynamiczne.size();

    // series->clear();  // Wyczyść istniejące punkty w serii statycznej
    // serieDynamiczne.clear();  // Wyczyść istniejące serie dynamiczne

    // QLineSeries* currentDynamicSeries = nullptr;

    // while (!in.atEnd()) {
    //     line = in.readLine();

    //     // Rozpoznawanie linii i przypisanie danych do odpowiednich serii
    //     if (line.startsWith("# Zapisywanie punktów QScatterSeries")) {
    //         // Wczytywanie punktów z QScatterSeries
    //         while (!in.atEnd()) {
    //             line = in.readLine();
    //             if (line.startsWith("#")) break;  // Przejście do innej sekcji
    //             QStringList values = line.split(" ");
    //             if (values.size() == 2) {
    //                 QPointF punkt(values[0].toDouble(), values[1].toDouble());
    //                 series->append(punkt);
    //             }
    //         }
    //     } else if (line.startsWith("# Zapisywanie serii dynamicznych")) {
    //         // Wczytywanie serii dynamicznych
    //         while (!in.atEnd()) {
    //             line = in.readLine();
    //             if (line.startsWith("Seria dynamiczna")) {
    //                 currentDynamicSeries = new QLineSeries();
    //                 serieDynamiczne.append(currentDynamicSeries);
    //             } else if (currentDynamicSeries && !line.isEmpty()) {
    //                 QStringList values = line.split(" ");
    //                 if (values.size() == 2) {
    //                     QPointF punkt(values[0].toDouble(), values[1].toDouble());
    //                     currentDynamicSeries->append(punkt);
    //                 }
    //             }
    //         }
    //     }
    // }

    // file.close();
    // QMessageBox::information(nullptr, tr("Otworzono"), tr("Plik został wczytany pomyślnie"));
}


