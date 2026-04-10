#ifndef KOLORY_HH
#define KOLORY_HH

#include <QColor>
#include <QVector>

class Kolory
{
    QVector<QColor> kolory;
public:
    Kolory();
    QVector<QColor> get_wektor_kolorow(){return kolory;}
};

#endif // KOLORY_HH
