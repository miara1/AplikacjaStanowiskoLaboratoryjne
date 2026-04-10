#include "../inc/danesensorow.hh"

DaneSensorow::DaneSensorow(QObject *parent)
    : QObject{parent}, S1(0), S2(0), S3(0), S4(0), S5(0), S6(0)
{
}

void DaneSensorow::czytajDaneRamkiStatycznej(const QByteArray &ramka)
{
    //qDebug()<<"Czytaj dane ramki: " << ramka;
    // Sprawdzenie, czy ramka jest wystarczająco długa, aby zawierać nagłówek, dane i CRC
    if (ramka.size() < 12) {
        qDebug() << "Ramka jest za krótka!";
        return;
    }

    // Sprawdzenie nagłówka
    if (ramka.at(0) != 'P' || ramka.at(2) != 'S') {
        qDebug() << "Nieprawidłowy format ramki! Brak 'P' lub 'S'";
        return;
    }

    // Podział ramki na części oddzielone spacjami
    QList<QByteArray> parts = ramka.split(' ');

    // Sprawdzenie, czy format jest poprawny
    if (parts.size() < 5) {  // Zakładamy: "P", "S", "C5", "<wartosc>", "<CRC>\r\n"
        qDebug() << "Nieprawidłowy format ramki! Niewystarczająca liczba elementów.";
        return;
    }

    // Sprawdzenie identyfikatora czujnika
    if (parts[2] == "C5")
    {
        // Pobieramy wartość
        bool ok;
        int wartosc = parts[3].toInt(&ok);

        if (!ok || wartosc < 0 || wartosc > 4095) {
            qDebug() << "Błąd: Wartość poza zakresem lub niepoprawna liczba!";
            return;
        }

        // Wyliczanie CRC z danych ramki (wszystkie części oprócz CRC i \r\n)
        QByteArray dataForCRC = ramka.left(ramka.lastIndexOf(' '));
        quint16 crc_calculated = obliczCRC16(dataForCRC);

        // Pobranie i czyszczenie crcText
        QByteArray crcText = parts[4];
        crcText.replace("\r", ""); // Usuń znak powrotu karetki
        crcText.replace("\n", ""); // Usuń znak nowej linii

        int crc_received = crcText.toInt(&ok, 10); // Konwersja do liczby szesnastkowej

        if (!ok) {
            qDebug() << "Błąd: Nie udało się przekonwertować crcText na liczbę!" << crcText;
            return;
        }

        // Porównanie CRC
        if (crc_calculated == crc_received) {
            S5 = wartosc;
            //qDebug() << "Odczytana wartość dla S5:" << S5 << " (CRC zgodne)";
        } else {
            qDebug() << "Błąd CRC! Odebrano:" << crc_received << ", Obliczono:" << crc_calculated;
        }
    } else if (parts[2] == "C6") {
        // Pobieramy wartość
        bool ok;
        int wartosc = parts[3].toInt(&ok);

        if (!ok || wartosc < 0 || wartosc > 4095) {
            qDebug() << "Błąd: Wartość poza zakresem lub niepoprawna liczba!";
            return;
        }

        // Wyliczanie CRC z danych ramki (wszystkie części oprócz CRC i \r\n)
        QByteArray dataForCRC = ramka.left(ramka.lastIndexOf(' '));
        quint16 crc_calculated = obliczCRC16(dataForCRC);

        // Pobranie i czyszczenie crcText
        QByteArray crcText = parts[4];
        crcText.replace("\r", ""); // Usuń znak powrotu karetki
        crcText.replace("\n", ""); // Usuń znak nowej linii

        int crc_received = crcText.toInt(&ok, 10); // Konwersja do liczby szesnastkowej

        if (!ok) {
            qDebug() << "Błąd: Nie udało się przekonwertować crcText na liczbę!" << crcText;
            return;
        }

        // Porównanie CRC
        if (crc_calculated == crc_received) {
            S6 = wartosc;//int C1 = parts[3].toInt(&ok);
            //qDebug() << "Odczytana wartość dla S6:" << S6 << " (CRC zgodne)";
        } else {
            qDebug() << "Błąd CRC! Odebrano:" << crc_received << ", Obliczono:" << crc_calculated;
        }
    }
}

