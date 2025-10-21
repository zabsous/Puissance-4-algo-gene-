#include "p4.h"
#include <iostream>

p4::p4(int z){
    row=z;
    tab.resize(row, std::vector<int>(row, 0));
    for (int i = 0; i < row; i++) {
//            std::cout<<i<<std::endl;
            for (int j= 0; j< row; j ++) {
                tab[i][j] = 0;
                std::cout<<tab[i][j]<<" ";
            }
            std::cout<<std::endl;
        }
}
void p4::affiche(){
    for (int i = 0; i < row; i++) {
            for (int j= 0; j< row; j ++) {
                std::cout << tab[i][j] << " ";
            }
            std::cout << std::endl;
    }
}
bool p4::jouer(int col,int joueur) {
    if (col< 0 || col >= row) {
        std::cout << 7<<"Colonne invalide. Essayez encore.\n";
        return false;
    }
    for (int i = row - 1; i >= 0; --i) {
        if (tab[i][col] == 0) {
            tab[i][col] = joueur;
            return true;
        }
    }

//    std::cout << "Colonne pleine. Essayez une autre.\n";
    return false;
}
bool p4::victoire(int joueur){
    for (int i = 0; i < row; i++) {
            for (int j= 0; j< row; j ++) {
                if (tab[i][j] == joueur) {
                    if (j<= row - 4 &&
                        tab[i][j+ 1] == joueur &&
                        tab[i][j+ 2] == joueur &&
                        tab[i][j+ 3] == joueur) {
                        return true;
                    }
                    else if (i <= row - 4 &&
                        tab[i + 1][j] == joueur &&
                        tab[i + 2][j] == joueur &&
                        tab[i + 3][j] == joueur) {
                        return true;
                    }
                    else if (i <= row- 4 && j<= row - 4 &&
                        tab[i + 1][j+ 1] == joueur &&
                        tab[i + 2][j+ 2] == joueur &&
                        tab[i + 3][j+ 3] == joueur) {
                        return true;
                    }
                    else if (i >= 3 && j<= row - 4 &&
                        tab[i - 1][j+ 1] == joueur &&
                        tab[i - 2][j+ 2] == joueur &&
                        tab[i - 3][j+ 3] == joueur) {
                        return true;
                    }
                }
            }
        }
        return false;
}


bool p4::egaliter(){
    for (int i = 0; i < row; i++) {
            for (int j= 0; j< row; j ++) {
                if(tab[i][j]== 0){
                    return false;
                }
            }
        }
        return true;
}

int p4::trouveligne(int col){
    for (int i = row - 1; i >= 0; --i) {
        if (tab[i][col-1] == 0) {
            return tab[i][col-1];
        }
    }
    return -1;
}


int p4::evaluerOpportunites(int joueur ,int col) {
    int ligne = trouveligne(col);
    const int directions[4][2] = {
        {0, 1},   // Horizontal â†’
        {1, 0},   // Vertical â†“
        {1, 1},   // Diagonale â†˜
        {1, -1}   // Diagonale â†™
    };

    int score = 0;

    for (auto& dir : directions) {
        int dx = dir[0];
        int dy = dir[1];
        int count = 1;

        // Avant (direction +)
        for (int d = 1; d < 4; ++d) {
            int x = ligne + dx * d;
            int y = col + dy * d;
            if (x < 0 || x >= row || y < 0 || y >= row )
                break;
            if (tab[x][y] == joueur)
                count++;
            else if (tab[x][y] != joueur && tab[x][y] != 0 ){
                count--;
                break;
            }
            else
                break;
        }

        // ArriÃ¨re (direction -)
        for (int d = 1; d < 4; ++d) {
            int x = ligne - dx * d;
            int y = col - dy * d;
            if (x < 0 || x >= row || y < 0 || y >=row)
                break;
            if (tab[x][y] == joueur)
                count++;
            else if (tab[x][y] != joueur && tab[x][y] != 0 ){
                count--;
                break;
            }
            else
                break;
        }

        // Calcul du score : tu peux ajuster selon ta stratÃ©gie
        if (count >= 4)
            score += 100;
        else if (count == 3)
            score += 10;
        else if (count == 2)
            score += 3;
    }

    return score;
}

