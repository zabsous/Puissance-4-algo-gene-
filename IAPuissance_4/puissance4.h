#ifndef PUISSANCE4_H
#define PUISSANCE4_H

#include <QMainWindow>
#include <QObject>
#include <QWidget>
#include<iostream>
#include <QtWidgets>
#include <QIcon>
#include <QHBoxLayout>
#include <QDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QProcess>
#include "plateau.h"
#include "p4.h"
#include "Individu.h"
#include "ia.h"

//moteur du jeu et repoduis l'interface du jeu du puisance 4
class puissance4 : public QMainWindow
{
    Q_OBJECT
public:
    puissance4(QWidget *parent = nullptr);
    void startPartie(int ligne, int colonne);
    void tab_score(std::string niveau);
    void afficherInfos();
    void affichevictoire();
    void partie_perdu();
    CaseButton * colonneClicker(CaseButton* caseButton);
    void matchNul();
    bool victoire();
    void afficherVictoire(couleur _couleur);
    void interfacejouer();    
    void RecommencerPartie();
    CaseButton *caseChoisit(int colonne);

    ~puissance4();

public slots:
    void onLeftClick(CaseButton* caseButton);  // Le slot prend un pointeur vers CaseButton
    void choixMode3(int coups, Individu parf,p4 tab);
    void choixMode5(int coups, Individu parf,p4 tab);

private:
    QVBoxLayout * _generallayout;
    QVBoxLayout * _layoutVertical;
    plateau * _plat = nullptr;
    int _choixMode;
    IA * _IAjoueur = nullptr;
    int _joueur = 1;
};

#endif
