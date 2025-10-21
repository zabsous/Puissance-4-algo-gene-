#include "ia.h"

int IA::numero() const
{
    return _numero;
}

void IA::setNumero(int newNumero)
{
    _numero = newNumero;
}

// Constructeur d'une IA
IA::IA(plateau *plateau, int numero)
    : _plateau(plateau), _numero(numero)
{
    // Donne le numéro et la couleur de l'adversaire
    _advairsaireNumero = (_numero == 1) ? 2 : 1;
    _maCouleur = (_numero == 1) ? couleur::rouge : couleur::jaune;
    _adversaireCouleur = (_numero == 1) ? couleur::jaune : couleur::rouge;
}

//Vérifie si on peut joueur dans la colonne
bool IA::estColonneJouable(int colonne)
{
    return _plateau->getButton(0, colonne)->numeroOccupe() == 0;
}

//Trouve l'endroit où il existe deux menaces, donc deux possibilités de victoire
int IA::trouverDoubleMenace(int joueur) {
    for (int j = 0; j < _plateau->colonne(); j++) {
        int ligne = ligneDisponible(j);
        if (ligne == -1) continue; //si la colonne est pleine ou non

        _plateau->getButton(ligne, j)->setNumeroOccupe(joueur); //simule le coup
        int count = 0; //compte le nombre de menaces

        for (int c = 0; c < _plateau->colonne(); c++) {
            int l = ligneDisponible(c);
            if (l == -1) continue; //si la colonne est pleine ou non

            _plateau->getButton(l, c)->setNumeroOccupe(joueur); //simule le coup
            if (_plateau->victoire()) count++; //augmente le nombre de menaces s'il existe une victoire
            _plateau->getButton(l, c)->setNumeroOccupe(0); //annule la simulation du coup
        }
        //annule la simulation du coup
        _plateau->getButton(ligne, j)->setNumeroOccupe(0);

        if (count >= 2 && !sucide(joueur, j)) return j; //s'il existe deux menaces on retourne cette colonne
    }

    return -1;
}

// Fonction qui vérifie si une victoire existe
bool IA::victoire(int i, int j, int joueur)
{
            // Vérification horizontale (→)
            if (j <= _plateau->colonne() - 4 &&
                _plateau->getButton(i, j+1) && _plateau->getButton(i, j+1)->numeroOccupe() == joueur &&
                _plateau->getButton(i, j+2) && _plateau->getButton(i, j+2)->numeroOccupe() == joueur &&
                _plateau->getButton(i, j+3) && _plateau->getButton(i, j+3)->numeroOccupe() == joueur) {
                return true;
            }

            // Vérification horizontale (<-)
            if (j - 3 >= 0 &&
                _plateau->getButton(i, j-1) && _plateau->getButton(i, j-1)->numeroOccupe() == joueur &&
                _plateau->getButton(i, j-2) && _plateau->getButton(i, j-2)->numeroOccupe() == joueur &&
                _plateau->getButton(i, j-3) && _plateau->getButton(i, j-3)->numeroOccupe() == joueur) {
                return true;
            }

            // Vérification verticale (↓)
            if (i <= _plateau->colonne() - 4 &&
                _plateau->getButton(i+1, j) && _plateau->getButton(i+1, j)->numeroOccupe() == joueur &&
                _plateau->getButton(i+2, j) && _plateau->getButton(i+2, j)->numeroOccupe() == joueur &&
                _plateau->getButton(i+3, j) && _plateau->getButton(i+3, j)->numeroOccupe() == joueur) {
                return true;
            }

            // Vérification diagonale principale (\)
            if (i <= _plateau->colonne() - 4 && j <= _plateau->colonne() - 4 &&
                _plateau->getButton(i+1, j+1) && _plateau->getButton(i+1, j+1)->numeroOccupe() == joueur &&
                _plateau->getButton(i+2, j+2) && _plateau->getButton(i+2, j+2)->numeroOccupe() == joueur &&
                _plateau->getButton(i+3, j+3) && _plateau->getButton(i+3, j+3)->numeroOccupe() == joueur) {
                return true;
            }

            // Vérification diagonale principale (\)
            if (i - 3 >=0 && j - 3 >= 0 &&
                _plateau->getButton(i-1, j-1) && _plateau->getButton(i-1, j-1)->numeroOccupe() == joueur &&
                _plateau->getButton(i-2, j-2) && _plateau->getButton(i-2, j-2)->numeroOccupe() == joueur &&
                _plateau->getButton(i-3, j-3) && _plateau->getButton(i-3, j-3)->numeroOccupe() == joueur) {
                return true;
            }

            // Vérification diagonale secondaire (/)
            if (i >= 3 && j <= _plateau->colonne() - 4 &&
                _plateau->getButton(i-1, j+1) && _plateau->getButton(i-1, j+1)->numeroOccupe() == joueur &&
                _plateau->getButton(i-2, j+2) && _plateau->getButton(i-2, j+2)->numeroOccupe() == joueur &&
                _plateau->getButton(i-3, j+3) && _plateau->getButton(i-3, j+3)->numeroOccupe() == joueur) {
                return true;
            }

            // Vérification diagonale secondaire (/)
            if (j >= 3 && i <= _plateau->colonne() - 4 &&
                _plateau->getButton(i+1, j-1) && _plateau->getButton(i+1, j-1)->numeroOccupe() == joueur &&
                _plateau->getButton(i+2, j-2) && _plateau->getButton(i+2, j-2)->numeroOccupe() == joueur &&
                _plateau->getButton(i+3, j-3) && _plateau->getButton(i+3, j-3)->numeroOccupe() == joueur) {
                return true;
            }
    return false;
}

