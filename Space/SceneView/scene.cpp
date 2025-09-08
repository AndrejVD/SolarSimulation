#include "scene.h"

#include <thread>

#include "Optimization/drawsettings.h"

#include <QGraphicsScene>
#include "SolarSystem/Items/drawableitem.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Constructor / Destructor

Scene::Scene(QObject* parent)
    : Scene{QSize(), parent} {}

Scene::Scene(const QSize& sceneSize, QObject* parent)
    : QObject{parent}
    , m_spaceSceneData()
    , m_sizeScene(sceneSize)
    , m_brushBackground(Qt::NoBrush) {

    connect(&m_spaceSceneData, &SpaceSceneData::forceUpdate,  this, &Scene::iterationFinished);
}

Scene::Scene(int width, int height, QObject* parent)
    : Scene(QSize(width, height), parent) {}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Add Items

Scene::Item Scene::addItem(Item object) { return m_spaceSceneData.addDrawableItem(object); }

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Remove Items


void Scene::removeItem(Item obj)   { m_spaceSceneData.removeDrawableItem(obj); }


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Get Items


Scene::Item Scene::getDrawableObject(const QString &name)   const { return m_spaceSceneData.getDrawableObject(name); }
Scene::Item Scene::getAdvancedObject(const QString &name) const { return m_spaceSceneData.getDrawableObject(name); }


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Getters


QSize Scene::sceneSize()          const { return m_sizeScene; }
QBrush Scene::backgroundBrush()   const { return m_brushBackground; }


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Setters


void Scene::setBackgroundBrush(const QBrush &newBrush) { m_brushBackground = newBrush; }
void Scene::setSize(const QSize &newSize)              { m_sizeScene = newSize; }


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Slots


// draw all drawable non-hidden objects
void Scene::draw(QPainter* painter, const QRectF& rect, DrawSettings* drawSettings) {
    for (auto& obj : m_spaceSceneData.getDrawableObjects()) {
        if(obj->hasChildren())
            for(auto& child : obj->childrenList())
                drawItem(child, painter, rect, drawSettings);

        if(obj->inRect(rect, drawSettings->zoomValue))
            drawItem(obj, painter, rect, drawSettings);
    }
}



void Scene::mouseIteraction(const QPointF& pos, Scene::Item& ptr) {
    // iterates through all drawable objects
    auto vec = m_spaceSceneData.getDrawableObjects();
    for(auto it = vec.rbegin(); it != vec.rend(); ++it) {
        if(!(*it)->isShown())
            continue;

        if((*it)->mouseInteraction(pos)) {
            ptr = (*it);
            ptr->select(true);
            break;
        }

        for(auto& child : (*it)->childrenList()) {
            if(child->mouseInteraction(pos)) {
                ptr = child;
                ptr->select(true);
                emit iterationFinished();

                return;
            }
        }
    }

    emit iterationFinished();
}

void Scene::updateObjects() {
    for(auto& obj : m_spaceSceneData.getDrawableObjects())
        obj->advance();

    emit iterationFinished();
}

void Scene::updateObjectsThread() {
    std::vector<std::thread> threads;
    for(int i = 1; i < m_spaceSceneData.optimization.size(); ++i)
        threads.push_back(std::thread(&Scene::action, this, m_spaceSceneData.optimization[i - 1], m_spaceSceneData.optimization[i]));

    for(size_t i = 0; i < threads.size(); ++i)
        threads[i].join();

    emit iterationFinished();
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Private Functions

void Scene::action(QList<Item>::Iterator begin, QList<Scene::Item>::Iterator end) {
    for(auto it = begin; it != end; ++it)
        (*it)->advance();
}

inline void Scene::drawItem(Item item, QPainter *painter, const QRectF &rect, DrawSettings *drawSettings) {
    if(!item->isShown())
        return;


    if(item->inRect(rect, drawSettings->zoomValue)) {
        item->selectPen(painter);
        item->selectBrush(painter);
        item->draw(painter, drawSettings);
    }
}


