#ifndef PLATEAU_H
#define PLATEAU_H

#include <QWidget>
#include<iostream>
#include <QtWidgets>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QRandomGenerator>
#include <QSet>
#include "case.h"

class puissance4;

//reproduis le plateau de jeu sous forme de widget
class plateau : public QWidget{
    Q_OBJECT
private:
    int _ligne;
    int _colonne;
    QVBoxLayout * _generallayout;
    QGridLayout * _grillelayout = nullptr;
    QVector<QVector<CaseButton*>> _boutton;    //grille de boutton
    puissance4 * _puissance4;

public:
    plateau(QWidget *parent,int ligne, int colonne, puissance4 * puissance4);
    ~plateau();
    CaseButton* getButton(int ligne, int colonne);
    void updatePlateau();
    int ligne() const;
    void setLigne(int newLigne);
    int colonne() const;
    bool egalité();
    void setColonne(int newColonne);
    void desactiverBoutton();
    void affichePlateauNum();
    void perdu();
    bool victoire();
    std::vector<std::vector<int>> plateauInt();
};

#endif // PLATEAU_H
