#include "rocketpathinterface.h"

#include <QListWidget>
#include <QListWidgetItem>
#include <QShortcut>
#include <QTextEdit>
#include <QVBoxLayout>

RocketPathInterface::RocketPathInterface(QWidget* parent)
    : AViewInterface({0, 0, 200, 300}, parent, Qt::AlignLeft | Qt::AlignVCenter)
    , m_pPathListWidget(new QListWidget) {

    setHideShortcut(new QShortcut(Qt::Key_L, this));

    m_pPathListWidget->setFixedHeight(100);

    // display information about trajectories
    QTextEdit* textWidget = new QTextEdit;
    textWidget->setReadOnly(true);
    connect(this, &RocketPathInterface::textChanged, textWidget, &QTextEdit::setText);

    // Main Layout
    QVBoxLayout* lay = new QVBoxLayout;
    lay->addWidget(m_pPathListWidget);
    lay->addWidget(textWidget);
    setLayout(lay);

    hide();
}

void RocketPathInterface::setScene(SpaceScene *) {}

void RocketPathInterface::setTrajectoryInformation(const QMap<QString, QString>& map) {
    for (auto [key, value] : map.asKeyValueRange()) {
        m_vecPath.push_back(value);
        connect(m_pPathListWidget, &QListWidget::currentRowChanged, this, &RocketPathInterface::selectTrajectory);

        new QListWidgetItem(key, m_pPathListWidget);
    }
    show();
}

void RocketPathInterface::resetInfo() {
    m_pPathListWidget->clear();
    m_vecPath.clear();
    emit textChanged("");
    hide();
}

// Change information after swicthing to new trajectory
void RocketPathInterface::selectTrajectory(int index) {
    if(index != -1)
        emit textChanged(m_vecPath[index]);
}

