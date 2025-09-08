#ifndef AVIEWINTERFACE_H
#define AVIEWINTERFACE_H

#include "ahiddenwidget.h"

#include <QGuiApplication>
#include <QScreen>

class SpaceScene;

class AViewInterface : public AHiddenWidget {
    Q_OBJECT

public:
    AViewInterface(const QRect& rect, QWidget *parent, Qt::Alignment flags = Qt::AlignLeft | Qt::AlignTop);
    virtual ~AViewInterface() = default;

    virtual void setScene(SpaceScene*) = 0;
    virtual QSize resizeInterface(QResizeEvent* event);

    QRect getRect() const;
    QSize getSize() const;

    void setSize(const QSize& newSize);
    void setRect(const QRect&);

    virtual void keyPressed(Qt::Key);

public slots:
    void setOn(bool value = true);
    void setOff(bool value = true);

    void calculateRect(QResizeEvent*);

private:
    QRect m_rectShift;
    QRect m_rect;
    Qt::Alignment m_eAligmentFlags;

private:
    void hideInterface() override;
    void hideInterfacePrivate(bool);
};

#endif // AVIEWINTERFACE_H
