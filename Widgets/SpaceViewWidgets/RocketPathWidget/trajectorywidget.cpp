#include "trajectorywidget.h"

#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "Action/DataManagement/loadobjects.h"
#include "Widgets/SpaceViewWidgets/SpeedBar/timelabel.h"
#include "Widgets/RocketWidget/rocketdialog.h"

#include "Space/SpaceSceneView/spacescene.h"


FindTrajectoryWidget::FindTrajectoryWidget(QWidget *parent)
    :  QWidget{parent}
    ,  m_boxStartPos(new QComboBox)
    ,  m_boxEndPos(new QComboBox)
    ,  m_boxMethod(new QComboBox)
    ,  m_boxRocketBox(new QComboBox)
    ,  m_lblTimeLbl(new TimeLabel(TimeLabel::ShowDay::Show))
    ,  m_currentDate(QDate::currentDate()) {

    // Labels
    QLabel* dateLbl     = new QLabel("Date");
    QLabel* endPosLabel = new QLabel("End Planet");
    QLabel* methdoLabel = new QLabel("Method");
    QLabel* rocketLbl   = new QLabel("Rocket");

    // Buttons
    QPushButton* startButton      = new QPushButton("Start");
    QCheckBox* addAsteroidsButton = new QCheckBox("Add Asteroids");
    QPushButton* advanceRocket    = new QPushButton("Advance Rocket Settigns");

    // String Lists
    LoadObjects load;
    QStringList rocketList = load.getNames(SpaceObjectsType::Rocket);
    QStringList objectList;
    QStringList methfodList;

    // Strings
    objectList  << "Mercury" <<  "Venus" <<  "Mars" << "Jupiter" <<  "Saturn" << "Uranus" << "Neptune" << "Pluto";
    methfodList << "Hohmann Transfer" << "Bi-Elliptic Transfer";

    // ComboBox Items
    m_boxEndPos->addItems(objectList);
    m_boxMethod->addItems(methfodList);
    m_boxRocketBox->addItems(rocketList);

    // Connections
    connect(m_lblTimeLbl,       &TimeLabel::dateChanged, this, &FindTrajectoryWidget::setDate);
    connect(addAsteroidsButton, &QCheckBox::clicked,     this, &FindTrajectoryWidget::addAsteroids);
    connect(startButton,        &QPushButton::clicked,   this, &FindTrajectoryWidget::findTrajectory);
    connect(advanceRocket,      &QPushButton::clicked,   this, &FindTrajectoryWidget::openRocketDialog);

    // Layout
    QGridLayout* lay = new QGridLayout(this);
    lay->addWidget(endPosLabel,        0, 1);
    lay->addWidget(methdoLabel,        0, 2);
    lay->addWidget(rocketLbl,          0, 3);
    lay->addWidget(dateLbl,            0, 4);
    lay->addWidget(m_boxEndPos,        1, 1);
    lay->addWidget(m_boxMethod,        1, 2);
    lay->addWidget(m_boxRocketBox,     1, 3);
    lay->addWidget(m_lblTimeLbl,       1, 4);
    lay->addWidget(startButton,        1, 5);
    lay->addWidget(addAsteroidsButton, 2, 1);
    lay->addWidget(advanceRocket,      2, 3);
}


//  transfers data through the signals to space scene
void FindTrajectoryWidget::findTrajectory() {
    QMap<QString, QString> path;
    path["Start"]  = "Earth";
    path["End"]    = m_boxEndPos->currentText();
    path["Method"] = m_boxMethod->currentText();
    path["Date"]   = m_currentDate.toString("dd.MM.yyyy");
    path["Rocket"] = m_boxRocketBox->currentText();

    emit startButtonPressed(path);
}

// opens the Rocket Dialog window
void FindTrajectoryWidget::openRocketDialog() {
    RocketDialog* rocketDialog = new RocketDialog(m_boxRocketBox->currentIndex());
    if (rocketDialog->exec() == QDialog::Accepted) {
        QString rocket = rocketDialog->getRocketName();
        m_boxRocketBox->setCurrentText(rocket);
    }

    delete rocketDialog;
}

// add asteroids to the list of destination points
void FindTrajectoryWidget::addAsteroids(bool state) {
    m_boxEndPos->clear();

    QStringList objectList;
    objectList  << "Mercury" <<  "Venus" <<  "Mars" << "Jupiter" <<  "Saturn" << "Uranus" << "Neptune";

    if(state) {
        LoadObjects load;
        objectList = load.getNames(SpaceObjectsType::Asteroids);
    }

    m_boxEndPos->addItems(objectList);
}


// change the date on the widget
void FindTrajectoryWidget::setDate(const QDate& newDate) {
    m_currentDate = newDate;
    emit dateChanged(m_currentDate.toJulianDay());
}

void FindTrajectoryWidget::setScene(SpaceScene* scene) {
    connect(this, &FindTrajectoryWidget::dateChanged, scene, &SpaceScene::resetSimulation);
}

