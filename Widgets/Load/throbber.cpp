#include "throbber.h"

#include <QPainter>

Throbber::Throbber(QWidget *parent)
    : QWidget{parent}
    , m_rect(20, 20, 250 - 40, 250 - 40)
    , m_nValue(0)
    , m_nStep(3)
    , m_nRange(200 * 16)
    , m_color0(QColor(5, 6, 120))
    , m_color1(QColor(32, 93, 212))
    , m_pen()
    , m_gradient(){

    m_pen.setCapStyle(Qt::RoundCap);
    m_pen.setWidth(15);

    m_gradient.setCenter(m_rect.center());
    m_gradient.setAngle(-10 + m_nValue);
    m_gradient.setColorAt(0, m_color0);
    m_gradient.setColorAt(1, m_color1);

    QBrush brush(m_gradient);
    m_pen.setBrush(brush);

    changeGradient();
    setFixedSize(250, 250);
}

void Throbber::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(m_pen);

    painter.drawArc(m_rect, m_nValue * 16, m_nRange);
}

void Throbber::increase() {
    changeSpeed();
    changeGradient();
    update();
}

int Throbber::value() const {
    return m_nValue;
}

void Throbber::changeSpeed() {
    m_nValue += m_nStep;

    if(m_nValue == 360)
        m_nValue = 0;
}

void Throbber::changeGradient() {
    m_gradient.setAngle(-10 + m_nValue);

    QBrush brush(m_gradient);
    m_pen.setBrush(brush);
}

void Throbber::setStopColor0(QColor newColor0) {
    m_color0 = newColor0;
}

void Throbber::setStopColor1(QColor newColor1) {
    m_color1 = newColor1;
}

void Throbber::setRange(int newRange) {
    m_nRange = 16 * newRange;
}

void Throbber::setPen(QPen newPen) {
    m_pen = newPen;
}
