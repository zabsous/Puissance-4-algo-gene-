#include "population.h"

Population::Population(int size , int pop ) : tableaux(7),best() {
    for(int i =0; i<pop;++i){
        habitant.push_back(Individu(size, 7));
    }
}


int Population::evaluerControleCentre(int coup) {
    int tmp =(tableaux.getrow() - 1);
    if (coup == 3 || coup == 2 || coup == 4) {
        return 5;  // Bonus pour jouer dans le centre
    }
    else if ( coup == 0 || coup == tmp ) {
        return -5;  // Moins de score pour jouer sur les bords
    }
    return 0;
}
int Population::coup(){
    srand (time(NULL));
    int tmp=tableaux.trouver_coup_gagnant(1);
    int tmp2=tableaux.trouver_coup_gagnant(2);
    if(tmp!=-1) {
        std::cout<<"gagnant1"<<std::endl;
        return tmp;
    }
    else if(tmp2!=-1){
        std::cout<<"gagnant2"<<std::endl;
        return tmp2;
    }
    else{
        return rand()%7;
    }
    return -1;
}
//void Population::evaluer(int coup,Individu & I,Individu & I2,int joueur){
//           int adversaire = (joueur == 1) ? 2 : 1;
//           if (tableaux.victoire(joueur)) {
//               if(adversaire==1){
//                   I.Score (-50);
//                   I2.Score(100);
//               }
//               else{
//                   I2.Score (-50);
//                   I.Score(100);
//               }
//           }
//           // Vérifier si l'adversaire gagne, et s'assurer de l'empêcher
//           if (tableaux.victoire(adversaire)){
//               if(adversaire==1){
//                   I.Score (100);
//                   I2.Score(-100);
//               }
//               else{
//                   I2.Score (100);
//                   I.Score(-100);
//               }
//            }
//           // Créer des opportunités futures (deux pions consécutifs dans une ligne)
//           I.Score(tableaux.evaluerOpportunites(joueur,coup));
//           // Contrôler le centre du plateau
//           I.Score(evaluerControleCentre(coup));
//           // Bloquer l'adversaire (empêcher les lignes ouvertes pour l'adversaire)
//           I.Score(tableaux.evaluerBlocageAdversaire(joueur, coup));
//}


int Population::roulette_wheel_selection(std::vector<Individu> pop) {
    int total_fitness = 0;
    srand (time(NULL));

    for (Individu fitness : pop) {
        total_fitness += fitness.getscore();
    }
//    std::cout<<total_fitness<<std::endl;

    double pick = rand()%total_fitness;
    double current = 0;
    for (size_t i = 0; i < pop.size(); ++i) {
        current += pop[i].getscore();
        if (current >= pick) {
            return i;
        }
    }
//    std::cout<<total_fitness<<std::endl;
    return pop.size() - 1;
}
void Population::partie(Individu & I1,Individu & I2){
    bool fin =false;
    int joueur = 1;
    int i2=0;
    int tempo;
//    std::cout<<I1.getgene().size()<<std::endl;
//    std::cout<<I2.getgene().size()<<std::endl;
    for(int i1 =0; i1< I1.getgene().size();i1++){
            bool coup_valide = false;
            bool coup_valide2 = false;
            while (!coup_valide && i1<I1.getgene().size()) {
                if(I1.getgene().at(i1)==-5) {
                    tempo=coup();
                    coup_valide=tableaux.jouer(coup(),1);
                }
                else {
                    tempo=I1.getgene().at(i1);
                    coup_valide = tableaux.jouer(I1.getgene().at(i1),1);
                }
//                    std::cout<<coup_valide<<std::endl;
                    if(!coup_valide){
                        i1++;
                    }
            }
            if(i1>=I1.getgene().size()){
                return;
            }
            evaluer(tempo,I1,I2,1);
            if (tableaux.victoire(1)) {
//                std::cout<<std::endl;
//                std::cout<<"1"<<std::endl;
//                tableaux.affiche();
//                std::cout<<I1.getscore()<<std::endl;
//                std::cout<<I2.getscore()<< "jjojjjjjjjj" <<std::endl;
//                std::cout << "Le joueur " << 1 << " a gagnÃ© !\n";
                return;
            }
            while (!coup_valide2 && i2<I2.getgene().size()) {
                if(I1.getgene().at(i1)==-5){
                    tempo=coup();
                    coup_valide2=tableaux.jouer(coup(),1);
                }
                else{
                    tempo=I1.getgene().at(i2);
                    coup_valide2 = tableaux.jouer(I2.getgene().at(i2),2);
                }
//                    std::cout<<coup_valide2<<std::endl;
                i2++;
                if(i2>=I2.getgene().size()){
                    return;
                }
            }
            evaluer(tempo,I1,I2,2);
//            std::cout<<I2.getscore()<< "jjojjjjjjjj" <<std::endl;

            if (tableaux.victoire(2)) {
//                    std::cout<<std::endl;
//                    std::cout<<"2"<<std::endl;
//                    tableaux.affiche();
//                    std::cout << "Le joueur " << 2 << " a gagnÃ© !\n";
                    return ;
            }
            else if (tableaux.egaliter()) {
//                std::cout<<std::endl;
//                tableaux.affiche();
//                std::cout << "Ã©galitÃ© personne n'a gagnÃ© !\n";
                return;
            }
            else{
                // Changer de joueur
//                std::cout<<std::endl;
//                std::cout<<"onrefait" <<std::endl;
//                tableaux.affiche();
//                std::cout<<"aller aller"<<std::endl;
            }
//        }
}
}

