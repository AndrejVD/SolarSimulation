#include "informationbox.h"

#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

#include "Action/hoover.h"
#include "Space/SpaceSceneView/spacescene.h"

InformationBox::InformationBox(QWidget* parent)
    : QWidget {parent}
    , m_pInformationLabel(new QLabel("Information"))
    , m_button(new QPushButton("Zoom"))
    , m_pHoover(new Hoover) {

    // Scroll Area
    QScrollArea* area = new QScrollArea;
    area->setWidget(m_pInformationLabel);

    m_button->setDisabled(true);

    // Main Layout
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(area);
    lay->addWidget(m_button);
    lay->setAlignment(Qt::AlignTop);
}

InformationBox::~InformationBox() {
    delete m_pHoover;
}

void InformationBox::setScene(SpaceScene *scene) {
    connect(m_pHoover, &Hoover::printInfo, this,  &InformationBox::setText);
    connect(m_pHoover, &Hoover::checkData, scene, &SpaceScene::mouseIteraction);
}


// Set information to the label
void InformationBox::setText(const QString& text) {
    if(text.contains("Type : Planet") || text.contains("Type : Dwarf Planet"))
        setButtonEnable(true);
    else
        setButtonDisable(true);

    m_pInformationLabel->setText(text);
    m_pInformationLabel->adjustSize();
}

void InformationBox::findItem(const QPointF& point) {
    m_pHoover->updatePos(point);
}

void InformationBox::setButtonEnable(bool value) {
    m_button->setEnabled(value);
}

void InformationBox::setButtonDisable(bool value) {
    m_button->setDisabled(value);
}
