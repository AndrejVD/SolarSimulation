#ifndef SPACEVIEW_H
#define SPACEVIEW_H

#include "Space/SceneView/view.h"

// forward declarations
class SpaceScene;
class SimulationInterface;

class SpaceView : public View {
    Q_OBJECT

    using SpaceScenePtr = std::shared_ptr<SpaceScene>;

public:
    explicit SpaceView(QWidget* parent = nullptr);
    explicit SpaceView(SpaceScenePtr scene, QWidget* parent = nullptr);
    ~SpaceView() = default;

    // initialization
    void setInterface(SimulationInterface*);
    void setScene(SpaceScenePtr scene);

    // Keyboard event
    void keyPressEvent(QKeyEvent*) override;

    // Mouse Events
    void mousePressEvent(QMouseEvent* event)   override;
    void mouseReleaseEvent(QMouseEvent* event) override;

signals:
    void hideInterface();

private:
    SimulationInterface* m_pSim;
};


#endif // SPACEVIEW_H