int p4::evaluerBlocageAdversaire(int joueur ,int col) {
    int adversaire = (joueur == 1) ? 2 : 1;
    int ligne = trouveligne(col);
    const int directions[4][2] = {
        {0, 1},   // Horizontal â†’
        {1, 0},   // Vertical â†“
        {1, 1},   // Diagonale â†˜
        {1, -1}   // Diagonale â†™
    };

    int score = 0;

    for (auto& dir : directions) {
        int dx = dir[0];
        int dy = dir[1];
        int count = 1;

        // Avant (direction +)
        for (int d = 1; d < 4; ++d) {
            int x = ligne + dx * d;
            int y = col + dy * d;
            if (x < 0 || x >= row || y < 0 || y >= row )
                break;
            if (tab[x][y] == adversaire)
                count++;
            else
                break;
        }

        // ArriÃ¨re (direction -)
        for (int d = 1; d < 4; ++d) {
            int x = ligne - dx * d;
            int y = col - dy * d;
            if (x < 0 || x >= row || y < 0 || y >=row)
                break;
            if (tab[x][y] == adversaire)
                count++;
            else if (tab[x][y] != adversaire && tab[x][y] != 0 ){
                count--;
                break;
            }
            else
                break;
        }
        if (score >= 10) return 50;
        if (score >= 5)  return 20;
        if (score >= 3)   return 5;
    }

    return score;
}

int p4::trouverDoubleMenace(int joueur, int col) {
        int ligne = jouer(col,joueur);
        if (ligne != 1){
        int count = 0;
        for (int c = 0; c < row; c++) {
            int l = jouer(c,joueur);
            if (l != -1){
                tab[l][c] = joueur;
                if (victoire(joueur)) count++;
                 tab[l][c] = 0;
            }
        }

        tab[ligne][col] = 0;

        if (count >= 2 && !sucide(joueur, col)) return 25;
    }
    return -1;
}

int p4::trouver_coup_gagnant(int joueur) {
    for (int j = 0; j < row; j++) {
        for (int i = row - 1; i >= 0; --i) {  // Parcours de la colonne de bas en haut
            if (tab[i][j] == 0) {  // On trouve une case vide
               tab[i][j] = joueur;
                if (victoire(joueur)) {  // VÃ©rifier si ce coup mÃ¨ne Ã  la victoire
                   tab[i][j] = 0;  // Annuler le coup simulÃ©
                    return j;  // Retourner la colonne oÃ¹ jouer
                }
                tab[i][j] = 0;  // Annuler le coup simulÃ© si ce n'est pas gagnant
                break;  // Passer Ã  la colonne suivante si le coup n'est pas gagnant
            }
        }
    }
    return -1;  // Aucun coup gagnant trouvÃ©
}

bool p4::estColonneJouable(int colonne)
{
    return tab[0][colonne] == 0;
}

int p4::detecter_fourchette(int joueur, int col) {
    int menace[7] = {0}; // nombre de menaces potentielles par colonne
    int _adversaireNumero = (joueur == 1) ? 2 : 1;

    for (int i = 0; i < row; ++i) {
            // VÃ©rifie motif horizontal: 2 2 0 2
            if (col + 3 < row) {
                if (tab[i][col] == joueur &&
                    tab[i][col+1] == joueur &&
                    tab[i][col+2] == 0 &&
                    tab[i][col+3] == joueur) {

                    int l = jouer(col+2,joueur);
                    if (l == i) menace[col+2]++;
                }

                // VÃ©rifie motif: 2 0 2 2
                if (tab[i][col] == joueur &&
                    tab[i][col+1] == 0 &&
                    tab[i][col+2] == joueur &&
                    tab[i][col+3] == joueur) {

                    int l = jouer(col+1,joueur);
                    if (l == i) menace[col+1]++;
                }
            }

            // Diagonale principale
            if (i + 3 < row && col + 3 < row) {
                if (tab[i][col] == joueur &&
                   tab[i+1][col+1] == joueur &&
                    tab[i+2][col+2] == 0 &&
                    tab[i+3][col+3] == joueur) {

                    if (jouer(col+2,joueur) == i+2)
                        menace[col+2]++;
                }
            }

            // Diagonale secondaire
            if (i - 3 >= 0 && col + 3 < row) {
                if (tab[i][col] == joueur &&
                    tab[i-1][col+1] == joueur &&
                    tab[i-2][col+2] == 0 &&
                    tab[i-3][col+3] == joueur) {

                    if (jouer(col+2,joueur) == i-2)
                        menace[col+2]++;
                }
            }
            // Tu peux ajouter ici les motifs verticaux et diagonaux similaires
        }


    // Cherche une colonne avec deux menaces (fourchette)
    for (int c = 0; c < row; ++c) {
        if (menace[c] >= 2 && estColonneJouable(c)) {
            return 25; // On retourne cette colonne Ã  bloquer
        }
    }

    return -1; // Pas de fourchette dÃ©tectÃ©e
}


