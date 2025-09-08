#ifndef HOOVER_H
#define HOOVER_H

#include <QObject>

class AbstractDrawableItem;

class Hoover : public QObject {
    Q_OBJECT
public:
    Hoover();
    ~Hoover() override = default;

public slots:
    void updatePos(const QPointF&);

signals:
    void checkData(const QPointF&, std::shared_ptr<AbstractDrawableItem>&);
    void printInfo(const QString&);

private:
    std::shared_ptr<AbstractDrawableItem> m_pLastSelected;
};

#endif // HOOVER_H
