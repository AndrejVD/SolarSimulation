QT       += core gui
QT       += sql

QMAKE_CXXFLAGS += -W3

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Action/DataManagement/loadobjects.cpp \
    Action/Trajectory/abstracttrajectoryaction.cpp \
    Action/Trajectory/biellipticaltransfer.cpp \
    Action/Trajectory/gettrajectory.cpp \
    Action/Trajectory/hohmanntransfer.cpp \
    Action/hoover.cpp \
    Action/simulatemotion.cpp \
    SolarSystem/Items/drawableitem.cpp \
    SolarSystem/Items/ellipseitem.cpp \
    SolarSystem/SpaceObjects/CelestialObjects/abstractspaceobject.cpp \
    SolarSystem/SpaceObjects/CelestialObjects/asteroid.cpp \
    SolarSystem/SpaceObjects/CelestialObjects/moon.cpp \
    SolarSystem/SpaceObjects/CelestialObjects/planet.cpp \
    SolarSystem/SpaceObjects/CelestialObjects/rocket.cpp \
    SolarSystem/SpaceObjects/CelestialObjects/star.cpp \
    SolarSystem/SpaceObjects/Trajectory/abstracttrajectory.cpp \
    SolarSystem/SpaceObjects/Trajectory/orbit.cpp \
    SolarSystem/SpaceObjects/Trajectory/trajectory.cpp \
    SolarSystem/SpaceObjects/abstractsobject.cpp \
    Space/SceneView/Optimization/drawsettings.cpp \
    Space/SceneView/Optimization/optimization.cpp \
    Space/SceneView/scene.cpp \
    Space/SceneView/scenedata.cpp \
    Space/SceneView/view.cpp \
    Space/SpaceSceneView/Settings/settings.cpp \
    Space/SpaceSceneView/spacescene.cpp \
    Space/SpaceSceneView/spaceview.cpp \
    Widgets/Load/loadwidget.cpp \
    Widgets/Load/throbber.cpp \
    Widgets/RocketWidget/rocketdialog.cpp \
    Widgets/RocketWidget/rocketimagewidget.cpp \
    Widgets/RocketWidget/rocketinformationwidget.cpp \
    Widgets/SpaceViewWidgets/AbstractInterface/ahiddenwidget.cpp \
    Widgets/SpaceViewWidgets/AbstractInterface/aviewinterface.cpp \
    Widgets/SpaceViewWidgets/InformationMenu/displaysetting.cpp \
    Widgets/SpaceViewWidgets/InformationMenu/informationbox.cpp \
    Widgets/SpaceViewWidgets/InformationMenu/informationmenuinterface.cpp \
    Widgets/SpaceViewWidgets/InformationMenu/orbitsetting.cpp \
    Widgets/SpaceViewWidgets/RocketPathWidget/pathinformationwidget.cpp \
    Widgets/SpaceViewWidgets/RocketPathWidget/rocketpathinterface.cpp \
    Widgets/SpaceViewWidgets/RocketPathWidget/trajectorystackinterface.cpp \
    Widgets/SpaceViewWidgets/RocketPathWidget/trajectorywidget.cpp \
    Widgets/SpaceViewWidgets/SpeedBar/calendar.cpp \
    Widgets/SpaceViewWidgets/SpeedBar/speedbarinterface.cpp \
    Widgets/SpaceViewWidgets/SpeedBar/stopstartbutton.cpp \
    Widgets/SpaceViewWidgets/SpeedBar/timelabel.cpp \
    Widgets/SpaceViewWidgets/simulationinterface.cpp \
    Widgets/TabWidgets/abstracttabwidget.cpp \
    Widgets/TabWidgets/simulationtabwidget.cpp \
    Widgets/TabWidgets/trajectorytabwidget.cpp \
    main.cpp \
    mainwindow.cpp \
    solarsystemdb.cpp

HEADERS += \
    Action/DataManagement/loadobjects.h \
    Action/Trajectory/abstracttrajectoryaction.h \
    Action/Trajectory/biellipticaltransfer.h \
    Action/Trajectory/gettrajectory.h \
    Action/Trajectory/hohmanntransfer.h \
    Action/hoover.h \
    Action/simulatemotion.h \
    SolarSystem/Items/drawableitem.h \
    SolarSystem/Items/ellipseitem.h \
    SolarSystem/SpaceObjects/CelestialObjects/abstractspaceobject.h \
    SolarSystem/SpaceObjects/CelestialObjects/asteroid.h \
    SolarSystem/SpaceObjects/CelestialObjects/moon.h \
    SolarSystem/SpaceObjects/CelestialObjects/planet.h \
    SolarSystem/SpaceObjects/CelestialObjects/rocket.h \
    SolarSystem/SpaceObjects/CelestialObjects/star.h \
    SolarSystem/SpaceObjects/Trajectory/abstracttrajectory.h \
    SolarSystem/SpaceObjects/Trajectory/orbit.h \
    SolarSystem/SpaceObjects/Trajectory/trajectory.h \
    SolarSystem/SpaceObjects/abstractsobject.h \
    Space/SceneView/Optimization/drawsettings.h \
    Space/SceneView/Optimization/optimization.h \
    Space/SceneView/scene.h \
    Space/SceneView/scenedata.h \
    Space/SceneView/view.h \
    Space/SpaceSceneView/Settings/settings.h \
    Space/SpaceSceneView/spacescene.h \
    Space/SpaceSceneView/spaceview.h \
    Widgets/Load/loadwidget.h \
    Widgets/Load/throbber.h \
    Widgets/RocketWidget/rocketdialog.h \
    Widgets/RocketWidget/rocketimagewidget.h \
    Widgets/RocketWidget/rocketinformationwidget.h \
    Widgets/SpaceViewWidgets/AbstractInterface/ahiddenwidget.h \
    Widgets/SpaceViewWidgets/AbstractInterface/aviewinterface.h \
    Widgets/SpaceViewWidgets/InformationMenu/displaysetting.h \
    Widgets/SpaceViewWidgets/InformationMenu/informationbox.h \
    Widgets/SpaceViewWidgets/InformationMenu/informationmenuinterface.h \
    Widgets/SpaceViewWidgets/InformationMenu/orbitsetting.h \
    Widgets/SpaceViewWidgets/RocketPathWidget/pathinformationwidget.h \
    Widgets/SpaceViewWidgets/RocketPathWidget/rocketpathinterface.h \
    Widgets/SpaceViewWidgets/RocketPathWidget/trajectorystackinterface.h \
    Widgets/SpaceViewWidgets/RocketPathWidget/trajectorywidget.h \
    Widgets/SpaceViewWidgets/SpeedBar/calendar.h \
    Widgets/SpaceViewWidgets/SpeedBar/speedbarinterface.h \
    Widgets/SpaceViewWidgets/SpeedBar/stopstartbutton.h \
    Widgets/SpaceViewWidgets/SpeedBar/timelabel.h \
    Widgets/SpaceViewWidgets/simulationinterface.h \
    Widgets/TabWidgets/abstracttabwidget.h \
    Widgets/TabWidgets/simulationtabwidget.h \
    Widgets/TabWidgets/trajectorytabwidget.h \
    constants.h \
    mainwindow.h \
    solarsystemdb.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    actions.qmodel \
    mainmenu.qmodel \
    menuwidget.qmodel \
    orbits.qmodel \
    rocketdialog.qmodel \
    scene.qmodel \
    sceneview.qmodel \
    spaceobjects.qmodel

STATECHARTS +=
