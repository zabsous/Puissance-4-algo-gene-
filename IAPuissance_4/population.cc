#include "population.h"

//constructeur
Population::Population(int size , int pop ) : tableaux(7),best() {
    for(int i =0; i<pop;++i){
        habitant.push_back(Individu(size, 7));
    }
}


// fonction de selection pour la prochaine generation
int Population::roulette_selection(std::vector<Individu> const & pop) {
    int total_score = 0;
    srand (time(NULL));

    for (Individu I : pop) {
        total_score += I.getscore(); // total des score de toute la population
    }

    double pick = rand()%total_score; // si pick depasser alors on choisis l'individu
    double current = 0; //score actuel
    for (size_t i = 0; i < pop.size(); ++i) {
        current += pop[i].getscore();
        if (current >= pick) {
            return i; // indici de l'individu selectionner
        }
    }
    return pop.size() - 1;  //si personne choisis on prend le derniere individu de la population
}
//fonction qui permet de lancer une partie de puissance 4 entre 2 individu et de leur attribuer un score en fonction de leur coup
void Population::partie(Individu & I1,Individu & I2){
    bool fin =false;
    int joueur = 1;
    int i2=0;
    int tempo;
    for(int i1 =0; i1< I1.getgene().size();i1++){
            bool coup_valide = false;
            bool coup_valide2 = false;
            while (!coup_valide && i1<I1.getgene().size()) {

                    tempo=I1.coup_parfait(i1,1,tableaux); // on garde en memoire le coup de I1
                    coup_valide = tableaux.jouer(I1.coup_parfait(i1,1,tableaux),1); // on joue le coup de I1 dans le puissance 4
                    if(!coup_valide){ // on s'assure que le coup de I1 etait legal
                        i1++;
                    }
            }
            if(i1>=I1.getgene().size()){ // si I1 plus aucun coup disponible on arrete la partie
                return;
            }
            evaluer(tempo,I1,I2,1); //evaluation de coup de I1
            if (tableaux.victoire(1)) { // si victoire de I1
                return;
            }
            while (!coup_valide2 && i2<I2.getgene().size()) {

                    tempo=I2.coup_parfait(i2,2,tableaux); // garde en memoire le coup I2
                    coup_valide2 = tableaux.jouer(I2.coup_parfait(i2,2,tableaux),2); //  on joue le coup de I1 dans le puissance 4
                    if(!coup_valide2){ // on s'assure que le coup de I2 etait legal
                        i2++;
                    }
                if(i2>=I2.getgene().size()){// si I1 plus aucun coup disponible on arrete la partie
                    return;
                }
            }
            evaluer(tempo,I1,I2,2);//evaluation de coup de I1

            if (tableaux.victoire(2)) { // si victoire de I2
                    return ;
            }
            else if (tableaux.egaliter()) {
                return;
            }
}
}

// fonction qui a pour but de faire combattre chaque indivdu
void Population::combat(){
   for(int i=0;i<habitant.size();i=i+2){
       if(habitant.size()-1==i){ // si la population est impaire le dernier affronteras le premier
            partie(habitant[i],habitant[0]);
       }
       else{
        partie(habitant[i],habitant[i+1]);
       }
   }
}

//permet de selection les parents de la futur génération
std::vector<int> Population::selection(){
    std::vector<int> tmp;
    for(int i=0;i<habitant.size();i++){
         tmp.push_back(roulette_selection(habitant));

    }

    return tmp;
}

// fonction qui permet de creer la nouvelle génération d'Individu
std::vector<Individu> Population::croisement(std::vector<int> const & classement){ // std::vector qui contient les indices des parents selectionner
    std::vector<Individu> hab;
    for(int i=0;i<classement.size();i=i+2){
        std::vector <int> tmp1; // les 2 nouveaux individus
        std::vector <int> tmp2;
        int size2 =(habitant[classement[i]].getgene().size())-(habitant[classement[i]].getgene().size())*0.6; // point de croisement
        int size = (habitant[classement[i]].getgene().size())-size2;
        for(int j=0;j<size;j++){ // on ajoute les genes des parents dans les enfants
                     tmp1.push_back(habitant[classement[i]].getgene()[j]);
                     tmp2.push_back(habitant[classement[i+1]].getgene()[j]);
        }
        for(int j=size;j<habitant[classement[i]].getgene().size();j++){
                     tmp1.push_back(habitant[classement[i+1]].getgene()[j]);
                     tmp2.push_back(habitant[classement[i]].getgene()[j]);
        }
        hab.push_back(Individu(tmp1)); // on ajoute les deux nouveaux individu dans le vecteur
        hab.push_back(Individu(tmp2));
    }
    return hab; // on retourne le vecteur
}

