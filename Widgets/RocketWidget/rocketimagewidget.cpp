#include "rocketimagewidget.h"

RocketImageWidget::RocketImageWidget(QWidget *pwgt)
    :  QLabel(pwgt)
    ,  m_nCurrentIndex(0) {

    setFixedSize(225, 400);

    // set first image
    QPixmap pic("space.png");
    setPixmap(pic);
    setScaledContents(true);
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    setPalette(QPalette(QPalette::Window, Qt::black));
}


// Change image
void RocketImageWidget::changePic(int index){
    QString path("space.png");
    if (index == 1)
        path = ("Mangalyaan.jpg");

    QPixmap pic(path);
    setPixmap(pic);
    setScaledContents(true);
    m_nCurrentIndex = index;
}
