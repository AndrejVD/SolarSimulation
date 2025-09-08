#ifndef VIEW_H
#define VIEW_H

#include <QAbstractScrollArea>
#include "Optimization/drawsettings.h"

// forward declarations
class Scene;

class View : public QAbstractScrollArea {
    Q_OBJECT

    // enumerations to control interaction with the scene
    enum class DragMode { DragOff = 0, DragOn } ;
    enum class ZoomMode { ZoomOff = 0, ZoomOn } ;

    // data and actions
    using ScenePtr = std::shared_ptr<Scene>;

public:
    explicit View(QWidget* parent = nullptr);
    explicit View(ScenePtr scene, QWidget* parent = nullptr);
    ~View() = default;

    // initialization
    void setScene(ScenePtr scene);

    // Mouse Events
    void wheelEvent(QWheelEvent* event)        override;
    void paintEvent(QPaintEvent* event)        override;
    void scrollContentsBy(int, int)            override;
    void mouseMoveEvent(QMouseEvent* event)    override;
    void mousePressEvent(QMouseEvent* event)   override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    //
  //  void keyPressEvent(QKeyEvent *event) override;

    // Other events
    bool event(QEvent* event) override;

signals:
    void leftMouseClicked(const QPointF&);

public slots:
    void setDragMode(bool);
    void setDragButton(Qt::MouseButton button);

    void setZoomMode(bool);
    void setMinZoom(qreal);
    void setMaxZoom(qreal);
    void setZoomRange(qreal min, qreal max);
    void setZoomStep(qreal);

    void setCentralPosition(const QPointF& centerPos);
    void restoreCentralPosition();

    void goToCenterPoint();
    void goToZeroPoint();
    void updateScene();

protected:
    ScenePtr m_pScene;

private:
    // central points
    QPointF m_pointCenterScenePosition;
    QPointF m_pointCurrentCentralPosition;

    // Settings
    DragMode m_eDragMode;
    ZoomMode m_eZoomMode;

    Qt::MouseButton m_dragButton;
    Qt::MouseButton m_activeButton;

    qreal m_rMinZoom;
    qreal m_rMaxZoom;
    qreal m_rZoomStep;

    QPointF m_pointOldPosition;
    std::shared_ptr<DrawSettings> m_pDrawSettings;

private:
    void setUpScrollBars(const QSize& size);
};

#endif // VIEW_H
