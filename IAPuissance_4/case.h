#ifndef CASE_H
#define CASE_H

#include <iostream>
#include <QPushButton>
#include <QWidget>
#include <QMouseEvent>

//couleur de la case
enum class couleur
{
    blanc,
    rouge,
    jaune
};

//reproduis une case du puissance4 où chaque case est un boutton
class CaseButton : public QPushButton {
    Q_OBJECT
private:
    int _x;
    int _y;
    bool _decouverte;
    couleur _couleurCase = couleur::blanc;
    int _numeroOccupe = 0;

signals:
    void leftClicked(CaseButton* caseButton);  // Ajout du pointeur vers la case

public:

    CaseButton(QWidget* parent = nullptr);
    ~CaseButton();
    void paintEvent(QPaintEvent *);
    bool decouverte() const;
    void setDecouverte(bool newDecouverte);
    void mousePressEvent(QMouseEvent *event);
    int getX() const;
    void setX(int newX);
    int getY() const;
    void setY(int newY);
    couleur couleurCase() const;
    void setCouleurCase(couleur newCouleurCase);
    int numeroOccupe() const;
    void setNumeroOccupe(int newNumeroOccupe);
};

#endif // CASE_H