//Regarde si un coup gagnant existe pour le joueur
int IA::trouver_coup_gagnant(int joueur) {
    for (int j = 0; j < _plateau->ligne(); j++) {
        for (int i = _plateau->ligne() - 1; i >= 0; --i) {  // Parcours de la colonne de bas en haut
            if (_plateau->getButton(i,j)->numeroOccupe() == 0) {  // On trouve une case vide
                _plateau->getButton(i,j)->setNumeroOccupe(joueur);
                if (victoire(i, j, joueur)) {  // Vérifier si ce coup mène à la victoire
                   _plateau->getButton(i,j)->setNumeroOccupe(0);  // Annuler le coup simulé
                    return j;  // Retourner la colonne où jouer
                }
                _plateau->getButton(i,j)->setNumeroOccupe(0);  // Annuler le coup simulé si ce n'est pas gagnant
                break;  // Passer à la colonne suivante si le coup n'est pas gagnant
            }
        }
    }
    return -1;  // Aucun coup gagnant trouvé
}

//Vérifie si la colonne est pleine
int IA::ligneDisponible(int col) {
    for (int i = _plateau->ligne() - 1; i >= 0; i--) {
        if (_plateau->getButton(i,col)->numeroOccupe() == 0)
            return i;
    }
    return -1;
}

// Détecte s'il existe un endroit où il y a 4 pions qui peut être alignés
int IA::detecter_fourchette(int joueur) {
    int menace[7] = {0}; // nombre de menaces potentielles par colonne

    for (int i = 0; i < _plateau->ligne(); ++i) {
        for (int j = 0; j < _plateau->ligne(); ++j) {
            // Vérifie motif horizontal: 2 2 0 2
            if (j + 3 < _plateau->ligne()) {
                if (_plateau->getButton(i,j)->numeroOccupe() == _advairsaireNumero &&
                    _plateau->getButton(i,j+1)->numeroOccupe() == _advairsaireNumero &&
                    _plateau->getButton(i,j+2)->numeroOccupe() == 0 &&
                    _plateau->getButton(i,j+3)->numeroOccupe() == _advairsaireNumero) {

                    int l = ligneDisponible(j+2);
                    if (l == i) menace[j+2]++;
                }

                // Vérifie motif: 2 0 2 2
                if (_plateau->getButton(i,j)->numeroOccupe() == _advairsaireNumero &&
                    _plateau->getButton(i,j+1)->numeroOccupe() == 0 &&
                    _plateau->getButton(i,j+2)->numeroOccupe() == _advairsaireNumero &&
                    _plateau->getButton(i,j+3)->numeroOccupe() == _advairsaireNumero) {

                    int l = ligneDisponible(j+1);
                    if (l == i) menace[j+1]++;
                }
            }

            // Diagonale principale
            if (i + 3 < _plateau->ligne() && j + 3 < _plateau->colonne()) {
                if (_plateau->getButton(i,j)->numeroOccupe() == joueur &&
                    _plateau->getButton(i+1,j+1)->numeroOccupe() == joueur &&
                    _plateau->getButton(i+2,j+2)->numeroOccupe() == 0 &&
                    _plateau->getButton(i+3,j+3)->numeroOccupe() == joueur) {

                    if (ligneDisponible(j+2) == i+2)
                        menace[j+2]++;
                }
            }

            // Diagonale secondaire
            if (i - 3 >= 0 && j + 3 < _plateau->colonne()) {
                if (_plateau->getButton(i,j)->numeroOccupe() == joueur &&
                    _plateau->getButton(i-1,j+1)->numeroOccupe() == joueur &&
                    _plateau->getButton(i-2,j+2)->numeroOccupe() == 0 &&
                    _plateau->getButton(i-3,j+3)->numeroOccupe() == joueur) {

                    if (ligneDisponible(j+2) == i-2)
                        menace[j+2]++;
                }
            }
        }
    }

    // Cherche une colonne avec deux menaces (fourchette)
    for (int c = 0; c < _plateau->ligne(); ++c) {
        if (menace[c] >= 2 && estColonneJouable(c)) {
            return c; // On retourne cette colonne à bloquer
        }
    }

    return -1; // Pas de fourchette détectée
}


