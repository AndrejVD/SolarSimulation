#include "displaysetting.h"

#include <QCheckBox>
#include <QShortcut>
#include <QVBoxLayout>

#include "Space/SpaceSceneView/spacescene.h"

DisplaySetting::DisplaySetting(QWidget* parent)
    : QWidget {parent} {

    // Check Box
    QCheckBox* planetsCheckBox   = new QCheckBox("Planets");
    QCheckBox* orbitsCheckBox    = new QCheckBox("Orbits");
    QCheckBox* moonsCheckBox     = new QCheckBox("Moons");
    QCheckBox* asteroidsCheckBox = new QCheckBox("Asteroids");
    QCheckBox* sunCheckBox       = new QCheckBox("Sun");

    // Initial state
    planetsCheckBox->setChecked(true);
    orbitsCheckBox->setChecked(true);
    moonsCheckBox->setChecked(true);
    asteroidsCheckBox->setChecked(true);
    sunCheckBox->setChecked(true);

    // Shortcuts
    planetsCheckBox->setShortcut(QKeySequence(Qt::Key_1));
    orbitsCheckBox->setShortcut(QKeySequence(Qt::Key_2));
    moonsCheckBox->setShortcut(QKeySequence(Qt::Key_3));
    asteroidsCheckBox->setShortcut(QKeySequence(Qt::Key_4));
    sunCheckBox->setShortcut(QKeySequence(Qt::Key_5));

    // Connections
    connect(planetsCheckBox,   &QCheckBox::clicked, this, [this](bool value){emit hideButtonPressed(SpaceObjectsType::Planets, !value);});
    connect(orbitsCheckBox,    &QCheckBox::clicked, this, [this](bool value){emit hideButtonPressed(SpaceObjectsType::Orbits, !value);});
    connect(moonsCheckBox,     &QCheckBox::clicked, this, [this](bool value){emit hideButtonPressed(SpaceObjectsType::Moons, !value);});
    connect(asteroidsCheckBox, &QCheckBox::clicked, this, [this](bool value){emit hideButtonPressed(SpaceObjectsType::Asteroids, !value);});
    connect(sunCheckBox,       &QCheckBox::clicked, this, [this](bool value){emit hideButtonPressed(SpaceObjectsType::Sun, !value);});

    // Main Layout
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(planetsCheckBox);
    lay->addWidget(orbitsCheckBox);
    lay->addWidget(moonsCheckBox);
    lay->addWidget(asteroidsCheckBox);
    lay->addWidget(sunCheckBox);
}


void DisplaySetting::setScene(SpaceScene *scene) {
    connect(this, &DisplaySetting::hideButtonPressed, scene, &SpaceScene::hideObject);
}

void DisplaySetting::keyPressed(Qt::Key key) {
    for(int i = 0; i < layout()->count(); ++i) {
        auto item = static_cast<QCheckBox*>(layout()->itemAt(i)->widget());
        if(item->shortcut().matches(key)) {
            item->click();
            return;
        }
    }
}
