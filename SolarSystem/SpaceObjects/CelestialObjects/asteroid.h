#ifndef ASTEROID_H
#define ASTEROID_H

#include "abstractspaceobject.h"

class Settings;

class Asteroid : public AbstractSpaceObject {
    Q_OBJECT

public:
    Asteroid(const QString& name, const QMap<QString, qreal>& elements, Settings* settings, const QPointF& center);
    ~Asteroid() override = default;

    void draw(QPainter* painter, DrawSettings* settings) const override;
    QString getInfo() const override;
};

#endif // ASTEROID_H