//Trouve ou il existe l'endroit où une fourchette peut se créer
int IA::trouverFourchette(int joueur) {

        //parcours tout le tableau de jeu
        for (int i = 0; i < _plateau->ligne(); i++) {
            for (int j = 0; j < _plateau->ligne(); j++) {
            if (_plateau->getButton(i,j)->numeroOccupe() != joueur) continue;  // case déjà occupée

            // Vérification horizontale direct(->)
            if ((j + 2) < _plateau->ligne() && (j - 1) >= 0 &&
                _plateau->getButton(i,j + 1)->numeroOccupe() == joueur &&
                _plateau->getButton(i,j + 2)->numeroOccupe() == 0 &&
                _plateau->getButton(i,j - 1)->numeroOccupe() == 0 ) {

                // Vérifie si les colonnes sont pleines et si on ne dépasse pas des limites du tableau de jeu
                if ((i == _plateau->ligne() - 1) || ((i + 1 <= _plateau->ligne() - 1) && (_plateau->getButton(i + 1,j + 2)->numeroOccupe() != 0) && (_plateau->getButton(i + 1, j - 1)->numeroOccupe() != 0))) {
                    return j - 1;
                }
            }

            // Vérification horizontale direct(<-)
            if ((j - 2) >= 0 && (j + 1) < _plateau->ligne() &&
                _plateau->getButton(i,j - 1)->numeroOccupe() == joueur &&
                _plateau->getButton(i,j - 2)->numeroOccupe() == 0 &&
                _plateau->getButton(i,j + 1)->numeroOccupe() == 0) {

                // Vérifie si les colonnes sont pleines et si on ne dépasse pas des limites du tableau de jeu
                if ((i == _plateau->ligne() - 1) || ((i + 1 <= _plateau->ligne() - 1) && (_plateau->getButton(i + 1,j - 2)->numeroOccupe() != 0) && (_plateau->getButton(i + 1,j + 1)->numeroOccupe() != 0))) {
                    return j + 1;
                }
            }

            // Vérification diagonale principale (\)
            if ((i + 2) < _plateau->ligne() && (j + 2) < _plateau->ligne() && (i - 1) >= 0 && (j - 1) >= 0 &&
                _plateau->getButton(i + 1,j + 1)->numeroOccupe() == joueur &&
                _plateau->getButton(i + 2,j + 2)->numeroOccupe() == 0 &&
                _plateau->getButton(i - 1,j - 1)->numeroOccupe() == 0 ) {

                // Vérifie si les colonnes sont pleines et si on ne dépasse pas des limites du tableau de jeu
                if (((i + 3) <= _plateau->ligne() - 1) && (_plateau->getButton(i + 3,j + 2)->numeroOccupe() != 0) && (_plateau->getButton(i,j - 1)->numeroOccupe() != 0)) {
                    return j - 1;
                }
                return j - 1;
            }

            // Vérification diagonale secondaire (/)
            if ((i + 1) < _plateau->ligne() && (j + 2) < _plateau->ligne() && (i - 2) >= 0 && (j - 1) >= 0 &&
                _plateau->getButton(i - 1,j + 1)->numeroOccupe() == joueur &&
                _plateau->getButton(i - 2,j + 2)->numeroOccupe() == 0 &&
                _plateau->getButton(i + 1,j - 1)->numeroOccupe() == 0  ) {

                // Vérifie si les colonnes sont pleines et si on ne dépasse pas des limites du tableau de jeu
                if (((i + 3) <= _plateau->ligne() - 1) && (_plateau->getButton(i + 3,j + 2)->numeroOccupe() != 0) && (_plateau->getButton(i,j - 1)->numeroOccupe() != 0)) {
                    return j - 1;
                }
                return j - 1;
            }
        }
    }

    return -1;  // Aucune fourchette trouvée
}

