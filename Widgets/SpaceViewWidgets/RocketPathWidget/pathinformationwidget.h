#ifndef PATHINFORMATIONWIDGET_H
#define PATHINFORMATIONWIDGET_H

#include <QWidget>

class QLabel;

class PathInformationWidget : public QWidget {
    Q_OBJECT
public:
    explicit PathInformationWidget(QWidget *parent = nullptr);
    ~PathInformationWidget() = default;

public slots:
    void updatePathLabel(const QMap<char, QString>& map);

signals:
    void resetButtonClicked();

private:
    QLabel* m_lblVel;
    QLabel* m_lblDist;
};

#endif // PATHINFORMATIONWIDGET_H
