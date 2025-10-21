#pragma once
#include <vector>
#include <iostream>
#include <string>
//#include "Individu.h"

class p4{
public:
    ~p4(){
        for (auto& ligne : tab) {
                ligne.clear(); // vide chaque sous-vecteur
//                ligne.shrink_to_fit(); // optionnel, force libÃ©ration mÃ©moire
            }
//            tab.clear();           // vide le vecteur principal
            tab.shrink_to_fit();   // optionnel aussi
    };
    p4(int i);
    int getrow(){ return row;}
    int trouveligne(int col);
    void affiche();
    bool victoire(int joueur);
    bool jouer(int col, int joueur);
    bool egaliter();
    int evaluerOpportunites(int joueur ,int col);
    int evaluerBlocageAdversaire(int joueur, int col);

    //strategie evaluation
    int trouver_coup_gagnant(int joueur);
    bool estColonneJouable(int colonne);
    int detecter_fourchette(int joueur, int col);
    int trouverFourchette(int joueur, int col);
    int trouverDoubleMenace(int joueur, int col);
    int coupsBloquer(int joueur, int col);
    int trouver_coups_gagnant_forcer(int joueur);
    int verifieMotif(int i1, int j1, int i2, int j2, int im, int jm, int joueur);
    bool sucide(int joueur, int j);
    int bloquage_victoire_adversaire(int joueur, int col);

private:
    int row;
    std::vector<std::vector<int>> tab;
};
