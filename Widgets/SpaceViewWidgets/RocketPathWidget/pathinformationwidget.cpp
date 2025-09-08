#include "pathinformationwidget.h"

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>


PathInformationWidget::PathInformationWidget(QWidget *parent)
    :  QWidget{parent}
    ,  m_lblVel (new QLabel("0 km/s"))
    ,  m_lblDist(new QLabel("0 km"))  {

    // Labels
    QLabel* distanceToLabel    = new QLabel("Current Distance To Object :");
    QLabel* currentVelocityLbl = new QLabel("Current Velocity : ");

    // Alignment
    distanceToLabel->setAlignment(Qt::AlignRight);
    currentVelocityLbl->setAlignment(Qt::AlignRight);
    m_lblVel->setAlignment(Qt::AlignLeft);
    m_lblDist->setAlignment(Qt::AlignLeft);

    // Button
    QPushButton* resetButton = new QPushButton("Reset");
    connect(resetButton, &QPushButton::clicked, this, &PathInformationWidget::resetButtonClicked);

    // Layout
    QGridLayout* lay = new QGridLayout(this);
    lay->addWidget(distanceToLabel,     0, 0, 1, 1);
    lay->addWidget(m_lblDist,           0, 1, 1, 1);
    lay->addWidget(currentVelocityLbl,  1, 0, 1, 1);
    lay->addWidget(m_lblVel,            1, 1, 1, 1);
    lay->addWidget(resetButton,         2, 0, 1, 2);
}

// update labels on the information widget
void PathInformationWidget::updatePathLabel(const QMap<char, QString>& map) {
    m_lblDist->setText(map['d']);
    m_lblVel->setText(map['v']);
}