void DaneSensorow::czytajDaneRamkiMatrycy(const QByteArray &ramka)
{
    //qDebug()<<"Czytaj dane ramki: " << ramka;
    // Sprawdzenie, czy ramka jest wystarczająco długa, aby zawierać nagłówek, dane i CRC
    if (ramka.size() < 5) {
        qDebug() << "Ramka jest za krótka!";
        return;
    }

    // Sprawdzenie nagłówka
    if (ramka.at(0) != 'P' || ramka.at(2) != 'M') {
        qDebug() << "Nieprawidłowy format ramki! Brak 'P' lub 'M'";
        return;
    }

    // Podział ramki na części oddzielone spacjami
    QList<QByteArray> parts = ramka.split(' ');

    // Sprawdzenie, czy format jest poprawny
    if (parts.size() < 11) {  // Zakładamy: "P", "M", ...,  "<wartosc>", "<CRC>\r\n"
        qDebug() << "Nieprawidłowy format ramki! Niewystarczająca liczba elementów.";
        return;
    }

    // Pobieramy wartości
    bool ok;
    int C1 = parts[3].toInt(&ok);
    int C2 = parts[5].toInt(&ok);
    int C3 = parts[7].toInt(&ok);
    int C4 = parts[9].toInt(&ok);

    if (!ok) { return; qDebug()<< "Błąd wczytywania ramki matrycy!"; }

    // Wyliczanie CRC z danych ramki (wszystkie części oprócz CRC i \r\n)
    QByteArray dataForCRC = ramka.left(ramka.lastIndexOf(' '));
    quint16 crc_calculated = obliczCRC16(dataForCRC);

    // Pobranie i czyszczenie crcText
    QByteArray crcText = parts[10];
    crcText.replace("\r", ""); // Usuń znak powrotu karetki
    crcText.replace("\n", ""); // Usuń znak nowej linii

    int crc_received = crcText.toInt(&ok, 10); // Konwersja do liczby dziesietnej

    if (!ok) {
        qDebug() << "Błąd: Nie udało się przekonwertować crcText na liczbę!" << crcText;
        return;
    }

    // Porównanie CRC
    if (crc_calculated == crc_received) {
        //Wczytaj nazwy
        S1 = C1; S2 = C2; S3 = C3; S4 = C4;
        //qDebug()<<"C1: "<<C1<<" C2: "<<C2<<"C3: "<<C3<<"C4: "<<C4;
        emit aktualizuj_S1_S4(S1, S2, S3, S4);
    } else {
        qDebug() << "Błąd CRC! Odebrano:" << crc_received << ", Obliczono:" << crc_calculated;
    }
}


void DaneSensorow::czytaj_dane_ramki(QByteArray ramka)
{
    //qDebug()<<"Czytam cala ramke ;)";

        // Znajdź pozycję końca danych (przed "\r\n")
        int index = ramka.indexOf("\r\n");
        if (index == -1) {
            qDebug() << "Niekompletna ramka!";
            return;
        }

        // Usuń "\r\n" na końcu
        ramka = ramka.left(index);

        // Rozbij dane na fragmenty według spacji
        QList<QByteArray> fragmenty = ramka.split(' ');

        /*
        // Sprawdź, czy mamy wystarczającą liczbę elementów (S1-S6 i CRC)
        if (fragmenty.size() < 14) { // 6 czujników po 2 elementy (np. "S1 4") + CRC
            qDebug() << "Niepoprawny format ramki!" << ramka;
            //return;
        }
        */

        // Parsowanie wartości czujników
        S1 = fragmenty[1].toInt();
        S2 = fragmenty[3].toInt();
        S3 = fragmenty[5].toInt();
        S4 = fragmenty[7].toInt();
        S5 = fragmenty[9].toInt();
        S6 = fragmenty[11].toInt();

        // Parsowanie sumy kontrolnej CRC16
        crc = fragmenty[12].toInt();

        // Debugowanie wyników
        //qDebug() << "S1:" << S1 << "S2:" << S2 << "S3:" << S3;
        //qDebug() << "S4:" << S4 << "S5:" << S5 << "S6:" << S6;
        //qDebug() << "CRC:" << crc;

        // CRC16
        QByteArray daneBezCRC = ramka.left(ramka.lastIndexOf(' ')); // Dane bez sumy kontrolnej
        quint16 sumaKontrolnaObliczona = obliczCRC16(daneBezCRC);

        if (crc == sumaKontrolnaObliczona) {
            qDebug() << "Suma kontrolna jest prawidłowa!";
            emit aktualizuj_S5(S5);
        } else {
            qDebug() << "Błąd sumy kontrolnej! Podana:" << crc << "Obliczona:" << sumaKontrolnaObliczona;
        }
    }