void Population::combat(){
   for(int i=0;i<habitant.size();i=i+2){
       if(habitant.size()-1==i){
            partie(habitant[i],habitant[0]);
       }
       else{
        partie(habitant[i],habitant[i+1]);
       }
   }
//   for(int i=0;i<habitant.size();i++){
//        std::cout<<habitant[i].getscore()<<std::endl;
//   }
}

std::vector<int> Population::selection(){
    std::vector<int> tmp;
    for(int i=0;i<habitant.size();i++){
         tmp.push_back(roulette_wheel_selection(habitant));
//         std::cout<<habitant[tmp[i]].getscore()<<std::endl;

    }

//    std::cout<<habitant[42].getscore()<<std::endl;
    return tmp;
}

std::vector<Individu> Population::croisement(std::vector<int> classement){
    std::vector<Individu> hab;
    for(int i=0;i<classement.size();i=i+2){
        std::vector <int> tmp1;
        std::vector <int> tmp2;
        int size2 =(habitant[classement[i]].getgene().size())-(habitant[classement[i]].getgene().size())*0.6;
        int size = (habitant[classement[i]].getgene().size())-size2;
        for(int j=0;j<size;j++){
                     tmp1.push_back(habitant[classement[i]].getgene()[j]);
                     tmp2.push_back(habitant[classement[i+1]].getgene()[j]);
        }
        for(int j=size;j<habitant[classement[i]].getgene().size();j++){
                     tmp1.push_back(habitant[classement[i+1]].getgene()[j]);
                     tmp2.push_back(habitant[classement[i]].getgene()[j]);
        }
        hab.push_back(Individu(tmp1));
        hab.push_back(Individu(tmp2));
    }
//    for(int i=0;i<hab.size();i++){
//         std::cout<<hab[i].getscore()<<std::endl;
//    }
//    std::cout<<hab.size()<<std::endl;
    return hab;
}

int Population::bonheur(){
    for(int i=0;i<habitant.size();i++){
        if(habitant[i].getscore()>10000){ return i;
        std::cout<<"caca"<<std::endl;}
    }
    return -1;
}


Individu Population::nvpopulation(){
    auto I= Individu(0,0);
    srand (time(NULL));
    for(int i=0;i<60;i++){
        combat();
        if(bonheur() != -1) {
             std::cout<<"i :"<<i<<std::endl;
            return habitant[bonheur()];
        }
        int m=max();
        if(habitant[m].getscore()>best.getscore()){
            best=habitant[m];
        }
        else{
            habitant[rand()%habitant.size()]=best;
        }
        std::vector<Individu> tmp=croisement(selection());
        for(int j=0;j<tmp.size();j++){
            mutation(tmp[j]);
            mutation(tmp[j]);
            mutation(tmp[j]);
        }
//        habitant=tmp;
    }
    std::cout<<",,k,k";
    return I;
}