//Fonction qui trouve l'endroit où une victoire peut être créée grâce a un coup forcé
int IA::trouver_coups_gagnant_forcer(int joueur){
        for (int j = 0; j < _plateau->ligne(); j++) {
        for (int i = _plateau->ligne() - 1; i >= 0; --i) {  // Parcours de la colonne de bas en haut
            if (_plateau->getButton(i,j)->numeroOccupe() == 0) {  // On trouve une case vide
                _plateau->getButton(i,j)->setNumeroOccupe(joueur);  // Simuler le coup

                // regarde s'il existe un coup gagnant
                int coup_gagnant = trouver_coup_gagnant(joueur);
                if (coup_gagnant != -1){
                    for(int k = _plateau->ligne() - 1; k >= 0; --k){
                        if(_plateau->getButton(k,coup_gagnant)->numeroOccupe() == 0){ //vérification pour s'assurer qu'il n'y a rien dans la case
                            _plateau->getButton(k,coup_gagnant)->setNumeroOccupe(_advairsaireNumero); //simulation du coup gagnant contrer
                            int coup_gagnant1 = trouver_coup_gagnant(joueur); //on regarde maintenant s'il existe un autre coup gagnant sur le coup que mon adversaire a mis
                            _plateau->getButton(k,coup_gagnant)->setNumeroOccupe(0); // on annule la simulation du coup de mon adversaire
                            if (coup_gagnant1 != -1){ //vérifie s'il y a un coups gagnant apres le coups jouer de mon adversaire
                                _plateau->getButton(i,j)->setNumeroOccupe(0); // on annule la simulation du coups du début
                                return j; // retourne la colonne où il existe un coup gagnant forcé
                            }
                            break;
                        }
                    }
                }
            _plateau->getButton(i,j)->setNumeroOccupe(0); // on annule la simulation du coups du début
            break;
            }
        }
    }
    return -1;  // Aucun coup gagnant trouvé
}

// Fonction intermédiaire pour vérifier si le motif correspond à ce que l'on cherche, c'est-à-dire a deux pions collés et une case vide
int IA::verifieMotif(int i1, int j1, int i2, int j2, int i3, int j3, int joueur) {
    int n = _plateau->ligne();

    //regarde si les coordonnées sont à l'intérieur du plateau de jeu
    if (i1 < 0 || i1 >= n || j1 < 0 || j1 >= n) return -1;
    if (i2 < 0 || i2 >= n || j2 < 0 || j2 >= n) return -1;
    if (i3 < 0 || i3 >= n || j3 < 0 || j3 >= n) return -1;

    //récupération du numéro du joueur
    int occ1 = _plateau->getButton(i1,j1)->numeroOccupe();
    int occ2 = _plateau->getButton(i2,j2)->numeroOccupe();
    int occ3 = _plateau->getButton(i3,j3)->numeroOccupe();

    int count_joueur = (occ1 == joueur) + (occ2 == joueur) + (occ3 == joueur);
    int count_vide = (occ1 == 0) + (occ2 == 0) + (occ3 == 0);

    // On cherche exactement deux pions du joueur et une case vide
    if (count_joueur == 2 && count_vide == 1) {
        if (occ1 == 0 && ligneDisponible(j1) == i1) return j1;
        if (occ2 == 0 && ligneDisponible(j2) == i2) return j2;
        if (occ3 == 0 && ligneDisponible(j3) == i3) return j3;
    }
    return -1;
   }


