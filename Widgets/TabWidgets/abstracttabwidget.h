#ifndef ABSTRACTTABWIDGET_H
#define ABSTRACTTABWIDGET_H

#include <QWidget>
#include "Space/SpaceSceneView/spaceview.h"
#include "Space/SpaceSceneView/spacescene.h"
#include "Widgets/SpaceViewWidgets/simulationinterface.h"

class AbstractTabWidget : public QWidget {
    Q_OBJECT
public:
    explicit AbstractTabWidget(QWidget *parent = nullptr);
    ~AbstractTabWidget() = default;

    void resizeEvent(QResizeEvent* event) override;

signals:
    void sizeChanged(QResizeEvent*);

protected:
    std::shared_ptr<SpaceScene>          m_pScene;
    std::shared_ptr<SpaceView>           m_pView;
    std::shared_ptr<SimulationInterface> m_pInterface;
};

#endif // ABSTRACTTABWIDGET_H
