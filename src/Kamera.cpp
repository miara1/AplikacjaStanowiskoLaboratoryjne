#include "../inc/Kamera.hh"

Kamera::Kamera(QWidget *parent)
    : QWidget{parent}
{
    qDebug() << "Zaczynam tworzenie kamery";

    // Tworzenie QVideoWidget
    videoWidget = new QVideoWidget();
    if (!videoWidget) {
        qDebug() << "Nie udało się utworzyć QVideoWidget!";
        return;
    }

    qDebug() << "QVideoWidget został stworzony";

    // Pokaż QVideoWidget
    //videoWidget->show();
    // if (videoWidget) {
    //     videoWidget->show();
    // }
    qDebug()<< "nakladka zakonczona";
    qDebug() << "QVideoWidget został pokazany";

    // Szukaj i podłącz kamerę
    szukajKamery();
    polaczZKamera(NAZWA_KAMERY);

    if (kamera) {
        // Utwórz sesję przechwytywania mediów
        captureSession = new QMediaCaptureSession(this);

        // Połącz kamerę z QVideoWidget
        captureSession->setVideoOutput(videoWidget);
        captureSession->setCamera(kamera);

        // Utwórz QVideoSink do przechwytywania klatek
        videoSink = new QVideoSink(this);
        captureSession->setVideoSink(videoSink); // Połączenie videoSink z sesją

        // Podłącz sygnał videoFrameChanged do swojego slotu
        connect(videoSink, &QVideoSink::videoFrameChanged, this, [&](const QVideoFrame &frame) {
            if (frame.isValid()) {
                QImage image = frame.toImage(); // Konwersja klatki na QImage
                if (!image.isNull()) {
                    emit emitujKlatke(image); // Emituj sygnał z QImage
                }
            }
        });
    }
    if(kamera)
    {
    qDebug() << "Kamera została stworzona";
    qDebug() << "Minimalny zoom:" << kamera->minimumZoomFactor();
    qDebug() << "Maksymalny zoom:" << kamera->maximumZoomFactor();
    }


}


Kamera::~Kamera()
{
    if (kamera) {
        kamera->stop();
        delete kamera;
    }
    delete captureSession;
}


void Kamera::wlaczKamere()
{
    if(kamera)
    {
        kamera->start();
    } else {
        QMessageBox::critical(nullptr, tr("Błąd kamery"), tr("Nie wykryto kamery! Sprawdź podłączenie urządzenia."));
    }
}

void Kamera::wylaczKamere()
{
   if(kamera) kamera->stop();
}

void Kamera::szukajKamery()
{
    // Pobierz dostępne urządzenia kamer
    const auto kamery = QMediaDevices::videoInputs();
    if (kamery.isEmpty()) {
        qDebug() << "Brak dostępnych kamer!";
        return;
    }

    // Wyświetl listę dostępnych kamer
    for (const QCameraDevice &kamera : kamery) {
        qDebug() << "Znaleziono kamerę:" << kamera.description();
    }
}

void Kamera::polaczZKamera(const QString &nazwaKamery)
{
    // Pobierz listę dostępnych kamer
    const auto kamery = QMediaDevices::videoInputs();
    if (kamery.isEmpty()) {
        qDebug() << "Brak dostępnych kamer!";
        return;
    }

    // Znajdź kamerę o podanej nazwie
    QCameraDevice wybranaKamera;
    bool znaleziono = false;
    for (const QCameraDevice &kamera : kamery) {
        if (kamera.description() == nazwaKamery) {
            wybranaKamera = kamera;
            znaleziono = true;
            break;
        }
    }

    if (!znaleziono) {
        qDebug() << "Nie znaleziono kamery o nazwie:" << nazwaKamery;
        return;
    }

    // Stwórz nową kamerę i rozpocznij połączenie
    if (this->kamera) {
        // Jeśli kamera była wcześniej otwarta, zamknij ją
        this->kamera->stop();
        delete this->kamera;
        this->kamera = nullptr;
    }

    this->kamera = new QCamera(wybranaKamera);
    this->kamera->start();
    qDebug() << "Połączono z kamerą:" << wybranaKamera.description();
}


void Kamera::ustawZoom(double poziomZoomu) {
    if (kamera) {
        double minimalnyZoom = kamera->minimumZoomFactor();
        double maksymalnyZoom = kamera->maximumZoomFactor();

        // Upewnij się, że zoom mieści się w zakresie
        if (poziomZoomu < minimalnyZoom) poziomZoomu = minimalnyZoom;
        if (poziomZoomu > maksymalnyZoom) poziomZoomu = maksymalnyZoom;

        kamera->setZoomFactor(poziomZoomu);
        qDebug() << "Ustawiono zoom na poziom:" << poziomZoomu;
    }
}

void Kamera::ustawZoomCyfrowy(double &wartoscZoomu)
{
    if (wartoscZoomu < 1.0) wartoscZoomu = 1.0; // Minimalny zoom to 1.0
    zoom = wartoscZoomu;
    if (videoWidget) {
        videoWidget->update(); // Wymuś odświeżenie widżetu, aby zastosować zoom
    }
    qDebug() << "Ustawiono zoom cyfrowy na poziom:" << zoom;
}


