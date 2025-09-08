#include "trajectorystackinterface.h"

#include <QGuiApplication>
#include <QStackedWidget>
#include <QScreen>
#include <QShortcut>
#include <QVBoxLayout>
#include <QResizeEvent>

#include "trajectorywidget.h"
#include "pathinformationwidget.h"

#include "Action/Trajectory/gettrajectory.h"
#include "Space/SpaceSceneView/spacescene.h"


TrajectoryStackedInterface::TrajectoryStackedInterface(QWidget* parent)
    :  AViewInterface({0, 0, 200, 110}, parent, Qt::AlignLeft | Qt::AlignBottom)
    ,  m_pTrajectoryWidget(new FindTrajectoryWidget)
    ,  m_pPathInformation(new PathInformationWidget)
    ,  m_pStackedWidget(new QStackedWidget)
    ,  m_pScene(nullptr)
    ,  m_pTrajectory() {


    // Shortcut
    setHideShortcut(new QShortcut(Qt::Key_M, this));

    // StackedWidget Widgets
    m_pStackedWidget->addWidget(m_pTrajectoryWidget);
    m_pStackedWidget->addWidget(m_pPathInformation);

    // Connections
    connect(m_pTrajectoryWidget, &FindTrajectoryWidget::startButtonPressed,  this, &TrajectoryStackedInterface::switchToFlightWidget);
    connect(m_pPathInformation,  &PathInformationWidget::resetButtonClicked, this, &TrajectoryStackedInterface::goBack);

    connect(m_pTrajectoryWidget, &FindTrajectoryWidget::startButtonPressed,  this, [this]() {this->m_pStackedWidget->setCurrentIndex(1);});
    connect(m_pPathInformation,  &PathInformationWidget::resetButtonClicked, this, [this]() {this->m_pStackedWidget->setCurrentIndex(0);});

    // Layout
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(m_pStackedWidget);
}

void TrajectoryStackedInterface::setScene(SpaceScene* scene) {
    m_pScene = scene;
    m_pTrajectoryWidget->setScene(scene);
}

QSize TrajectoryStackedInterface::resizeInterface(QResizeEvent* event) {
    QSize newSize(event->size().width(), getSize().height());
    setSize(newSize);
    return newSize;
}

void TrajectoryStackedInterface::switchToFlightWidget(const QMap<QString, QString>& flighInfoMap) {
    m_pTrajectory = getTrajectory(flighInfoMap, m_pScene);
    connect(m_pTrajectory.get(), &AbstractTrajectoryAction::rocketPositionChanged, m_pPathInformation, &PathInformationWidget::updatePathLabel);
    m_pTrajectory->action();

    // set time to the departure date
    emit startDateSelected(m_pTrajectory->getStartDate());
    emit setInfo(m_pTrajectory->getInfo());
    emit flightStarted();
}

void TrajectoryStackedInterface::goBack() {
    QDate date = m_pTrajectory->getSearchDate();
    m_pScene->removeItem(m_pTrajectory->getRocket());
    m_pTrajectory.reset();
    m_pScene->resetSimulation(date.toJulianDay());
    emit reset();  
}