// Fonction qui permet de bloquer l'avancée de l'adversaire
int IA::coupsBloquer(int joueur) {
    int n = _plateau->ligne();

    //parcours du plateau de jeu
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (_plateau->getButton(i,j)->numeroOccupe() != joueur) continue; //ignore les cases où le joueur n'est pas présent

            // Liste des motifs à tester
            int motifs[][6] = {
                // Horizontaux
                {0, +2, 0, 0, 0, +1},
                {0, -2, 0, 0, 0, -1},

                // Verticaux
                {+1, 0, 0, 0, -1, 0},

                // Diagonales ↘︎ et ↙︎
                {+1, +1, 0, 0, +2, +2},
                {+1, +1, 0, 0, -1, -1},
                {-1, -1, 0, 0, +1, +1},
                {-1, -1, 0, 0, -2, -2},
                {+2, +2, 0, 0, +1, +1},
                {-2, -2, 0, 0, -1, -1},

                // Diagonales opposées
                {+1, -1, 0, 0, +2, -2},
                {+1, -1, 0, 0, -1, +1},
                {-1, +1, 0, 0, +1, -1},
                {-1, +1, 0, 0, -2, +2},
                {+2, -2, 0, 0, +1, -1},
                {-2, +2, 0, 0, -1, +1}
            };

            //teste tous les motifs
            for (const auto& motif : motifs) {
                int col = verifieMotif(i + motif[0], j + motif[1],
                                       i + motif[2], j + motif[3],
                                       i + motif[4], j + motif[5],
                                       joueur);
                if (col != -1) return col; // la colonne où le motif existe
            }
        }
    }

    return -1; // Aucun coup à bloquer trouvé
}

// Fonction qui tente d'anticper les mencaes qui pourraient arriver
int IA::anticiperMenace(int joueur){

    //parcours du plateau de jeu
    for (int j = 0; j < _plateau->colonne(); j++) {
        for (int i = _plateau->ligne() - 1; i >= 0; --i) {  // Parcours de la colonne de bas en haut
            if (_plateau->getButton(i,j)->numeroOccupe() == 0) { //regarde si la case est vide pour pouvoir simuler un coup
                _plateau->getButton(i,j)->setNumeroOccupe(joueur); // Simule le coup pour l'IA

                //liste de motifs
                int motifs[][6] = {
                    // Horizontaux
                    {0, -1, 0, -2, 0, -3},
                    {0, +1, 0, -2, 0, -1},
                    {0, +1, 0, +2, 0, +3},
                    {0, -1, 0, +2, 0, +1},

                    // Verticaux
                    {+1, 0, 0, 0, -1, 0},

                    // Diagonales ↘︎ et ↙︎
                    {+1, +1, +3, +3, +2, +2},
                    {-1, -1, -3, -3, -2, -2},
                    {-1, -1, +2, 2, +1, +1},
                    {+1, +1, -1, -1, -2, -2},

                    // Diagonales opposées
                    {+1, -1, +3, -3, +2, -2},
                    {+1, -1, -1, +1, -2, +2},
                    {-1, +1, +1, -1, -2, +2},
                    {-1, +1, -3, +3, -2, +2},
                };

                bool menaceTrouvee = false; // booleen qui vérifie s'il existe une menace

                //vérifie s'il existe un motif
                for (const auto& motif : motifs) {
                    int col = verifieMotif(i + motif[0], j + motif[1],
                                           i + motif[2], j + motif[3],
                                           i + motif[4], j + motif[5],
                                           joueur);
                    if (col != -1){
                        menaceTrouvee = true; // Menace trouvée, on continue à vérifier mais on ne bloque pas tout de suite
                    }

                // Si une menace a été détectée mais qu'il n'est pas encore vraiment critique (par exemple, seulement 2 jetons), alors on ajuste
                if (menaceTrouvee) {
                    if (estMenaceImminente(i, j, joueur)) { //si il existe une menace serieuse
                        _plateau->getButton(i,j)->setNumeroOccupe(0); // annule la simulation
                        return col;
                    }

                }
            }

                _plateau->getButton(i,j)->setNumeroOccupe(0); // reset après simulation
            }
        }
    }
    return -1;  // Aucun coup menaçant trouvé
}

