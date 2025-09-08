#include "spacescene.h"

#include "Action/DataManagement/loadobjects.h"

#include "SolarSystem/SpaceObjects/CelestialObjects/rocket.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/asteroid.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/moon.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/planet.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/star.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor / Destructor

SpaceScene::SpaceScene()
    : Scene{QSize(25000, 25000)} {}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Load Objects

void SpaceScene::loadData() {
    LoadObjects load;
    load.loadData(this);

    updateObjects();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Settings

void SpaceScene::setSettings(Settings* settings) {
    m_settings.Orientation = settings->Orientation;
    m_settings.Shape = settings->Shape;
    m_settings.currentDateJul = settings->currentDateJul;


    emit m_settings.shapeChanged();
    emit m_settings.orientationChanged();
    updateObjects();
}

Settings* SpaceScene::settings() { return &m_settings; }

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Add Items

std::shared_ptr<AbstractSpaceObject> SpaceScene::addItem(SpaceObjectsType objType, const QString& name) {
    LoadObjects l;

    std::shared_ptr<AbstractSpaceObject> obj = nullptr;
    switch(objType) {
    case(SpaceObjectsType::Rocket):
        obj = l.loadRocket(name, this);
        break;
    case(SpaceObjectsType::Planets):
        obj = l.loadPlanet(this, name);
        obj = l.loadMoon(this, name, std::static_pointer_cast<Planet>(obj));
        break;
    case(SpaceObjectsType::Moons):
        obj = l.loadMoon(this, name, nullptr);
        break;
    case(SpaceObjectsType::Asteroids):
        obj = l.loadAsteroid(this, name);
        break;
    case(SpaceObjectsType::Sun):
        obj = l.loadStar(this, name);
        break;
    default:
        break;
    }

    return obj;
}


// Create
std::shared_ptr<Rocket> SpaceScene::addRocket(const QString& name) {
    return std::static_pointer_cast<Rocket>(addItem(SpaceObjectsType::Rocket, name));
}

std::shared_ptr<Planet> SpaceScene::addPlanet(const QString& name) {
    return std::static_pointer_cast<Planet>(addItem(SpaceObjectsType::Planets, name));
}

std::shared_ptr<Moon> SpaceScene::addMoon(const QString& name) {
    return std::static_pointer_cast<Moon>(addItem(SpaceObjectsType::Moons, name));
}

std::shared_ptr<Asteroid> SpaceScene::addAsteroid(const QString& name) {
    return std::static_pointer_cast<Asteroid>(addItem(SpaceObjectsType::Asteroids, name));
}

std::shared_ptr<Star> SpaceScene::addStar(const QString& name) {
    return std::static_pointer_cast<Star>(addItem(SpaceObjectsType::Sun, name));
}


// Add
std::shared_ptr<Rocket> SpaceScene::addRocket(std::shared_ptr<Rocket> rocket) {
    connect(rocket.get(), &Rocket::noMoreSpace, this, &SpaceScene::noMoreUpdates);

    m_spaceSceneData.addDrawableItem(rocket);
    return rocket;
}

std::shared_ptr<Planet> SpaceScene::addPlanet(std::shared_ptr<Planet> planet) {
    connect(this, &SpaceScene::hideOrbit,   planet.get(), &Planet::hideOrbit);
    connect(this, &SpaceScene::hidePlanets, planet.get(), &Planet::hide);

    m_spaceSceneData.addDrawableItem(planet);
    return planet;
}

std::shared_ptr<Moon> SpaceScene::addMoon(std::shared_ptr<Moon> moon) {
    connect(this, &SpaceScene::hideMoons, moon.get(), &Moon::hide);

    m_spaceSceneData.addDrawableItem(moon);
    return moon;
}

std::shared_ptr<Asteroid> SpaceScene::addAsteroid(std::shared_ptr<Asteroid> asteroid) {
    connect(this, &SpaceScene::hideAsteroids, asteroid.get(), &Asteroid::hide);

    m_spaceSceneData.addDrawableItem(asteroid);
    return asteroid;
}

std::shared_ptr<Star> SpaceScene::addStar(std::shared_ptr<Star> star) {
    connect(this, &SpaceScene::hideSun, star.get(), &Star::hide);

    m_spaceSceneData.addDrawableItem(star);
    return star;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Get Items


std::shared_ptr<AbstractSpaceObject> SpaceScene::getPlanetaryObject(const QString& name) const {
    return std::static_pointer_cast<AbstractSpaceObject>(m_spaceSceneData.getDrawableObject(name));
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Slots


void SpaceScene::resetSimulation(qreal time) {
    m_settings.currentDateJul = time;
    updateObjects();
}

void SpaceScene::setOrbitShape(OrbitShape shape) {
    m_settings.Shape = shape;

    emit m_settings.shapeChanged();
    updateObjects();
}

void SpaceScene::setOrbitOrientation(OrbitOrientation orientation) {
    m_settings.Orientation = orientation;

    emit m_settings.orientationChanged();
    updateObjects();
}

void SpaceScene::hideObject(SpaceObjectsType objectType, bool value) {
    switch(objectType) {
    case(SpaceObjectsType::Asteroids):
        emit hideAsteroids(value);
        break;

    case(SpaceObjectsType::Moons):
        emit hideMoons(value);
        break;

    case(SpaceObjectsType::Planets):
        emit hidePlanets(value);
        break;

    case(SpaceObjectsType::Orbits):
        emit hideOrbit(value);
        break;

    case(SpaceObjectsType::Sun):
        emit hideSun(value);
        break;

    default:
        return;
    }

    emit iterationFinished();
}

void SpaceScene::updateObjectsThread(int step) {
    m_settings.currentDateJul += step;

    Scene::updateObjectsThread();
}

