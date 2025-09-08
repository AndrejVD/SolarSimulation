#include "simulationtabwidget.h"

#include <QVBoxLayout>

#include <Widgets/SpaceViewWidgets/SpeedBar/speedbarinterface.h>
#include <Widgets/SpaceViewWidgets/InformationMenu/informationmenuinterface.h>

SimulationTabWidget::SimulationTabWidget(QWidget *parent)
    : AbstractTabWidget{parent} {

    // Interface of the Space View
    new SpeedBarInterface(m_pInterface.get());
    InformationMenuInterface* info = new InformationMenuInterface(m_pInterface.get());

    //
    connect(m_pView.get(), &SpaceView::leftMouseClicked, info, &InformationMenuInterface::leftMouseClicked);
    m_pView->setInterface(m_pInterface.get());

    // Layout
    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->addWidget(m_pView.get());
}
