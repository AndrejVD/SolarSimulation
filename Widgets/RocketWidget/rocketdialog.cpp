#include "rocketdialog.h"

#include <QPushButton>
#include <QVBoxLayout>

#include "rocketinformationwidget.h"
#include "Widgets/RocketWidget/rocketimagewidget.h"
#include "Action/DataManagement/loadobjects.h"

RocketDialog::RocketDialog(int index, QWidget *pwgt)
    :  QDialog(pwgt, Qt::WindowTitleHint | Qt::WindowSystemMenuHint)
    ,  m_strCurrentRocket() {

    setFixedSize(250, 700);

    // Load rocket information data from database
    LoadObjects load;
    QStringList list = load.getNames(SpaceObjectsType::Rocket);

    QVector<QString> rocketsInformation;
    for(const auto& name : list)
        rocketsInformation.push_back(load.getInfo(SpaceObjectsType::Rocket, name));

    RocketImageWidget* rocketImage = new RocketImageWidget;
    RocketInformationWidget* rocketInfoWidget = new RocketInformationWidget(std::move(rocketsInformation), index);

    QPushButton* ok = new QPushButton("Ok");
    QPushButton* reject = new QPushButton("Reject");
    QComboBox* box = new QComboBox;

    // create rocket selection widget
    box->addItems(list);
    box->setCurrentIndex(index);

    // Connections
    connect(box, &QComboBox::currentIndexChanged, rocketImage, &RocketImageWidget::changePic);
    connect(box, &QComboBox::currentTextChanged,  this,        &RocketDialog::setRocket);

    connect(box, &QComboBox::currentIndexChanged, rocketInfoWidget, &RocketInformationWidget::updateInformation);

    connect(ok,     &QPushButton::clicked, this, &RocketDialog::accept);
    connect(reject, &QPushButton::clicked, this, &RocketDialog::reject);

    // Layout
    QGridLayout* lay = new QGridLayout(this);
    lay->addWidget(box,              0, 0, 1, 2);
    lay->addWidget(rocketImage,      1, 0, 1, 2);
    lay->addWidget(rocketInfoWidget, 2, 0, 1, 2);
    lay->addWidget(ok,               3, 0, 1, 1);
    lay->addWidget(reject,           3, 1, 1, 1);
}


// return the name of the selected rocket if ik button was pressed
QString RocketDialog::getRocketName() const {
    return m_strCurrentRocket;
}

// set current lable of the QComboBox as a current rocket
void RocketDialog::setRocket(const QString& _rocket) {
    m_strCurrentRocket = _rocket;
}

