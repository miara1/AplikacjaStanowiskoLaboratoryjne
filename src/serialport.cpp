#include "../inc/serialport.hh"

Serialport::Serialport(QObject *parent)
    : QObject{parent}
    , portSz(new QSerialPort(this))
{
    // Wyszukujemy port na podstawie ProductId
    QString foundPortName;
    nazwaPortu = foundPortName;
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        if (info.productIdentifier() == 14155) { // Szukamy urządzenia z ProductId = 14155
            foundPortName = info.portName();
            qDebug() << "Znaleziono port z ProductId 14155: " << foundPortName;
            break;
        }
    }

    if (foundPortName.isEmpty()) {
        QMessageBox::information(nullptr, tr("Informacja"),
                                 tr("Nie znaleziono urządzenia z ProductId 14155. Sprawdź połączenie."));
        qDebug() << "Nie znaleziono urządzenia z ProductId 14155.";
        return;
    }
    portSz->setPortName(foundPortName);
    portSz->setBaudRate(QSerialPort::Baud115200);
    portSz->setDataBits(QSerialPort::Data8);
    portSz->setParity(QSerialPort::NoParity);
    portSz->setStopBits(QSerialPort::OneStop);

    // Próbujemy otworzyć domyślny port przy starcie aplikacji
    if (portSz->open(QIODevice::ReadWrite)) {
        qDebug() << "Automatycznie połączono z portem " << foundPortName;
        connect(portSz, &QSerialPort::readyRead, this, &Serialport::czytaj_dane);
    } else {
        QMessageBox::information(nullptr, tr("Informacja"), tr("Nie udało się automatycznie połączyć ze stanowiskiem. \
                                                         Spróbuj wybrać inny port w zakładce ,,Połączenie''"));
        qDebug() << "Nie można automatycznie połączyć z portem " << foundPortName << ": " << portSz->errorString();
    }

    emitujSprawdzStanPolaczenia();
}

Serialport::~Serialport()
{
    portSz->close();
    delete portSz;
}

void Serialport::dodajPortyMenubar(QMenu *serialMenu)
{
    // Czyścimy istniejące akcje, aby uniknąć duplikatów
    serialMenu->clear();

    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        // Tworzenie dynamicznej akcji dla każdego portu
        if(info.portName().startsWith("ttyS")) continue;
        QAction *portAction = new QAction(info.portName(), this);

        // Dodawanie akcji do menu
        serialMenu->addAction(portAction);

        // Powiązujemy akcję z funkcją do obsługi kliknięcia
        connect(portAction, &QAction::triggered, this, [=]() {
            portSz->close();
            qDebug() << "Wybrano port:" << info.portName();
            portSz->setPortName(info.portName());

            if (portSz->open(QIODevice::ReadWrite)) {

                connect(portSz, &QSerialPort::readyRead, this, &Serialport::czytaj_dane);
                qDebug() << "Polaczono z portem " << info.portName();

            } else {
                qDebug() << "Nie można otworzyć portu!" << portSz->errorString();

            }
            emit sprawdzStanPolaczenia();
        });
    }
}

void Serialport::czytaj_dane()
{
    QByteArray data = portSz->readAll(); // Odczytaj wszystkie dostępne dane z portu
    qDebug() << "Odebrane dane:" << data;

    // Dodaj nowe dane do bufora
    ramka += data;

    // Przetwarzaj dane w pętli, jeśli zawierają pełne ramki zakończone "\r\n"
    while (ramka.contains("\r\n")) {
        // Znajdź koniec pierwszej pełnej ramki
        int endIndex = ramka.indexOf("\r\n");

        // Pobierz pełną ramkę (do "\r\n")
        QByteArray pelnaRamka = ramka.left(endIndex + 2); // Obejmuje "\r\n"

        // Usuń przetworzoną ramkę z bufora
        ramka.remove(0, endIndex + 2);

        // Przetwórz pełną ramkę
        pelnaRamka = sprawdz_koniec_linii(pelnaRamka); // Możesz wywołać tę funkcję, ale nie jest konieczna
        //qDebug() << "Pełna ramka do przetwarzania:" << pelnaRamka;

        // Sprawdź typ ramki
        if (pelnaRamka.size() > 2) {
            char type = pelnaRamka.at(2);  // 'S' lub 'D'
            QString identifier = pelnaRamka.mid(4, 2);  // "C5" lub "C6"

            if (identifier == "C5" || identifier == "C6")
            {
                if (type == 'S')
                {
                    emit odebranoPelnaRamkeStatyczna(pelnaRamka);

                } else if (type == 'D') {

                    if (pelnaRamka.size() > 6)
                    {
                        char param = pelnaRamka.at(7);  // 'T' lub 'X'

                        if (param == 'T' || param == 'X')
                        {
                            emit odebranoPelnaRamkeDynamicznaT(pelnaRamka);

                        }
                    }
                }
            } else if( type == 'M' ) {

                emit odebranoPelnaRamkaMatryca(pelnaRamka);
            }
        }
    }
}