//doit faire toute les diagonales
int p4::trouverFourchette(int joueur, int col) {

        for (int i = 0; i < row; i++) {

            // VÃ©rification horizontale direct(->)
            if ((col+ 2) < row && (col - 1) >= 0 &&
                tab[i][col+1] == joueur &&
                tab[i][col+2] == 0 &&
                tab[i][col-1] == 0 ) {

                //verifie si les colonnes sont pleines
                if ((i == row - 1) || ((i + 1 <= row - 1) && (tab[i+1][col+2] != 0) && (tab[i+1][col-1] != 0))) {
                    return 25;
                }
            }

            // VÃ©rification horizontale direct(<-)
            if ((col - 2) >= 0 && (col + 1) < row &&
                tab[i][col -1] == joueur &&
               tab[i][col -2] == 0 &&
                tab[i][col +1] == 0) {
                //verifie si les colonnes sont pleines
                if ((i == row - 1) || ((i + 1 <= row - 1) && (tab[i+1][col -2] != 0) && (tab[i+1][col +1] != 0))) {
                    return 25;
                }
            }

            // VÃ©rification diagonale principale (\)
            if ((i + 2) < row && (col+ 2) < row && (i - 1) >= 0 && (col- 1) >= 0 &&
                tab[i+1][col +1] == joueur &&
                tab[i+2][col +2] == 0 &&
                tab[i-1][col -1] == 0 ) {
                //verifie si les colonnes sont pleines
                if (((i + 3) <= row - 1) && (tab[i+3][col +2] != 0) && (tab[i][col -1] != 0)) {
                    return 25;
                }
                return 25;
            }

            // VÃ©rification diagonale secondaire (/)
            if ((i + 1) < row && (col+ 2) < row && (i - 2) >= 0 && (col- 1) >= 0 &&
                tab[i-1][col +1] == joueur &&
                tab[i-1][col +2] == 0 &&
                tab[i+1][col -1] == 0  ) {
                //verifie si les colonnes sont pleines
                if (((i + 3) <= row - 1) && (tab[i+3][col +2] != 0) && (tab[i][col -1] != 0)) {
                    return 25;
                }
                return 25;
            }
        }

    return -1;  // Aucune fourchette trouvÃ©e
}

int p4::verifieMotif(int i1, int j1, int i2, int j2, int im, int jm, int joueur) {
    int n = row;
    if (i1 < 0 || i1 >= n || j1 < 0 || j1 >= n) return -1;
    if (i2 < 0 || i2 >= n || j2 < 0 || j2 >= n) return -1;
    if (im < 0 || im >= n || jm < 0 || jm >= n) return -1;

    if (tab[i1][j1] == joueur &&
           tab[i2][j2] == joueur &&
           tab[im][jm] == 0) {

           int l = jouer(jm,joueur);
           if (l == im) return jm;
       }

       return -1;
   }

int p4::coupsBloquer(int joueur, int col) {
    int ligne = jouer(col, joueur) - 1 ;
    for (int i = 0; i < row; i++) {
            // Liste des motifs relatifs (deltas) à tester

            int motifs[][6] = {
                // Horizontaux
                {0, +2, ligne, col, 0, +1},
                {0, -2, ligne, col, 0, -1},

                // Verticaux
                {+1, 0, ligne, col, -1, 0},

                // Diagonales ↘︎ et ↙︎
                {+1, +1, ligne, col, +2, +2},
                {+1, +1, ligne, col, -1, -1},
                {-1, -1, ligne, col, +1, +1},
                {-1, -1, ligne, col, -2, -2},
                {+2, +2, ligne, col, +1, +1},
                {-2, -2, ligne, col, -1, -1},

                // Diagonales opposées
                {+1, -1, ligne, col, +2, -2},
                {+1, -1, ligne, col, -1, +1},
                {-1, +1, ligne, col, +1, -1},
                {-1, +1, ligne, col, -2, +2},
                {+2, -2, ligne, col, +1, -1},
                {-2, +2, ligne, col, -1, +1}
            };

            for (const auto& motif : motifs) {
                int col1 = verifieMotif(i + motif[0], col+ motif[1],
                                       i + motif[2], col+ motif[3],
                                       i + motif[4], col+ motif[5],
                                       joueur);
                if (col1 != -1) return 15;
            }
        }
    return -1; // Aucun coup à bloquer trouvé
}

