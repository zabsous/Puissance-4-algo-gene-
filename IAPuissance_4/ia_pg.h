#ifndef IA_PG_H
#define IA_PG_H

#include <iostream>
#include "case.h"

class IA_PG {
private:
    int _joueur;
public:
    IA_PG(int joueur);
    CaseButton * caseChoisit(int colonne);

};

#endif // IA_PG_H