QByteArray Serialport::dodajCRC(QByteArray ramkaUrzadzenia)
{
    quint16 crc = 0xFFFF;  // Inicjalizacja CRC dla CRC-16-CCITT-FALSE
    for (const auto& byte : ramkaUrzadzenia)
    {
        crc ^= static_cast<quint8>(byte) << 8;
        for (int i = 0; i < 8; i++)
        {
            crc = (crc & 0x8000) ? (crc << 1) ^ 0x1021 : (crc << 1);
        }
    }

    QByteArray crcStr = QByteArray::number(crc, 16).rightJustified(4, '0');  // Konwertujemy CRC na heksadecymalny format, wyrównujemy do 4 znaków
    ramkaUrzadzenia += crcStr; // Dodajemy CRC na końcu ramki
    return ramkaUrzadzenia;
}

void Serialport::polaczPonownie()
{
    // Wyszukujemy port na podstawie ProductId
    QString foundPortName;
    nazwaPortu = foundPortName;
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        if (info.productIdentifier() == 14155) { // Szukamy urządzenia z ProductId = 14155
            foundPortName = info.portName();
            qDebug() << "Znaleziono port z ProductId 14155: " << foundPortName;
            break;
        }
    }

    if (foundPortName.isEmpty()) {
        QMessageBox::warning(nullptr, tr("Uwaga!"),
                                 tr("Nie znaleziono urządzenia! Sprawdź połączenie!"));
        qDebug() << "Nie znaleziono urządzenia z ProductId 14155.";
        return;
    }
    portSz->setPortName(foundPortName);
    portSz->setBaudRate(QSerialPort::Baud115200);
    portSz->setDataBits(QSerialPort::Data8);
    portSz->setParity(QSerialPort::NoParity);
    portSz->setStopBits(QSerialPort::OneStop);

    if (portSz->open(QIODevice::ReadWrite)) {
        qDebug() << "Ponownie połączono z portem " << portSz->portName();
        connect(portSz, &QSerialPort::readyRead, this, &Serialport::czytaj_dane);
    } else if(!portSz->isOpen()){
        QMessageBox::warning(nullptr, tr("Uwaga!"), tr("Nie udało ponownie połączyć się ze stanowiskiem! \
                                                         Spróbuj wybrać inny port w zakładce ,,Połączenie''!"));
    } else {
        QMessageBox::warning(nullptr, tr("Uwaga!"), tr("Nie udało się połączyć!\nCzy nie jesteś już połączony ze stanowiskiem?"));
    }
    emitujSprawdzStanPolaczenia();
}


void Serialport::nadajDane(const QByteArray &dane, const uint16_t &wartoscArg, const uint16_t &progPomiaru, const uint16_t &wartoscArg2)
{
    QByteArray ramkaUrzadzenia = "U ";

    if (dane == WYKONAJ_POMIAR_DYNAMICZNY_T_CZ1 || dane == WYKONAJ_POMIAR_DYNAMICZNY_T_CZ2)
    {
        QByteArray wartoscArgStr = QByteArray::number(wartoscArg);
        QByteArray progPomStr = QByteArray::number(progPomiaru);
        ramkaUrzadzenia += dane + wartoscArgStr + " P " + progPomStr + " ";

    } else if (dane == WYKONAJ_POMIAR_DYNAMICZNY_X_CZ1 || dane == WYKONAJ_POMIAR_DYNAMICZNY_X_CZ2){

        QByteArray progPomStr = QByteArray::number(progPomiaru);
        QByteArray minimalneZmiany = QByteArray::number(wartoscArg);
        QByteArray liczbaProbek = QByteArray::number(wartoscArg2);
        ramkaUrzadzenia += dane + "P " + progPomStr + " N " + liczbaProbek + " K " + minimalneZmiany + " ";

    } else {

        ramkaUrzadzenia += dane;
    }

    ramkaUrzadzenia = dodajCRC(ramkaUrzadzenia) + "\r\n";

    portSz->write(ramkaUrzadzenia);
    qDebug()<<"Wysłałem dane!!: " << ramkaUrzadzenia;
    idAktualnejRamki = dane[0];
    qDebug()<<"Aktualne IdRamki: " << idAktualnejRamki;
}

QByteArray Serialport::sprawdz_koniec_linii(QByteArray dane)
{
    // Sprawdzenie, czy QByteArray zawiera "\r\n"
    int index = dane.indexOf("\r\n");

    // Jeśli znaleziono "\r\n", usuń część po tym ciągu
    if (index != -1) {
        dane.truncate(index +2);  // Usuwa wszystko po indeksie \r\n
    }

    // Zwracamy zmodyfikowany (lub niezmodyfikowany) ciąg
    return dane;
}

