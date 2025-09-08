#ifndef LOADOBJECTS_H
#define LOADOBJECTS_H

#include "solarsystemdb.h"

// forward declaration
class SpaceScene;
class Star;
class Planet;
class Moon;
class Asteroid;
class Rocket;

class LoadObjects : public QObject {
public:
    LoadObjects();
    ~LoadObjects() = default;

    // Load data from database
    QString getInfo(SpaceObjectsType, const QString&);
    QStringList getNames(SpaceObjectsType, const QString& name = "");

    void loadData(SpaceScene*);
    std::shared_ptr<Star>     loadStar(SpaceScene*, const QString& name);
    std::shared_ptr<Planet>   loadPlanet(SpaceScene*, const QString& name, const QString& color = "#fdcc6c", bool addMoon = true);
    std::shared_ptr<Asteroid> loadAsteroid(SpaceScene*, const QString& name);
    std::shared_ptr<Moon>     loadMoon(SpaceScene*, const QString& name, std::shared_ptr<Planet>);
    std::shared_ptr<Rocket>   loadRocket(const QString&, SpaceScene*);

private:
    SolarSystemDB m_db;

private:
    // Load all planets and asteroids
    void loadPlanets  (SpaceScene*);
    void loadAsteroids(SpaceScene*);
};

#endif // LOADOBJECTS_H
