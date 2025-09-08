#include "trajectorytabwidget.h"

#include <QVBoxLayout>

#include "Space/SpaceSceneView/spacescene.h"
#include "Space/SpaceSceneView/Settings/settings.h"
#include "Widgets/SpaceViewWidgets/simulationinterface.h"
#include "Widgets/SpaceViewWidgets/RocketPathWidget/rocketpathinterface.h"
#include "Widgets/SpaceViewWidgets/RocketPathWidget/trajectorystackinterface.h"
#include "Widgets/SpaceViewWidgets/SpeedBar/speedbarinterface.h"
#include "Widgets/SpaceViewWidgets/InformationMenu/informationmenuinterface.h"


TrajectoryTabWidget::TrajectoryTabWidget(QWidget* parent)
    : AbstractTabWidget{parent} {

    Settings settings;
    settings.Shape = OrbitShape::Circular;
    m_pScene->setSettings(&settings);


    //
    SpeedBarInterface* speedBar = new SpeedBarInterface(m_pInterface.get(), SpeedBarInterface::Calendar::Off);
    RocketPathInterface* pathWidget = new RocketPathInterface(m_pInterface.get());
    TrajectoryStackedInterface* trajectory = new TrajectoryStackedInterface(m_pInterface.get());
    InformationMenuInterface* info = new InformationMenuInterface(m_pInterface.get(),
                                                                  InformationMenuInterface::Flag_DisplaySetting | InformationMenuInterface::Flag_InformationBox);

    connect(this, &TrajectoryTabWidget::sizeChanged, speedBar, &SpeedBarInterface::calculateRect);


    //
    connect(trajectory, &TrajectoryStackedInterface::setInfo, pathWidget, &RocketPathInterface::setTrajectoryInformation);
    connect(trajectory, &TrajectoryStackedInterface::reset,   pathWidget, &RocketPathInterface::resetInfo);

    //
    connect(trajectory, &TrajectoryStackedInterface::startDateSelected, speedBar, &SpeedBarInterface::changeStartDate);
    connect(trajectory, &TrajectoryStackedInterface::reset,             speedBar, &SpeedBarInterface::hide);
    connect(trajectory, &TrajectoryStackedInterface::reset,             speedBar, &SpeedBarInterface::resetSpeedBar);
    connect(trajectory, &TrajectoryStackedInterface::flightStarted,     speedBar, &SpeedBarInterface::show);

    //
    connect(m_pView.get(), &SpaceView::leftMouseClicked, info, &InformationMenuInterface::leftMouseClicked);

    //
    m_pView->setInterface(m_pInterface.get());
    speedBar->hide();

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(m_pView.get());
}
