#ifndef KAMERA_HH
#define KAMERA_HH

#include <QObject>
#include <QWidget>
#include <QtCore>
#include <QtGui>
#include <QtWidgets>
#include <QtMultimedia>
#include <QtMultimediaWidgets>
#include <QCamera>
#include <QMediaDevices>
#include <QCameraDevice>
#include "inc/define.hh"
#include <QVideoWidget>
#include <QVideoSink>
#include <QVBoxLayout>

class Kamera : public QWidget
{
    Q_OBJECT

    QScopedPointer<QCamera> M_Camera;
    void szukajKamery();
    void polaczZKamera(const QString &nazwaKamery);
    QMediaCaptureSession *captureSession = nullptr;
    QVideoWidget *videoWidget = nullptr;
    QCamera *kamera = nullptr;
    QVideoSink *videoSink;

    double zoom;

public:
    Kamera(QWidget *parent = nullptr);
    //explicit Kamera(QObject *parent = nullptr);

    ~Kamera();
    void wlaczKamere();
    void wylaczKamere();

    QVideoWidget* getVideoWidget() const { return videoWidget; } // Getter do videoWidget
    void ustawZoom(double poziomZoomu);

    void ustawZoomCyfrowy(double &wartoscZoomu);
signals:
    void emitujKlatke(const QImage &klatka);
};

#endif // KAMERA_HH
