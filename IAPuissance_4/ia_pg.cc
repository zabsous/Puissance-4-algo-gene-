#include "ia_pg.h"
#include "plateau.h"


IA_PG::IA_PG(int joueur)
    :_joueur(joueur){
}

CaseButton *IA_PG::caseChoisit(int colonne)
{
    std::cout<<std::endl;
    int lignes = _plateau->ligne();
    for (int row = lignes - 1; row >= 0; --row){
        if(_plateau->getButton(row, colonne)->couleurCase() == couleur::blanc){
            return _plateau->getButton(row, colonne);
        }
    }
    return nullptr;
}
