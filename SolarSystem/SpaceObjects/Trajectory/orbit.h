#ifndef AORBIT_H
#define AORBIT_H

#include "abstracttrajectory.h"


class Orbit : public AbstractTrajectory {
    Q_OBJECT

public:
    Orbit(const QPointF& center, const QMap<QString, qreal>& elements, Settings* = nullptr, qreal factor = 2000.0);
    ~Orbit() = default;

    QString getInfo() const override;
    void advance() override;

public slots:
    void changeShape();
    void changeOrientation();

private:
    qreal m_rPerihelion;
    qreal m_rAphelion;
};

#endif // AORBIT_H
