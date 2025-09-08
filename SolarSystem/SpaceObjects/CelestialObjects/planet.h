#ifndef PLANETS_H
#define PLANETS_H

#include "abstractspaceobject.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/moon.h"

class Orbit;
class Moon;
class Settings;

#include <QString>

class Planet : public AbstractSpaceObject {
        Q_OBJECT

public:
    Planet(const QString& name, const QMap<QString, qreal>& elements, const QColor&, Settings* settigns, const QPointF& center);
    ~Planet() override = default;

    // Virtual Interface
    void advance() override;
    QString getInfo() const override;

    void addMoon(std::shared_ptr<Moon>);

signals:
    void positionChanged(const QPointF&);
    void hideOrbit(bool);
};

#endif // PLANETS_H
