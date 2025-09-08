#include "loadobjects.h"

#include "SolarSystem/SpaceObjects/CelestialObjects/planet.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/star.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/moon.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/asteroid.h"
#include "SolarSystem/SpaceObjects/CelestialObjects/rocket.h"

#include "Space/SpaceSceneView/spacescene.h"

LoadObjects::LoadObjects()
    : m_db() {}

QString LoadObjects::getInfo(SpaceObjectsType type, const QString& name) {
    return m_db.getInfo(type, name);
}

// load planets, moons and asteroids from database to scene
void LoadObjects::loadData(SpaceScene* scene) {
    loadPlanets(scene);
    loadAsteroids(scene);
}

// create planets
void LoadObjects::loadPlanets(SpaceScene* scene) {
    QMap<QString, QString> colorsMap;
    colorsMap["Sun"]     = "#fdcc6c";
    colorsMap["Mercury"] = "#1a1a1a";
    colorsMap["Venus"]   = "#e6e6e6";
    colorsMap["Earth"]   = "#2f6a69";
    colorsMap["Mars"]    = "#993d00";
    colorsMap["Jupiter"] = "#b07f35";
    colorsMap["Saturn"]  = "#b08f36";
    colorsMap["Uranus"]  = "#5580aa";
    colorsMap["Neptune"] = "#366896";
    colorsMap["Pluto"]   = "#9ca6b7";

    QStringList objectNameList = m_db.getPlanetsName();
    for (const auto& name : objectNameList) {
        if (name == "Sun")
            loadStar(scene, name);

        else
            loadPlanet(scene, name, colorsMap[name]);
    }
}


// create 7000 asteroids
void LoadObjects::loadAsteroids(SpaceScene* scene) {
    int counter = 0;

    QStringList asteroidList = m_db.getAsderoidsName();
    for (const auto& asteroidName : asteroidList) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);

        if (7000 < counter++)
            return;

        loadAsteroid(scene, asteroidName);
    }
}


// get all asteroid names
QStringList LoadObjects::getNames(SpaceObjectsType type, const QString& name) {
    if(type == SpaceObjectsType::Asteroids)
        return m_db.getAsderoidsName();

    if(type == SpaceObjectsType::Rocket)
        return m_db.getRocketNames();

    if(type == SpaceObjectsType::Planets)
        return m_db.getPlanetsName();

    if(type == SpaceObjectsType::Moons)
        return m_db.getNaturalSatellites(name);

    return {};
}


// create rockets
std::shared_ptr<Rocket> LoadObjects::loadRocket(const QString &name, SpaceScene* scene) {
    QMap<QString, QString> information = m_db.getRocket(name);
    std::shared_ptr<Rocket> rocket = std::make_shared<Rocket>(information, scene->settings());
    scene->addRocket(rocket);
    return rocket;
}

std::shared_ptr<Star> LoadObjects::loadStar(SpaceScene* scene, const QString &name) {
    Settings* settings = scene->settings();

    std::shared_ptr<Star> star = std::make_shared<Star>(name, "#fdcc6c", settings->UniverseCenter);
    scene->addStar(star);

    return star;
}

std::shared_ptr<Planet> LoadObjects::loadPlanet(SpaceScene* scene, const QString &name, const QString& color, bool addMoon) {
    Settings* settings = scene->settings();
    QMap<QString, qreal> elements = m_db.getElements(name);

    std::shared_ptr<Planet> planet = std::make_shared<Planet>(name, elements, color, settings, settings->UniverseCenter);
    scene->addPlanet(planet);

    if(addMoon) {
        QStringList MoonList = m_db.getNaturalSatellites(name);
        for (const auto& moonName : MoonList) {
            auto moon = loadMoon(scene, moonName, planet);
            planet->addMoon(moon);
        }
    }

    return planet;
}


std::shared_ptr<Moon> LoadObjects::loadMoon(SpaceScene* scene, const QString &name, std::shared_ptr<Planet> planet) {
    Settings* settings = scene->settings();
    QMap<QString, qreal> elements = m_db.getElements(name);

    std::shared_ptr<Moon> moon = std::make_shared<Moon>(name, elements, planet->getCenter(), settings);
    connect(planet.get(), &Planet::positionChanged, moon.get(), &Moon::setFocus);
    scene->addMoon(moon);

    return moon;
}

std::shared_ptr<Asteroid> LoadObjects::loadAsteroid(SpaceScene* scene, const QString& name) {
    Settings* settings = scene->settings();

    QMap<QString, qreal> elements = m_db.getElements(name);
    if (!elements.isEmpty()) {
        std::shared_ptr<Asteroid> asteroid = std::make_shared<Asteroid>(name, elements, settings, settings->UniverseCenter);
        scene->addAsteroid(asteroid);

        return asteroid;
    }

    return nullptr;
}