quint16 DaneSensorow::obliczCRC16(const QByteArray &data)
{
    quint16 crc = 0xFFFF;  // Inicjalizacja CRC
    for (char byte : data) {
        crc ^= (quint8)byte << 8;  // XOR najstarszego bajtu
        for (int i = 0; i < 8; i++) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ 0x1021;  // Poly = 0x1021
            } else {
                crc = crc << 1;
            }
        }
    }
    return crc & 0xFFFF;  // Zwracamy 16-bitowy wynik
}

void DaneSensorow::czytajDaneRamkiDynamicznejT(const QByteArray &ramka)
{
    // Sprawdzenie minimalnej długości ramki (nagłówek + T + czas + CRC)
    if (ramka.size() < 10) { // Minimalna ramka: P D C5 T czas CRC\r\n
        qDebug() << "Ramka jest za krótka!";
        return;
    }

    // Sprawdzenie nagłówka
    if (ramka.mid(0, 2) != "P ") {
        qDebug() << "Nieprawidłowy nagłówek ramki!";
        return;
    }

    // Odczytanie identyfikatora czujnika
    QString idCzujnika = ramka.mid(4, 2); // np. "C5" lub "C6"
    if (idCzujnika != "C5" && idCzujnika != "C6") {
        qDebug() << "Nieprawidłowy identyfikator czujnika!";
        return;
    }
    qDebug() << "Identyfikator czujnika:" << idCzujnika;

    // Znalezienie sekcji "T [czasPomiaru]"
    int indexT = ramka.indexOf(" T ");
    if (indexT == -1) {
        qDebug() << "Nie znaleziono sekcji T!";
        return;
    }

    // Odczytanie czasu pomiaru
    int indexCzasu = indexT + 3;
    int endCzasu = ramka.indexOf(' ', indexCzasu); // Koniec czasu pomiaru
    if (endCzasu == -1) {
        qDebug() << "Nieprawidłowy format czasu pomiaru!";
        return;
    }

    bool ok;
    uint16_t czasPomiaru = ramka.mid(indexCzasu, endCzasu - indexCzasu).toUInt(&ok);
    if (!ok) {
        qDebug() << "Błąd parsowania czasu pomiaru!";
        return;
    }
    qDebug() << "Czas pomiaru:" << czasPomiaru;

    // Odczytanie danych pomiarowych
    int indexPoczatkuDanych = endCzasu + 1;
    int indexCRC = ramka.lastIndexOf(' '); // CRC zaczyna się od ostatniego miejsca przed \r\n
    if (indexCRC == -1 || indexCRC <= indexPoczatkuDanych) {
        qDebug() << "Błąd: brak danych pomiarowych lub CRC!";
        return;
    }

    // Wyciągnięcie danych pomiarowych
    QByteArray danePomiaroweBytes = ramka.mid(indexPoczatkuDanych, indexCRC - indexPoczatkuDanych);
    QList<int> danePomiarowe;
    for (const QByteArray &num : danePomiaroweBytes.split(' ')) {
        danePomiarowe.append(num.toInt());
    }
    //qDebug() << "Dane pomiarowe:" << danePomiarowe;

    // Odczytanie CRC
    QByteArray crcBytes = ramka.mid(indexCRC + 1, ramka.indexOf("\r\n") - indexCRC - 1);
    qDebug()<<"crcBytes" << crcBytes;
    uint16_t crcOdebrany = crcBytes.toUInt(&ok, 10);
    if (!ok) {
        qDebug() << "Błąd parsowania CRC!";
        return;
    }
    qDebug() << "CRC odebrany:" << QString::number(crcOdebrany, 10).toUpper();

    // Obliczenie CRC dla danych
    QByteArray daneBezCRC = ramka.left(indexCRC);
    //qDebug()<<"Dane bez CRC: " << daneBezCRC;
    uint16_t crcObliczony = obliczCRC16(daneBezCRC);
    if (crcOdebrany != crcObliczony) {
        qDebug() << "Błąd sumy kontrolnej! Podana:" << crcOdebrany << "Obliczona:" << crcObliczony;
        return;
    }

    qDebug() << "Suma kontrolna poprawna!";

    // Emit sygnału z danymi
    emit wyswietl_pomiar_dynamiczny(danePomiarowe, czasPomiaru/4);
}

void DaneSensorow::czytajDaneRamkiDynamicznejX(const QByteArray &ramka)
{
    qDebug()<<"czytam czytam czytam..";
}
