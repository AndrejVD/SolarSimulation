#include "ahiddenwidget.h"

#include <QShortcut>

AHiddenWidget::AHiddenWidget(QWidget *parent)
    : QWidget{parent}
    , m_eStatus(InterfaceStatus::Visible)
    , m_pHideShortcut(nullptr) {}


AHiddenWidget::~AHiddenWidget() {
    if (m_pHideShortcut)
        delete m_pHideShortcut;
}

bool AHiddenWidget::isVisible() const {
    return m_eStatus == InterfaceStatus::Visible;
}

void AHiddenWidget::showItem(bool value) {
    m_eStatus = (value ? InterfaceStatus::Visible : InterfaceStatus::Hidden);
    emit accessibilityStatusChanged(value);
}

void AHiddenWidget::hideItem(bool value) {
    m_eStatus = (value ? InterfaceStatus::Hidden : InterfaceStatus::Visible);
    emit accessibilityStatusChanged(!value);
}

void AHiddenWidget::setHideShortcut(QShortcut *_shortcut) {
    m_pHideShortcut = _shortcut;
    connect(m_pHideShortcut, &QShortcut::activated, this, &AHiddenWidget::hideInterface);
}
