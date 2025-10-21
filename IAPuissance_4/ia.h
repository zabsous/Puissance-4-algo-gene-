#ifndef IA_H
#define IA_H

#include "plateau.h"
#include "case.h"

class IA
{
private:
    plateau * _plateau;
    int _numero;
    int _advairsaireNumero;
    couleur _maCouleur;
    couleur _adversaireCouleur;

public:
    IA(plateau *plateau, int numero);
    int choisirColonne();
    int trouver_coup_gagnant(int joueur);
    int detecter_fourchette(int joueur);
    int trouverFourchette(int joueur);
    int verifieMotif(int i1, int j1, int i2, int j2, int im, int jm, int joueur);
    int coupsBloquer(int joueur);
    int trouver_coups_gagnant_forcer(int joueur);
    int verifieMotif2(int i1, int j1, int i2, int j2, int i3, int j3, int joueur);
    bool sucide(int joueur, int j);
    int trouverDoubleMenace(int joueur);
    int anticiperMenace(int joueur);
    int ligneDisponible(int col);
    bool estColonneJouable(int colonne);
    int numero() const;
    bool victoire(int i, int j, int joueur);
    void setNumero(int newNumero);
    bool estMenaceImminente(int i, int j, int joueur);
};

#endif // IA_H
