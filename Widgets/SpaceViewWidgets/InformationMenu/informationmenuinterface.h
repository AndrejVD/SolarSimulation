#ifndef INFORMATIONMENUINTERFACE_H
#define INFORMATIONMENUINTERFACE_H

#include "Widgets/SpaceViewWidgets/AbstractInterface/aviewinterface.h"

class SpaceScene;
class InformationBox;
class DisplaySetting;
class OrbitSetting;

class InformationMenuInterface : public AViewInterface {
    Q_OBJECT
public:
    enum InformationWidgetFlags {
        Flag_OrbitSetting   = 1 << 0,
        Flag_DisplaySetting = 1 << 1,
        Flag_InformationBox = 1 << 2
    };

    explicit InformationMenuInterface(QWidget *parent,
                             int Flags = Flag_OrbitSetting | Flag_DisplaySetting | Flag_InformationBox,
                             QRect rect = {-15, 0, 220, 600},
                             Qt::Alignment aligmentFlags = Qt::AlignRight | Qt::AlignVCenter);
    ~InformationMenuInterface() = default;

    void setScene(SpaceScene* scene) override;

    void keyPressed(Qt::Key) override;

signals:
    void leftMouseClicked(const QPointF&);

private:
    InformationBox* m_pInformationBox;
    DisplaySetting* m_pDisplayS;
    OrbitSetting*   m_pOrbitSettings;
};

#endif // INFORMATIONMENUINTERFACE_H
