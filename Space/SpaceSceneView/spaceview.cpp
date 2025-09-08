#include "spaceview.h"

#include <QMouseEvent>
#include <QShortcut>

#include "spacescene.h"
#include "Widgets/SpaceViewWidgets/simulationinterface.h"


SpaceView::SpaceView(QWidget* parent)
    :  View{parent}
    ,  m_pSim(nullptr) {

    setZoomRange(0.02, 0.15);
    setZoomStep(0.01);

    QShortcut* shortcut = new QShortcut(Qt::Key_H, this);
    connect(shortcut, &QShortcut::activated, this, &SpaceView::hideInterface);

    // Cursor setup
    QCursor cursor(Qt::OpenHandCursor);
    setCursor(cursor);
}

SpaceView::SpaceView(SpaceScenePtr scene, QWidget* parent)
    :  SpaceView{parent} {
    setScene(scene);
}

// connect spcaeview to interface widgets
void SpaceView::setInterface(SimulationInterface* sim) {
    connect(this, &SpaceView::hideInterface, sim, &SimulationInterface::changeStatus);

    m_pSim = sim;
    sim->setScene(std::static_pointer_cast<SpaceScene>(m_pScene).get());
    this->installEventFilter(sim);
}

//////////////////////////////////////////////////////////////////////////////////////  Key Events

// catch pressed keys
void SpaceView::keyPressEvent(QKeyEvent* event) {
    switch(event->key()) {
    case(Qt::Key_C): {
        restoreCentralPosition();
        break;
    }
    default:
        View::keyPressEvent(event);
        break;
    }
}

void SpaceView::mousePressEvent(QMouseEvent* event) {
    if(event->button() & Qt::RightButton)
        setCursor(Qt::ClosedHandCursor);

    View::mousePressEvent(event);
}

void SpaceView::mouseReleaseEvent(QMouseEvent* event) {
    if(event->button() & Qt::RightButton)
        setCursor(Qt::OpenHandCursor);

    View::mouseReleaseEvent(event);
}

////////////////////////////////////////////////////////////////////////////////////// Mouse Events

void SpaceView::setScene(SpaceScenePtr scene) {
    View::setScene(scene);

    setCentralPosition(scene->settings()->UniverseCenter);
}
