#pragma once
#include <iostream>
#include <vector>
#include "p4.h"
// Classe permettant de représenter un individu à l'aide d'un std::vector<int>
class Individu{
    private :
        int score;
        std::vector<int> gene;
    public :
        int coup_parfait(int i,int joueur,p4  tab ) ;
        Individu(std::vector<int> const & pers);
        void Score(int tmp){score+=tmp;}
        int getscore() const{ return score;}
        std::vector<int> getgene() const { return gene ;}
        Individu(int size, int col);
        Individu(){ score =0 ;}
        void mutation();
        int coup();
};
