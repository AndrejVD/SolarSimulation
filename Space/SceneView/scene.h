#ifndef SCENE_H
#define SCENE_H

#include <QObject>
#include <QPainter>

#include "scenedata.h"

class DrawSettings;

class Scene : public QObject {
    Q_OBJECT

public:
    using Item = std::shared_ptr<AbstractDrawableItem>;

    explicit Scene(QObject* parent = nullptr);
    explicit Scene(const QSize& sceneSize, QObject* parent = nullptr);
    Scene(int width, int height, QObject* parent = nullptr);
    ~Scene() = default;

    // Add Items
    Item   addItem(Item  object);
   // Item addItem(Item object);

    // Remove Item
    void removeItem(Item);
   // void removeItem(Item);

    // Get Item
    Item    getDrawableObject(const QString& objectName)  const;
    Item  getAdvancedObject(const QString& objectName)  const;

    // Setters
    void setBackgroundBrush(const QBrush& newBrush);
    void setSize(const QSize& newSize);

    QSize  sceneSize()       const;
    QBrush backgroundBrush() const;

signals:
    // update scene
    void iterationFinished();

public slots:
    void draw(QPainter* painter, const QRectF& rect, DrawSettings* drawSettings);
    void mouseIteraction(const QPointF& pos, Item& object);

    void updateObjects();
    void updateObjectsThread();

protected:
    SpaceSceneData m_spaceSceneData;

private:
    QSize m_sizeScene;
    QBrush m_brushBackground;

private:
    void action(QVector<Item>::Iterator begin, QVector<Item>::Iterator end);
    inline void drawItem(Item item, QPainter* painter, const QRectF& rect, DrawSettings* drawSettings);
};

#endif // SCENE_H
