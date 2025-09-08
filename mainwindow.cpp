#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "Widgets/TabWidgets/trajectorytabwidget.h"
#include "Widgets/TabWidgets/simulationtabwidget.h"

#include <QResizeEvent>
#include <QTabWidget>
#include <Widgets/Load/loadwidget.h>

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *) {
    exit(0);
}

MainWindow::MainWindow(QWidget *parent)
    :  QMainWindow(parent)
    ,  ui(new Ui::MainWindow)  {

    LoadWidget l;
    l.show();

    ui->setupUi(this);

    setWindowState(Qt::WindowMaximized);
    setMinimumSize(QSize(690, 690));

    QTabWidget* tab = new QTabWidget;
    SimulationTabWidget* simulationWidget = new SimulationTabWidget;
    TrajectoryTabWidget* trajectoryWidget = new TrajectoryTabWidget;

    tab->addTab(simulationWidget, "Simulation");
    tab->addTab(trajectoryWidget, "Path");

    setCentralWidget(tab);
    statusBar()->hide();

    l.hide();
}




