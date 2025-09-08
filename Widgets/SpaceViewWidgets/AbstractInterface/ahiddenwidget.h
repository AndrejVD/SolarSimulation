#ifndef AHIDDENWIDGET_H
#define AHIDDENWIDGET_H

#include <QWidget>

class QShortcut;

class AHiddenWidget : public QWidget {
    Q_OBJECT

protected :
    enum class InterfaceStatus { Hidden = 0, Visible };

public:
    explicit AHiddenWidget(QWidget *parent = nullptr);
    virtual ~AHiddenWidget();

    bool isVisible() const;

signals:
    void accessibilityStatusChanged(bool);

public slots:
    void hideItem(bool value = true);
    void showItem(bool value = true);

    virtual void hideInterface() = 0;

protected:
    void setHideShortcut(QShortcut*);

private:
    InterfaceStatus m_eStatus;
    QShortcut*      m_pHideShortcut;
};

#endif // AHIDDENWIDGET_H