// Fonction qui vérifie si la menace est vraiment imminente (3 jetons contre 2)
bool IA::estMenaceImminente(int i, int j, int joueur) {
    // On considère l'adversaire comme étant l'opposant
    int adversaire = (joueur == 1) ? 2 : 1;  // Si joueur = 1, l'adversaire est le joueur 2, et vice-versa

    // Liste des directions à vérifier : horizontale, verticale, et diagonales.
    int directions[4][4][2] = {
        // Horizontale
        {{0, -1}, {0, 1}, {0, 2}, {0, 3}},
        // Verticale
        {{-1, 0}, {1, 0}, {2, 0}, {3, 0}},
        // Diagonale ↘︎
        {{-1, -1}, {1, 1}, {2, 2}, {3, 3}},
        // Diagonale ↙︎
        {{-1, 1}, {1, -1}, {2, -2}, {3, -3}}
    };

    // Vérification de chaque direction
    for (int d = 0; d < 4; ++d) {
        int compteAdversaire = 0; // compteur d'adversaire
        int compteVide = 0; // compteur case vide

        // On regarde sur 4 cases dans chaque direction
        for (int k = 0; k < 4; ++k) {
            int ni = i + directions[d][k][0];
            int nj = j + directions[d][k][1];

            // Vérifier si les indices sont valides
            if (ni >= 0 && ni < _plateau->ligne() && nj >= 0 && nj < _plateau->colonne()) {
                int caseOccupee = _plateau->getButton(ni, nj)->numeroOccupe(); //recupere le numero du joueur a la case (ni,nj) (coordonée)
                if (caseOccupee == adversaire) { //si ce numero correspond a celui de l'adversaire
                    compteAdversaire++; //augmente le compteur d'adversaire
                } else if (caseOccupee == 0) { //si la case est vide
                    compteVide++; //augmente le compteur de case vide
                }
            }
        }

        // Si on trouve 2 jetons de l'adversaire et 1 case vide, c'est une menace imminente
        if (compteAdversaire == 3 && compteVide == 1) {
            return true;  // La menace est imminente, l'adversaire peut gagner en jouant ici.
        }
    }

    return false;  // Aucune menace imminente n'a été trouvée
}


// Regarde si le coup joué provoque une victoire de l'adversaire
bool IA::sucide(int joueur, int j){ // j == a la colonne jouée par l'ia
    for(int i = _plateau->ligne() - 1; i >= 0; i--){
        if(_plateau->getButton(i,j)->numeroOccupe() == 0){ // regarde la case où le coup va être joué
            _plateau->getButton(i,j)->setNumeroOccupe(joueur); //simule le coup
            int coup_gagnant = trouver_coup_gagnant(_advairsaireNumero); //regarde s'il y a un coup gagnant pour l'adversaire
            _plateau->getButton(i,j)->setNumeroOccupe(0); //annule la simulation le coup
            if (coup_gagnant != -1) return true; //s'il y a une victoire pour l'adversaire juste après le coup alors on return true car c'est un "sucide" (coup qui nous fait perdre)
            break;
        }
    }
    return false; // si on n'a pas trouver de coup gagnant pour l'adversaire, alors on peut jouer le coup
}

