#ifndef SCENEDATA_H
#define SCENEDATA_H

#include <QObject>
#include "Optimization/optimization.h"

class AbstractDrawableItem;

class SpaceSceneData : public QObject {
    Q_OBJECT

public:
    SpaceSceneData() = default;
    ~SpaceSceneData() = default;

    const QVector<std::shared_ptr<AbstractDrawableItem>>& getDrawableObjects() const;
    std::shared_ptr<AbstractDrawableItem>   addDrawableItem(std::shared_ptr<AbstractDrawableItem>  object);
    void removeDrawableItem(std::shared_ptr<AbstractDrawableItem>);
    std::shared_ptr<AbstractDrawableItem>   getDrawableObject(const QString& objectName) const;

signals:
    void forceUpdate();

public:
    Optimization optimization;

private:
    QVector<std::shared_ptr<AbstractDrawableItem>> m_vecObjects;
};


#endif // SCENEDATA_H
