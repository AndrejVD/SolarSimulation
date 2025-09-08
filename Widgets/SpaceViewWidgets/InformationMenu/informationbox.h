#ifndef INFORMATIONBOX_H
#define INFORMATIONBOX_H

#include <QGroupBox>

class QLabel;
class QPushButton;
class Hoover;
class SpaceScene;

class InformationBox : public QWidget {
    Q_OBJECT
public:
    explicit InformationBox(QWidget* parent = nullptr);
    ~InformationBox();

    void setScene(SpaceScene* scene);

public slots:
    void setText(const QString& text);
    void findItem(const QPointF&);

    void setButtonEnable(bool);
    void setButtonDisable(bool);

private:
    QLabel*      m_pInformationLabel;
    QPushButton* m_button;
    Hoover*      m_pHoover;
};

#endif // INFORMATIONBOX_H
