#include "speedbarinterface.h"

#include <QCommonStyle>
#include <QDate>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QPushButton>
#include <QScreen>
#include <QShortcut>

#include "Action/simulatemotion.h"
#include "stopstartbutton.h"
#include "Space/SpaceSceneView/spacescene.h"
#include "timelabel.h"

SpeedBarInterface::SpeedBarInterface(QWidget *parent, Calendar calendar)
    : AViewInterface({0, 20, 280, 40}, parent, Qt::AlignHCenter | Qt::AlignTop)
    // : AViewInterface({0, 20, 280, 40}, parent)
    , m_pSimulation(new SimulateMotion) {

    QCommonStyle styleBtn;
    QPushButton*     speedUpButton   = new QPushButton;
    QPushButton*     speedDownButton = new QPushButton;
    QPushButton*     resetButton     = new QPushButton;
    QPushButton*     reverseButton   = new QPushButton;
    StopStartButton* startButton     = new StopStartButton;

    if(calendar == Calendar::On)
        m_pTimeLabel = new TimeLabel();
    else
        m_pTimeLabel = new TimeLabel(TimeLabel::ShowDay::Show, TimeLabel::CalendarStatus::Off);

    // Shortcuts
    setHideShortcut(new QShortcut(Qt::Key_B, this));
    speedUpButton->setShortcut(Qt::Key_Right);
    speedDownButton->setShortcut(Qt::Key_Left);
    resetButton->setShortcut(Qt::Key_R);
    reverseButton->setShortcut(Qt::Key_Down);

    // Icons
    speedUpButton->setIcon(styleBtn.standardIcon(QStyle::SP_MediaSeekForward));
    speedDownButton->setIcon(styleBtn.standardIcon(QStyle::SP_MediaSeekBackward));
    resetButton->setIcon(styleBtn.standardIcon(QStyle::SP_MediaStop));
    reverseButton->setIcon(styleBtn.standardIcon(QStyle::SP_BrowserReload));

    // Connections

    connect(m_pTimeLabel,  &TimeLabel::dateChanged,      m_pSimulation, &SimulateMotion::changeDate);
    connect(m_pSimulation, &SimulateMotion::timeChanged, m_pTimeLabel,  &TimeLabel::addDays);
    connect(m_pSimulation, &SimulateMotion::dateChanged, m_pTimeLabel,  &TimeLabel::resetTime);

    connect(m_pSimulation,   &SimulateMotion::simulationBlocked,   startButton,   &StopStartButton::stopButton);
    connect(startButton,     &StopStartButton::startButtonClicked, m_pSimulation, &SimulateMotion::startSimulation);
    connect(startButton,     &StopStartButton::stopButtonClicked,  m_pSimulation, &SimulateMotion::stopSimulation);
    connect(speedUpButton,   &QPushButton::clicked,                m_pSimulation, &SimulateMotion::increaseTimeStep);
    connect(speedDownButton, &QPushButton::clicked,                m_pSimulation, &SimulateMotion::decreaseTimeStep);
    connect(resetButton,     &QPushButton::clicked,                m_pSimulation, &SimulateMotion::resetStartDate);
    connect(reverseButton,   &QPushButton::clicked,                m_pSimulation, &SimulateMotion::reverseSimulation);

    // Main Layout
    QHBoxLayout* lay = new QHBoxLayout(this);
    lay->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);
    lay->addWidget(reverseButton);
    lay->addWidget(speedDownButton);
    lay->addWidget(resetButton);
    lay->addWidget(m_pTimeLabel);
    lay->addWidget(startButton);
    lay->addWidget(speedUpButton);
}

SpeedBarInterface::~SpeedBarInterface() {
    delete m_pSimulation;
}

void SpeedBarInterface::setScene(SpaceScene* scene) {
    connect(m_pSimulation, &SimulateMotion::timeChanged, scene,         &SpaceScene::updateObjectsThread);
    connect(m_pSimulation, &SimulateMotion::dateChanged, scene,         &SpaceScene::resetSimulation);
    connect(scene,         &SpaceScene::noMoreUpdates,   m_pSimulation, &SimulateMotion::blockSimulation);
}

void SpeedBarInterface::changeStartDate(qint64 _date) {
    m_pSimulation->setStartDate(_date);
    m_pTimeLabel->setDate(QDate::fromJulianDay(_date));
}

void SpeedBarInterface::resetSpeedBar() {
    m_pSimulation->stopSimulation();
    m_pSimulation->unblockSimulation();
}

