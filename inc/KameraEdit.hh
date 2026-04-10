#ifndef KAMERAEDIT_HH
#define KAMERAEDIT_HH


#include <QVideoWidget>
#include <QImage>
#include <QPainter>
#include <QPaintEvent>
#include <QVideoFrame>

class KameraEdit : public QVideoWidget {
    Q_OBJECT

public:
    explicit KameraEdit(QWidget *parent = nullptr);
    void setZoomFactor(double factor);
    void updateFrame(const QVideoFrame &frame);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double zoomFactor = 1.0;
    QImage currentImage;
};

#endif // KAMERAEDIT_HH
