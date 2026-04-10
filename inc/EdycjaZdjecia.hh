#ifndef EDYCJAZDJECIA_HH
#define EDYCJAZDJECIA_HH

#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QWheelEvent>

class EdycjaZdjecia : public QGraphicsView {
    Q_OBJECT

public:
    explicit EdycjaZdjecia(QWidget *parent = nullptr);
    void setZdjecie(const QImage &zdjecie); // Ustawianie zdjęcia
    QPixmap getZdjecie() const { return elementZdjecia ? elementZdjecia->pixmap() : QPixmap(); }
    QImage pobierzZdjeciePrzyblizone();

protected:
    void wheelEvent(QWheelEvent *event) override; // Obsługa scrolla

private:
    QGraphicsPixmapItem *elementZdjecia; // Obiekt obrazu w scenie
    double wspolczynnikSkalowania;       // Współczynnik skalowania
};

#endif // EDYCJAZDJECIA_HH
