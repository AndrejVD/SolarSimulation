#include "abstracttabwidget.h"


AbstractTabWidget::AbstractTabWidget(QWidget *parent)
    : QWidget{parent}
    , m_pScene(std::make_shared<SpaceScene>())
    , m_pView(std::make_shared<SpaceView>(m_pScene))
    , m_pInterface(std::make_shared<SimulationInterface>(m_pView.get())) {

    m_pScene->loadData();

    connect(this, &AbstractTabWidget::sizeChanged, m_pInterface.get(), &SimulationInterface::resizeInterface);
}

void AbstractTabWidget::resizeEvent(QResizeEvent* event) {
    emit sizeChanged(event);
    QWidget::resizeEvent(event);
}
