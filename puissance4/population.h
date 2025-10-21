#pragma once
#include <algorithm>

#include "Individu.h"
#include "p4.h"
class Population {
    public:
        Population(int size,int pop);
        std::vector<Individu> gethabitant(){ return habitant;}
        void mutation(Individu & I);
        void combat();
        void evaluer(int coup,Individu & I,Individu & I2,int joueur);
        int roulette_wheel_selection( std::vector<Individu> pop);
        int evaluerControleCentre(int coup);
        void partie(Individu & I1,Individu & I2);
        std::vector<int> selection();
        std::vector<Individu> croisement(std::vector<int> classement);
        std::vector<Individu> Habitant() const { return habitant;}
        void ajouteScore(Individu & I1, Individu & I2,int score, int joueur);
        Individu nvpopulation();
        int bonheur();
        int max();
        int coup();
private:
        std::vector<Individu> habitant;
        p4 tableaux;
        Individu best;
};





