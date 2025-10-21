#include "Individu.h"
#include <cstdlib>

bool estvalide(int tmp){
    return true;
}

Individu::Individu(int size, int col){
    score=0;
    srand (time(NULL));
    for(int i=0 ; i <size ; ++i){
        gene.push_back(rand()%col);
//        genesource.push_back(gene.at(i));
    }

}

Individu::Individu(std::vector<int> pers){
    score=0;
//    srand (time(NULL));
    for(int i=0 ; i <pers.size() ; ++i){
        gene.push_back(pers[i]);
//        genesource.push_back(gene.at(i));
    }

}
int Individu::coup_parfait(int i,p4 tab){
    int tmp=tab.trouver_coup_gagnant(2);
    if(tmp!=-1) {
        std::cout<<"gagnant1"<<std::endl;
        return tmp;
    }
    else{
        return gene[i];
    }
}

int Individu::coup(){
     for(int i=0 ; i < gene.size() ; i++){
        if(estvalide(gene.at(i))){
            return gene.at(i);
        }
     }
     return -1;
}
