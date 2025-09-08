#include "hoover.h"

#include "SolarSystem/Items/drawableitem.h"
#include "SolarSystem/SpaceObjects/abstractsobject.h"

Hoover::Hoover()
    : m_pLastSelected(nullptr) {}

// update mouse position
void Hoover::updatePos(const QPointF& _pos) {
    std::shared_ptr<AbstractDrawableItem> ptr = nullptr;

    // unselect last object
    if(m_pLastSelected) {
        m_pLastSelected->unselect(true);
        m_pLastSelected = nullptr;
    }

    emit checkData(_pos, ptr);

    if(ptr) {
        m_pLastSelected = ptr;
        emit printInfo(std::static_pointer_cast<AbstractSObject>(ptr)->getInfo());
    } else {
        emit printInfo("Information");
    }
}
