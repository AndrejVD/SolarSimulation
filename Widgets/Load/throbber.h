#ifndef THROBBER_H
#define THROBBER_H

#include <QPen>
#include <QWidget>

class Throbber : public QWidget {
    Q_OBJECT
public:
    explicit Throbber(QWidget* parent = nullptr);
    ~Throbber() = default;

    virtual void paintEvent(QPaintEvent* event) override;

    void increase();
    int value() const;

    void setStopColor0(QColor newColor0);
    void setStopColor1(QColor newColor1);
    void setRange(int newRange);
    void setPen(QPen newPen);

private:
    QRect m_rect;
    int   m_nValue;
    int   m_nStep;
    int   m_nRange;

    QColor m_color0;
    QColor m_color1;

    QPen m_pen;
    QConicalGradient m_gradient;

private:
    void changeSpeed();
    void changeGradient();
};

#endif // THROBBER_H
