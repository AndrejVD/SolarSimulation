#ifndef ROCKETIMAGEWIDGET_H
#define ROCKETIMAGEWIDGET_H

#include <QLabel>

class RocketImageWidget : public QLabel {
    Q_OBJECT
public:
    explicit RocketImageWidget(QWidget* pwgt = 0);

public slots:
    void changePic(int index);

private:
    int m_nCurrentIndex;
};

#endif // ROCKETIMAGEWIDGET_H