int p4::bloquage_victoire_adversaire(int joueur, int col){
    int advairsaireNumero = (joueur == 1) ? 2 : 1;
    int ligne = jouer(col, joueur) - 1 ;
    int motifs[][6] = {
        // Horizontaux
        {+1, +1, +2, +2, +3, +3},
        {-1, -1, +1, +1, +2, +2},
        {+1, +1, -1, -1, -2, -2},
        {-1, -1, -2, -2, -3, -3},

        // Verticaux
        {-1, col, -2, col, -3, col},

        // Diagonales ↘︎ et ↙︎
        {+1, +1, +3, +3, +2, +2},
        {+1, +1, -1, -1, +2, +2},
        {-1, -1, -2, -2, +1, +1},
        {-1, -1, -3, -3, -2, -2},

        // Diagonales opposées
        {+1, -1, +3, -3, +2, -2},
        {+1, -1, +2, -2, -1, +1},
        {-1, +1, -2, +1, +1, -1},
        {-1, +1, -3, +3, -2, +2},
    };
    for (const auto& motif : motifs) {
        int i1 = ligne + motif[0]; int j1 = col + motif[1];
        int i2 = ligne + motif[2]; int j2 = col + motif[3];
        int im = ligne + motif[4]; int jm = col + motif[5];
        if (i1 < 0 || i1 >= row || j1 < 0 || j1 >= row) return -1;
        if (i2 < 0 || i2 >= row || j2 < 0 || j2 >= row) return -1;
        if (im < 0 || im >= row || jm < 0 || jm >= row) return -1;

        if (tab[i1][j1] == advairsaireNumero &&
               tab[i2][j2] == advairsaireNumero &&
               tab[im][jm] == advairsaireNumero) {

            return 15;
        }
    }
    return -1;

}

int p4::trouver_coups_gagnant_forcer(int joueur){
        int advairsaireNumero = (joueur == 1) ? 2 : 1;
        for (int j = 0; j < row ; j++) {
        for (int i = row - 1; i >= 0; --i) {  // Parcours de la colonne de bas en haut
            if (tab[i][j] == 0) {  // On trouve une case vide
                tab[i][j] = joueur;  // Simuler le coup

                // si le joueur a un coups gagnant l'advairsaire va le mettre dessus
                int coup_gagnant = trouver_coup_gagnant(joueur);
                if (coup_gagnant != -1){
                    for(int k = row - 1; k >= 0; --k){
                        if(tab[k][coup_gagnant] == 0){
                            tab[k][coup_gagnant] = advairsaireNumero;
                            int coup_gagnant1 = trouver_coup_gagnant(joueur);
                            tab[k][coup_gagnant] = 0;
                            if (coup_gagnant1 != -1){
                                tab[i][j] = 0;
                                return 50;
                            }
                            break;
                        }
                    }
                }
            tab[i][j] = 0;
            break;
            }
        }
    }
    return -1;  // Aucun coup gagnant trouvÃ©
}

bool p4::sucide(int joueur, int j) {
    int advairsaireNumero = (joueur == 1) ? 2 : 1;
    for (int i = row - 1; i >= 0; i--) {
        if (tab[i][j] == 0) {
            tab[i][j] = joueur; //simule le coup

            // Rechercher un coup direct gagnant pour l'adversaire aprÃ¨s ce coup
            for (int col = 0; col < row; col++) {
                for (int li = row - 1; li >= 0; li--) {
                    if (tab[li][col] == 0) {
                       tab[li][col] = advairsaireNumero;
                        bool gagne = victoire(advairsaireNumero);
                        tab[li][col] = 0;

                        if (gagne) {
                           tab[i][j] = 0; // rollback principal
                            return true;
                        }

                        break; // on teste quâ€™un seul coup par colonne
                    }
                }
            }

           tab[i][j] = 0; // rollback principal
            break;
        }
    }
    return false;
}






