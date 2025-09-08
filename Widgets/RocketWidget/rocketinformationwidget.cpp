#include "rocketinformationwidget.h"

RocketInformationWidget::RocketInformationWidget(QVector<QString> _informationVector, int currentRocket, QWidget* pwtr)
    : QLabel(pwtr)
    , m_vecInformationVector(std::move(_informationVector)) {

    setText(m_vecInformationVector[currentRocket]);
}

// update information after the rocket was switch
void RocketInformationWidget::updateInformation(int currentRocket){
    setText(m_vecInformationVector[currentRocket]);
}