// Permet à l'ia de choisir quelle colonne jouer; elle suit une stratégie étape par étape avec un ordre de priorité
int IA::choisirColonne()
{
    int lignes = _plateau->ligne();
    int colonnes = _plateau->colonne();

        // Priorité 1 : Si l'IA peut gagner immédiatement, jouer ce coup
        int coup_gagnant = trouver_coup_gagnant(_numero);
        if (coup_gagnant != -1) return coup_gagnant;

        // Priorité 2 : Si l'adversaire peut gagner, bloquer ce coup
        int coup_bloquant = trouver_coup_gagnant(_advairsaireNumero);
        if (coup_bloquant != -1) return coup_bloquant;

        // Priorité 3 : Empêcher la création de fourchettes par l'adversaire
        int coup_blocage_fourchette = detecter_fourchette(_advairsaireNumero);
        if (coup_blocage_fourchette != -1) return coup_blocage_fourchette;

        // Priorité 4 : anticpe les prochaine menace de l'adversaire
        int menace_adv = anticiperMenace(_advairsaireNumero);
        if (menace_adv != -1 && !sucide(_numero, menace_adv)) {
            return menace_adv;
        }

        // Priorité 5 : Si l'IA peut empêcher une fourchette de l'adversaire
        int coup_blocage_fourchette2 = trouverFourchette(_advairsaireNumero);
        if (coup_blocage_fourchette2 != -1 && !sucide(_numero, coup_blocage_fourchette2)) {
            return coup_blocage_fourchette2;
        }

        // Priorité 6 : Si l'IA peut empêcher un coup forcer de l'adversiare
        int coup_forcer_advers = trouver_coups_gagnant_forcer(_advairsaireNumero);
        if (coup_forcer_advers != -1 && !sucide(_numero, coup_forcer_advers)) {
            return coup_forcer_advers;
        }

        // Priorité 7 : Empêche l'adversaire de créer une double menace
        int coupDoubleMenace = trouverDoubleMenace(_advairsaireNumero);
        if (coupDoubleMenace != -1 && !sucide(_numero, coupDoubleMenace)) {
            return coupDoubleMenace;
        }

        // Priorité 8 : D'abord, empêche l'adversaire de faire un double alignement de pion
        int col_bloquer = coupsBloquer(_advairsaireNumero);
        if (col_bloquer != -1 && !sucide(_numero, col_bloquer)) return col_bloquer;

        // Priorité 9 : Si l'IA peut créer un coups gagnant forcer, la jouer
        int coup_forcer = trouver_coups_gagnant_forcer(_numero);
        if (coup_forcer != -1 && !sucide(_numero, coup_forcer)) {
            return coup_forcer;
        }

        // Priorité 10 : Si l'IA peut créer une fouchette, la jouer
        int coup_fourchette = trouverFourchette(_numero);
        if (coup_fourchette != -1 && !sucide(_numero, coup_fourchette)) {
            return coup_fourchette;
        }

        // Priorité 10 : Si l'IA peut créer une menace, la jouer
        int anticipation = anticiperMenace(_numero);
            if (anticipation != -1 && !sucide(_numero, anticipation)) {
                return anticipation;
            }

        int n = _plateau->ligne();

        // Priorité 11 : Tente de prendre la colonne centrale (celle ci est surtout utilisé au début)
        int colonneCentrale = n / 2;
        if (_plateau->getButton(0, colonneCentrale)->numeroOccupe() == 0 &&
            !sucide(_numero, colonneCentrale)) {
            return colonneCentrale;
        }

        // Priorité 12  : Renforcer la stratégie autour d’un allié
        for (int j = 0; j < n; j++) {
            for (int i = n - 1; i >= 0; --i) {
                if (_plateau->getButton(i, j)->numeroOccupe() == 0) {
                    bool voisinAllie =
                        (j > 0 && _plateau->getButton(i, j - 1)->numeroOccupe() == _numero) ||
                        (j < n - 1 && _plateau->getButton(i, j + 1)->numeroOccupe() == _numero) ||
                        (i < n - 1 && _plateau->getButton(i + 1, j)->numeroOccupe() == _numero);

                    if (voisinAllie && !sucide(_numero, j)) {
                        return j;
                    }

                    break; // colonne partiellement vide traitée
                }
            }
        }

        // Priorité 13 : Sinon, jouer aléatoirement dans une colonne non pleine et non suicidaire dans le pire de cas
        //(mais on essaye de pas atteindre cette priorité car autant utilisé une stratégie qui sera plus utile pour gagner)
        QVector<int> colonnesDisponibles;
        for (int j = 0; j < n; ++j) {
            if (_plateau->getButton(0, j)->numeroOccupe() == 0 && !sucide(_numero, j)) {
                colonnesDisponibles.append(j);
            }
        }

        if (!colonnesDisponibles.isEmpty()) {
            int index = QRandomGenerator::global()->bounded(colonnesDisponibles.size());
            return colonnesDisponibles[index];
        }

        return -1; // Toutes les colonnes sont pleines

    return -1; // aucun coup possible
}


