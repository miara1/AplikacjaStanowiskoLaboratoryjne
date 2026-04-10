#include "inc/EdycjaZdjecia.hh"
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QWheelEvent>

EdycjaZdjecia::EdycjaZdjecia(QWidget *parent)
    : QGraphicsView(new QGraphicsScene(parent), parent), elementZdjecia(nullptr), wspolczynnikSkalowania(1.0) {
    setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
}

void EdycjaZdjecia::setZdjecie(const QImage &zdjecie) {
    // Usuń poprzedni obraz, jeśli istnieje
    if (elementZdjecia) {
        scene()->removeItem(elementZdjecia);
        delete elementZdjecia;
    }

    // Dodaj nowe zdjęcie
    elementZdjecia = new QGraphicsPixmapItem(QPixmap::fromImage(zdjecie));
    scene()->addItem(elementZdjecia);
    scene()->setSceneRect(elementZdjecia->boundingRect()); // Dopasowanie sceny do zdjęcia
}

QImage EdycjaZdjecia::pobierzZdjeciePrzyblizone() {
    if (!elementZdjecia) {
        qDebug() << "Brak zdjęcia do zapisania!";
        return QImage(); // Zwraca pusty QImage
    }

    // Obszar widoczny w widoku (współrzędne sceny)
    QRectF widocznyObszarSceny = mapToScene(viewport()->rect()).boundingRect();

    // Tworzymy QImage o odpowiednim rozmiarze
    QSize rozmiarWidoczny = widocznyObszarSceny.size().toSize();
    QImage przyblizonyObraz(rozmiarWidoczny, QImage::Format_ARGB32);
    przyblizonyObraz.fill(Qt::white); // Wypełnienie białym kolorem tła

    // Rysowanie widocznego obszaru sceny na QImage
    QPainter painter(&przyblizonyObraz);
    scene()->render(&painter, QRectF(QPointF(0, 0), rozmiarWidoczny), widocznyObszarSceny);
    painter.end();

    return przyblizonyObraz;
}



void EdycjaZdjecia::wheelEvent(QWheelEvent *event) {
    const double krokSkalowania = 1.15; // Współczynnik przybliżania/oddalania
    if (event->angleDelta().y() > 0) {
        wspolczynnikSkalowania *= krokSkalowania;
        scale(krokSkalowania, krokSkalowania);
    } else {
        wspolczynnikSkalowania /= krokSkalowania;
        scale(1.0 / krokSkalowania, 1.0 / krokSkalowania);
    }
}
