#include "simulationinterface.h"

#include "AbstractInterface/aviewinterface.h"
#include "Space/SpaceSceneView/spacescene.h"

#include <QResizeEvent>

SimulationInterface::SimulationInterface(QWidget* parent)
    : QWidget{parent}
    , m_eStatus(VisibilityStatus::Visible) {}

void SimulationInterface::setScene(SpaceScene* scene) {
    for(const auto& obj : children()) {
        AViewInterface* ptr = qobject_cast<AViewInterface*>(obj);
        connect(this, &SimulationInterface::hideItem, ptr, &AViewInterface::hideItem);
        connect(this, &SimulationInterface::showItem, ptr, &AViewInterface::showItem);

        connect(ptr, &AViewInterface::accessibilityStatusChanged, this, &SimulationInterface::calculateMask);
        connect(ptr, &AViewInterface::accessibilityStatusChanged, this, &SimulationInterface::changeVisibilityStatus);

        ptr->setScene(scene);
    }
}

void SimulationInterface::resizeEvent(QResizeEvent*) {
    calculateMask();
}

void SimulationInterface::changeStatus() {
    setHideItemPrivate(m_eStatus == VisibilityStatus::Visible);
}

void SimulationInterface::setHideItem(bool value) {
    m_eStatus =  (value ? VisibilityStatus::Hidden : VisibilityStatus::Visible);
}

void SimulationInterface::setShowItem(bool value) {
    m_eStatus =  (value ? VisibilityStatus::Visible : VisibilityStatus::Hidden);
}

void SimulationInterface::resizeInterface(QResizeEvent* event) {
    for(const auto& obj : children()) {
        AViewInterface* ptr = qobject_cast<AViewInterface*>(obj);
        ptr->calculateRect(event);
    }
    resize(event->size());
}


void SimulationInterface::changeVisibilityStatus(bool value) {
    if(!value)
        m_eStatus = VisibilityStatus::Hidden;
}

void SimulationInterface::setHideItemPrivate(bool value) {
    m_eStatus = (value ? VisibilityStatus::Hidden : VisibilityStatus::Visible);
    for(const auto& obj : children()) {
        AViewInterface* ptr = qobject_cast<AViewInterface*>(obj);
        ptr->setOff(value);
    }
}

void SimulationInterface::calculateMask() {
    QRegion reg(frameGeometry());
    reg -= QRegion(geometry());

    bool flag = true;
    for(const auto& obj : children()) {
        const AViewInterface* ptr = qobject_cast<const AViewInterface*>(obj);
        if(ptr->isVisible()) {
            flag = false;
            reg+= QRegion(ptr->geometry());
        }
    }

    if(flag)
        reg += QRegion(0, 0, 1, 1);

    setMask(reg);
}

bool SimulationInterface::eventFilter(QObject *object, QEvent *event) {
    if (event->type() == QEvent::KeyPress) {
        for (const auto &obj : children()) {
            AViewInterface *ptr = qobject_cast<AViewInterface *>(obj);
            ptr->keyPressed(static_cast<Qt::Key>(static_cast<QKeyEvent*>(event)->key()));
        }

        return true;
    }

    return QObject::eventFilter(object, event);
}
