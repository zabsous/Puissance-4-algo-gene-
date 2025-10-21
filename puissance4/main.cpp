#include <iostream>
#include "population.h"

bool comp(Individu lhs, Individu rhs) {
    return lhs.getscore() < rhs.getscore();
}


int main()
{
    Population p(49,50);
    Individu parf=p.nvpopulation();
    std::cout<<parf.getscore()<<"cucu"<<std::endl;
//    auto max = std::max_element(p.Habitant().begin(), p.Habitant().end(), comp);
//    std::cout<<max->getscore()<<std::endl;
    auto tmp = p4(7);
    int joueur =1;
    int i=0;
    int k;
    while(!tmp.victoire(joueur)){
        if(joueur==1){
            std::cout<<"choisis une colonne : ";
            std::cin>>k;
            tmp.jouer(k,joueur);
            if (tmp.victoire(joueur)) return 0;
            joueur=2;
        }
        else{
            tmp.jouer(parf.coup_parfait(i,tmp),joueur);
            i++;
            if (tmp.victoire(joueur)) return 0;
            joueur=1;
        }
        tmp.affiche();
        std::cout<<std::endl<<std::endl;    }
}
