#ifndef SPACESCENE_H
#define SPACESCENE_H

#include "constants.h"

class DrawSettings;
class QPainter;
class Moon;
class Asteroid;
class Star;

#include "Space/SceneView/scene.h"
#include "Settings/settings.h"

#include "SolarSystem/SpaceObjects/CelestialObjects/planet.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/rocket.h"

class SpaceScene : public Scene {
    Q_OBJECT

public:
    SpaceScene();
    ~SpaceScene() = default;

    // Load all objects from db
    void loadData();

    // Settings
    void setSettings(Settings* settings);
    Settings* settings();

    // Add item
    std::shared_ptr<AbstractSpaceObject> addItem(SpaceObjectsType objectType, const QString& itemName);

    std::shared_ptr<Rocket> addRocket(const QString& rocketName);
    std::shared_ptr<Rocket> addRocket(std::shared_ptr<Rocket> rocket);

    std::shared_ptr<Planet> addPlanet(const QString& planetName);
    std::shared_ptr<Planet> addPlanet(std::shared_ptr<Planet> planet);

    std::shared_ptr<Moon> addMoon(const QString& moonName);
    std::shared_ptr<Moon> addMoon(std::shared_ptr<Moon> moon);

    std::shared_ptr<Asteroid> addAsteroid(const QString& asteroidName);
    std::shared_ptr<Asteroid> addAsteroid(std::shared_ptr<Asteroid> asteroid);

    std::shared_ptr<Star> addStar(const QString& starName);
    std::shared_ptr<Star> addStar(std::shared_ptr<Star> star);

    // Get Item
    std::shared_ptr<AbstractSpaceObject> getPlanetaryObject(const QString& objectName) const;

signals:
    // update scene
    void noMoreUpdates();

    void hideMoons(bool);
    void hideAsteroids(bool);
    void hideOrbit(bool);
    void hidePlanets(bool);
    void hideSun(bool);

public slots:
    void resetSimulation(qreal);

    void setOrbitShape(OrbitShape);
    void setOrbitOrientation(OrbitOrientation);

    void hideObject(SpaceObjectsType, bool);
    void updateObjectsThread(int);


private:
    Settings m_settings;

};

#endif // SPACESCENE_H
