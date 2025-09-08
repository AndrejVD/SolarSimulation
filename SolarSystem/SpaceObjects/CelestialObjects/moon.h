#ifndef MOONS_H
#define MOONS_H

#include "abstractspaceobject.h"

class Settings;

class Moon : public  AbstractSpaceObject {
    Q_OBJECT

public:
    Moon(const QString& name, const QMap<QString, qreal>& elements, const QPointF& center, Settings* settings);
    ~Moon() override = default;

    QString getInfo() const override;

public slots:
    void setFocus(const QPointF&);
};

#endif // MOONS_H
