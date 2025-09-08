#include "informationmenuinterface.h"

#include "displaysetting.h"
#include "informationbox.h"
#include "orbitsetting.h"

#include <QGuiApplication>
#include <QResizeEvent>
#include <QScreen>
#include <QShortcut>
#include <QTabWidget>
#include <QVBoxLayout>

InformationMenuInterface::InformationMenuInterface(QWidget *parent, int contentFlags, QRect rect, Qt::Alignment aligmentFlags)
    : AViewInterface(rect, parent, aligmentFlags)
    , m_pInformationBox(nullptr)
    , m_pDisplayS(nullptr)
    , m_pOrbitSettings(nullptr) {

    setHideShortcut(new QShortcut(Qt::Key_I, this));
    QTabWidget* tab = new QTabWidget;

    if(contentFlags & Flag_InformationBox) {
        m_pInformationBox = new InformationBox;
        tab->addTab(m_pInformationBox, "1");

        connect(this, &InformationMenuInterface::leftMouseClicked,  m_pInformationBox, &InformationBox::findItem);
    }

    if(contentFlags & Flag_OrbitSetting) {
        m_pOrbitSettings = new OrbitSetting;
        tab->addTab(m_pOrbitSettings, "2");
    }

    if(contentFlags & Flag_DisplaySetting) {
        m_pDisplayS = new DisplaySetting;
        tab->addTab(m_pDisplayS, "3");
    }

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(tab);
}

void InformationMenuInterface::setScene(SpaceScene *scene) {
    if(m_pInformationBox)
        m_pInformationBox->setScene(scene);

    if(m_pDisplayS)
        m_pDisplayS->setScene(scene);

    if(m_pOrbitSettings)
        m_pOrbitSettings->setScene(scene);
}

void InformationMenuInterface::keyPressed(Qt::Key key) {
    if(m_pDisplayS && !m_pDisplayS->hasFocus())
        m_pDisplayS->keyPressed(key);

    if(m_pOrbitSettings && !m_pOrbitSettings->hasFocus())
        m_pOrbitSettings->keyPressed(key);
}

