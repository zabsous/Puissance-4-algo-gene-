#pragma once
#include <iostream>
#include <vector>
#include "p4.h"

class Individu{
    private :
        int score;
        std::vector<int> gene;
//        std::vector<int> genesource;
    public :
        int coup_parfait(int i,p4 tab );
        Individu(std::vector<int> pers);
        void Score(int tmp){score+=tmp;}
        int getscore(){ return score;}
        std::vector<int> getgene(){ return gene ;}
        Individu(int size, int col);
        Individu(){ score =0 ;}
        void mutation();
        int coup();
};