// renvoie l'indice de l'individu qui a un score suffisant pour stopper l'agoritme genetique
int Population::bonheur(){
    for(int i=0;i<habitant.size();i++){
        if(habitant[i].getscore()>200000){ return i;}
    }
    return -1;
}

// fonction qui renvoie une ia creer grace a la PG
Individu Population::nvpopulation(){
    auto I= Individu(0,0);
    srand (time(NULL));
   while(true){ // la boucle se termine seulement quand un individu satisfait la condition de bonheur
        combat();
        if(bonheur() != -1) {
            return habitant[bonheur()];
        }
        int m=max(); // permet d'avoir l'indice du meilleur individu de la generation
        if(habitant[m].getscore()>best.getscore()){ // on regarde si le meilleur de l'ancienne generation est meilleur que celui de la nouvelle generation
            best=habitant[m];
        }
        else{ // si c'est le cas on remplace un individu au hasard par le meilleur de l'ancienne generation
            habitant[rand()%habitant.size()]=best;
        }
        std::vector<Individu> tmp=croisement(selection()); // on creer une nouvelle generation
        for(int j=0;j<tmp.size();j++){ // on apllique trois mutations sur chaque individu de la nouvelle generation
            mutation(tmp[j]);
            mutation(tmp[j]);
            mutation(tmp[j]);
        }
    }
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


// fonction qui permet d'evaluer chacun des coups de nos individu durant leur partie
void Population::evaluer(int col,Individu & I1, Individu & I2, int joueur)
{
        int advairsaireNumero = (joueur == 1) ? 2 : 1;
        bool null=false;
        // Si l'IA à gagner
        if (tableaux.victoire(joueur)) {
            ajouteScore(I1,I2,50,joueur);
            ajouteScore(I1,I2,-50,advairsaireNumero);
        }


        // Si l'adversaire à gagner
        int coup_bloquant = tableaux.bloquage_victoire_adversaire(joueur,col);
        if (coup_bloquant != -1){ ajouteScore(I1,I2,coup_bloquant,joueur);
        null=true;}


        // EmpÃªcher la crÃ©ation de fourchettes par l'adversaire
        int coup_blocage_fourchette = tableaux.detecter_fourchette(advairsaireNumero, col);
        if (coup_blocage_fourchette != -1)  {ajouteScore(I1,I2,coup_blocage_fourchette,joueur);

        null=true;}

        // Si l'IA à crÃ©er une fourchette
        int coup_blocage_fourchette2 = tableaux.trouverFourchette(advairsaireNumero, col);
        if (coup_blocage_fourchette2 != -1 )  {ajouteScore(I1,I2,coup_blocage_fourchette2,joueur);
            null=true;}

        // Si l'IA à crÃ©er une fourchette
        int coup_forcer_advers = tableaux.trouver_coups_gagnant_forcer(advairsaireNumero);
        if (coup_forcer_advers != -1) { ajouteScore(I1,I2,coup_forcer_advers,joueur);
        null=true;}

        int coupDoubleMenace = tableaux.trouverDoubleMenace(advairsaireNumero, col);
        if (coupDoubleMenace != -1) {ajouteScore(I1,I2,coupDoubleMenace,joueur);
            null=true;}

        // D'abord, empÃªche l'adversaire de faire un double alignement
        int col_bloquer = tableaux.coupsBloquer(advairsaireNumero, col);
        if (col_bloquer != -1) {ajouteScore(I1,I2,col_bloquer,joueur);
        null=true;}

        // Si l'IA à crÃ©er un coup forcer
        int coup_forcer = tableaux.trouver_coups_gagnant_forcer(joueur);
        if (coup_forcer != -1) {ajouteScore(I1,I2,coup_forcer + 25,joueur);
        null=true;}

        // Si l'IA à crÃ©er une fourchette
        int coup_fourchette = tableaux.trouverFourchette(joueur, col);
        if (coup_fourchette != -1) { ajouteScore(I1,I2,coup_fourchette + 25,joueur);
            null=true;}

        // Tenter de prendre la colonne centrale
        int colonneCentrale = tableaux.getrow() / 2;
        if (colonneCentrale == col) {ajouteScore(I1,I2,10,joueur);
            null=true;}
        if (!null){
            ajouteScore(I1,I2,-100,joueur);
        }

}
// fonction qui permet de changer aleatoirement un chiffre dans le vecteur de l'individu en parametre
void Population::mutation(Individu & I){
    srand (time(NULL));
    int alea = rand()%I.getgene().size();
    I.getgene()[alea]=rand()%7;

}

//renvoie l'indice de l'indivu ayant le core maximum a l'interieur du vecteur habitant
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




