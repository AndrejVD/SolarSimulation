#include "scenedata.h"

#include "SolarSystem/Items/drawableitem.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// Functions


// get only drawable objects
const QVector<std::shared_ptr<AbstractDrawableItem>>& SpaceSceneData::getDrawableObjects() const { return m_vecObjects; }


// add this object only to drawable vector
std::shared_ptr<AbstractDrawableItem> SpaceSceneData::addDrawableItem(std::shared_ptr<AbstractDrawableItem> obj) {
    m_vecObjects.push_back(obj);

    optimization.calcuate(m_vecObjects);
    return obj;
}


void SpaceSceneData::removeDrawableItem(std::shared_ptr<AbstractDrawableItem> obj) {
    m_vecObjects.removeOne(obj);

    for(auto& child : obj->childrenList())
        removeDrawableItem(child);

    obj->childrenList();

    optimization.calcuate(m_vecObjects);
    emit forceUpdate();
}


std::shared_ptr<AbstractDrawableItem> SpaceSceneData::getDrawableObject(const QString& name) const {
    auto it = std::find_if(m_vecObjects.begin(), m_vecObjects.end(), [&name](std::shared_ptr<AbstractDrawableItem> ptr) {
        return ptr->comp(name);
    });

    if(it == m_vecObjects.end())
        return nullptr;

    return *it;
}



