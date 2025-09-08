#include "view.h"

#include <QScrollBar>
#include <QMouseEvent>
#include <QGuiApplication>
#include <QPainter>

#include "scene.h"

View::View(QWidget* parent)
    :  QAbstractScrollArea{parent}
    ,  m_pScene(nullptr)
    ,  m_pointCenterScenePosition(0, 0)
    ,  m_pointCurrentCentralPosition(0, 0)
    ,  m_eDragMode(DragMode::DragOff)
    ,  m_eZoomMode(ZoomMode::ZoomOn)
    ,  m_dragButton(Qt::RightButton)
    ,  m_activeButton(Qt::LeftButton)
    ,  m_rMinZoom(1)
    ,  m_rMaxZoom(1)
    ,  m_rZoomStep(0.1)
    ,  m_pointOldPosition(0, 0)
    ,  m_pDrawSettings(std::make_shared<DrawSettings>()) {}

View::View(ScenePtr scene, QWidget* parent)
    :  View{parent} {

    setScene(scene);
}


// setup scrollbars
void View::setUpScrollBars(const QSize& size) {
    // set the range, initial value and scroll speed of the scrollbars
    QSize screenSize = QGuiApplication::primaryScreen()->size();

    horizontalScrollBar()->setRange(0, size.width() - screenSize.rwidth());
    horizontalScrollBar()->setValue(0);
    horizontalScrollBar()->setPageStep(1);

    verticalScrollBar()->setRange(0, size.height() - screenSize.rheight());
    verticalScrollBar()->setValue(0);
    verticalScrollBar()->setPageStep(1);

    // switch off scrollbars
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

// connect View with the spacescene
void View::setScene(ScenePtr scene) {
    m_pScene = scene;

    QSize rectSize = scene->sceneSize();
    QWidget* viewport = new QWidget;
    viewport->setPalette(QPalette(QPalette::Window, Qt::black));
    viewport->setAutoFillBackground(true);
    viewport->setFixedSize(rectSize);
    setViewport(viewport);

    // scroll bar setup
    setUpScrollBars(rectSize);
    connect(m_pScene.get(), &Scene::iterationFinished, this, &View::updateScene);
}

////////////////////////////////////////////////////////////////////////////////////// Events


// move field of view of the viewport according to the scrollbar displacement
void View::scrollContentsBy(int dx, int dy) {
    QPointF leftcorner = viewport()->pos();
    viewport()->move(leftcorner.x() + dx, leftcorner.y() + dy);
}

////////////////////////////////////////////////////////////////////////////////////// Mouse Events

// zoom according to the direction of the mouse wheel
void View::wheelEvent(QWheelEvent* wheel) {
    if(m_eZoomMode == ZoomMode::ZoomOn) {
        // zoom in
        if (0 < wheel->angleDelta().y()) {
            if(m_pDrawSettings->zoomValue != m_rMaxZoom)
                m_pDrawSettings->zoomValue += m_rZoomStep;

            // zoom out
        } else {
            if(m_rMinZoom <= m_pDrawSettings->zoomValue)
                m_pDrawSettings->zoomValue -= m_rZoomStep;
        }

        // center the scene on the current center
        goToCenterPoint();
    }
}

// move scene
void View::mouseMoveEvent(QMouseEvent* event)  {
    // move viewport
    if(m_eDragMode == DragMode::DragOn) {
        // mouse displacement
        QPointF diff = event->scenePosition() - m_pointOldPosition;
        m_pointOldPosition = event->scenePosition();

        // move scrollbars
        verticalScrollBar()->setValue(verticalScrollBar()->value() - diff.y());
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - diff.x());

        // change current center
        m_pointCurrentCentralPosition.setX((horizontalScrollBar()->value() + width() / 2) / m_pDrawSettings->zoomValue);
        m_pointCurrentCentralPosition.setY((verticalScrollBar()->value() + height()  / 2) / m_pDrawSettings->zoomValue);
    }
}

// catch the mouse button presse events
void View::mousePressEvent(QMouseEvent* event) {
    // if right button is pressed then scene can be moved
    if(event->button() & m_dragButton) {
        m_eDragMode = DragMode::DragOn;
        m_pointOldPosition = event->scenePosition();
    }

    // if left button is pressed, then find object which can be in the range of the mouse position
    if(event->button() & m_activeButton)
        emit leftMouseClicked(event->position() / m_pDrawSettings->zoomValue);
}


// reset the move scene action
void View::mouseReleaseEvent(QMouseEvent* event) {
    if(event->button() & m_dragButton)
        m_eDragMode = DragMode::DragOff;
}

////////////////////////////////////////////////////////////////////////////////////// Paint Event


// render function
void View::paintEvent(QPaintEvent* event) {
    QPainter painter(this->viewport());
    painter.setRenderHint(QPainter::Antialiasing);
    painter.scale(m_pDrawSettings->zoomValue, m_pDrawSettings->zoomValue);

    m_pScene->draw(&painter, event->rect(), m_pDrawSettings.get());
}

////////////////////////////////////////////////////////////////////////////////////// Events

bool View::event(QEvent* event) {
    if (event->type() & QEvent::Resize || event->type() & QEvent::LayoutRequest) {
        goToZeroPoint();
        goToCenterPoint();
    }

    return QAbstractScrollArea::event(event);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////// SLOTS

void View::setDragButton(Qt::MouseButton button) { m_dragButton = button; }
void View::setDragMode(bool value) { m_eDragMode = (value ? DragMode::DragOn : DragMode::DragOff); }
void View::setZoomMode(bool value) { m_eZoomMode = (value ? ZoomMode::ZoomOn : ZoomMode::ZoomOff); }

void View::setMinZoom(qreal min)   { m_rMinZoom = min; }
void View::setMaxZoom(qreal max)   { m_rMaxZoom = max; }
void View::setZoomStep(qreal step) { m_rZoomStep = step; }

void View::setCentralPosition(const QPointF& centerPos) {
    m_pointCenterScenePosition = centerPos;
    m_pointCurrentCentralPosition = centerPos;
}

void View::restoreCentralPosition() {
    m_pointCurrentCentralPosition = m_pointCenterScenePosition;
    goToCenterPoint();
}

void View::setZoomRange(qreal min, qreal max) {
    m_rMinZoom = min;
    m_rMaxZoom = max;
}


// move field of view to the center point
void View::goToCenterPoint() {
    horizontalScrollBar()->setValue(m_pointCurrentCentralPosition.x() * m_pDrawSettings->zoomValue - width()  / 2);
    verticalScrollBar()->setValue(m_pointCurrentCentralPosition.y()   * m_pDrawSettings->zoomValue - height() / 2);
}

// move field of view to the initial point
void View::goToZeroPoint() {
    horizontalScrollBar()->setValue(0);
    verticalScrollBar()->setValue(0);
    viewport()->move(0, 0);
}

// trigger the render process
void View::updateScene() {
    viewport()->update();
}

/*
void View::keyPressEvent(QKeyEvent *event) {
}
*/