void Population::ajouteScore(Individu & I1, Individu & I2,int score, int joueur){
    if(joueur == 1){
        I1.Score(score);
    }
    else{
        I2.Score(score);
    }
}

void Population::evaluer(int col,Individu & I1, Individu & I2, int joueur)
{
        int advairsaireNumero = (joueur == 1) ? 2 : 1;

//        std::cout<<"ici0";
        // Si l'IA peut gagner immÃ©diatement, jouer ce coup
        if (tableaux.victoire(joueur)) {
            ajouteScore(I1,I2,50,joueur);
            ajouteScore(I1,I2,-50,advairsaireNumero);
        }


        // Si l'adversaire peut gagner, bloquer ce coup
        int coup_bloquant = tableaux.bloquage_victoire_adversaire(joueur,col);
        if (coup_bloquant != -1) ajouteScore(I1,I2,coup_bloquant,joueur);


//       std::cout<<"ici2";
        // EmpÃªcher la crÃ©ation de fourchettes par l'adversaire
        int coup_blocage_fourchette = tableaux.detecter_fourchette(advairsaireNumero, col);
        if (coup_blocage_fourchette != -1)  ajouteScore(I1,I2,coup_blocage_fourchette,joueur);

//        std::cout<<"ici3";
        // Si l'IA peut crÃ©er une fourchette, la jouer
        int coup_blocage_fourchette2 = tableaux.trouverFourchette(advairsaireNumero, col);
        if (coup_blocage_fourchette2 != -1 )  ajouteScore(I1,I2,coup_blocage_fourchette2,joueur);

//        std::cout<<"ici4";
        // Si l'IA peut crÃ©er une fourchette, la jouer
        int coup_forcer_advers = tableaux.trouver_coups_gagnant_forcer(advairsaireNumero);
        if (coup_forcer_advers != -1)  ajouteScore(I1,I2,coup_forcer_advers,joueur);

//        std::cout<<"ici5";
        int coupDoubleMenace = tableaux.trouverDoubleMenace(advairsaireNumero, col);
        if (coupDoubleMenace != -1) ajouteScore(I1,I2,coupDoubleMenace,joueur);

//        std::cout<<"ici6";
        // D'abord, empÃªche l'adversaire de faire un double alignement
        int col_bloquer = tableaux.coupsBloquer(advairsaireNumero, col);
        if (col_bloquer != -1) ajouteScore(I1,I2,col_bloquer,joueur);

//        std::cout<<"ici7";
        // Si l'IA peut crÃ©er une, la jouer
        int coup_forcer = tableaux.trouver_coups_gagnant_forcer(joueur);
        if (coup_forcer != -1) ajouteScore(I1,I2,coup_forcer + 25,joueur);

//        std::cout<<"ici8";
        // Si l'IA peut crÃ©er une, la jouer
        int coup_fourchette = tableaux.trouverFourchette(joueur, col);
        if (coup_fourchette != -1)  ajouteScore(I1,I2,coup_fourchette + 25,joueur);

//        std::cout<<"ici9";
        // Tenter de prendre la colonne centrale
        int colonneCentrale = tableaux.getrow() / 2;
        if (colonneCentrale == col) ajouteScore(I1,I2,10,joueur);


}

void Population::mutation(Individu & I){
    srand (time(NULL));
    int alea = rand()%I.getgene().size();
//    while(true){
//        int tmp =coup();
//        if(I.getgene().at(alea)!=tmp){
//            I.getgene()[alea]=tmp;
//            return;
//        }
//    }
    I.getgene()[alea]=-5;

}

int Population::max(){
    int max=habitant[0].getscore();
    int k=0;
    for(int i=0;i<habitant.size();i++){
        if(max<habitant[i].getscore()-1) {max=habitant[i].getscore();
            k=i;
        }
    }
    return k;
}




