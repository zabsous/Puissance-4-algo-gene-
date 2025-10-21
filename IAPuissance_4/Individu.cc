#include "Individu.h"
#include <cstdlib>

//constructeur
Individu::Individu(int size, int col){
    score=0;
    srand (time(NULL));// intialiser l'aleatoire
    for(int i=0 ; i <size ; ++i){
        gene.push_back(rand()%col);//ajoute un chiffre entre 0 et col-1 dans le vecteur
    }

}

//constructeur par recopie
Individu::Individu(std::vector<int> const & pers){
    score=0;
    for(int i=0 ; i <pers.size() ; ++i){
        gene.push_back(pers[i]);
    }

}
// oblige l'individu a jouer un coup si il lui permet de gagner
int Individu::coup_parfait (int i,int joueur,p4  tab) {
    int tmp=tab.trouver_coup_gagnant(joueur);// fonction qui trouve retourne la colonne ou se trouve le coup gagnant ou -1
    if(tmp!=-1) {
        return tmp;
    }
    else  {
        return gene[i];
    }
}

