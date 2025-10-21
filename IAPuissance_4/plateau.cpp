#include "plateau.h"
#include "puissance4.h"

#include "case.h"

// Désactive tout les boutons du plateau de jeu
void plateau::desactiverBoutton(){
    for (int i = 0; i < _ligne; i++) { //parcours du tableau
        for (int j = 0; j < _colonne; j++) {
            _boutton[i][j]->setEnabled(false); // Désactive le bouton en (i,j)
         }
     }
}

// Désactive tout les boutons du plateau de jeu
void plateau::perdu()
{
    desactiverBoutton();
}

//Regarde s'il existe une égalité
bool plateau::egalité(){
    for (int i = 0; i < _ligne; ++i) { //parcours du tableau
        for (int j = 0; j < _colonne; ++j) {
            if(_boutton[i][j]->numeroOccupe() == 0){ // s'il existe une case qui n'est pas pleine
                return false;
            }
        }
    }
    return true; // plateau plein
}

//Regarde s'il existe une victoire
bool plateau::victoire()
{
    //parcours du plateau
    for (int i = 0; i < _ligne; ++i) {
        for (int j = 0; j < _colonne; ++j) {
            CaseButton* caseActuelle = _boutton[i][j];
            if (!caseActuelle || !caseActuelle->decouverte()) {
                continue; // Ignorer les cases vides
            }

            //récupere le numéro du joueur a cette case
            int numJoueur = caseActuelle->numeroOccupe();

            // Vérification horizontale (→)
            if (j <= _colonne - 4 &&
                _boutton[i][j+1] && _boutton[i][j+1]->numeroOccupe() == numJoueur &&
                _boutton[i][j+2] && _boutton[i][j+2]->numeroOccupe() == numJoueur &&
                _boutton[i][j+3] && _boutton[i][j+3]->numeroOccupe() == numJoueur) {
                return true;
            }

            // Vérification verticale (↓)
            if (i <= _ligne - 4 &&
                _boutton[i+1][j] && _boutton[i+1][j]->numeroOccupe() == numJoueur &&
                _boutton[i+2][j] && _boutton[i+2][j]->numeroOccupe() == numJoueur &&
                _boutton[i+3][j] && _boutton[i+3][j]->numeroOccupe() == numJoueur) {
                return true;
            }

            // Vérification diagonale principale (\)
            if (i <= _ligne - 4 && j <= _colonne - 4 &&
                _boutton[i+1][j+1] && _boutton[i+1][j+1]->numeroOccupe() == numJoueur &&
                _boutton[i+2][j+2] && _boutton[i+2][j+2]->numeroOccupe() == numJoueur &&
                _boutton[i+3][j+3] && _boutton[i+3][j+3]->numeroOccupe() == numJoueur) {
                return true;
            }

            // Vérification diagonale secondaire (/)
            if (i >= 3 && j <= _colonne - 4 &&
                _boutton[i-1][j+1] && _boutton[i-1][j+1]->numeroOccupe() == numJoueur &&
                _boutton[i-2][j+2] && _boutton[i-2][j+2]->numeroOccupe() == numJoueur &&
                _boutton[i-3][j+3] && _boutton[i-3][j+3]->numeroOccupe() == numJoueur) {
                return true;
            }
        }
    }
    return false;
}

// Renvoie le plateau de jeu en un vecteur de vecteur de int (permet de représenter le jeu sous forme de vecteur de int)
std::vector<std::vector<int>> plateau::plateauInt()
{
    std::vector<std::vector<int>> tab;
    for (int i = 0; i < _ligne; ++i) {
        for (int j = 0; j < _colonne; ++j) {
            tab[i][j]=_boutton[i][j]->numeroOccupe();
        }
    }
    return tab;
}

// Constructeur du plateau avec son nombre de ligne et de colonne
plateau::plateau(QWidget *parent, int ligne, int colonne, puissance4 * puissance4)
    : QWidget(parent), _ligne(ligne), _colonne(colonne), _puissance4(puissance4) {

    // Initialisation du gridlayout
    _grillelayout = new QGridLayout(this);

    // Enlève les espaces entre les boutons
    _grillelayout->setSpacing(0);
    _grillelayout->setContentsMargins(0, 0, 0, 0);

    // Redimensionne la grille de boutons
    _boutton.resize(_ligne, QVector<CaseButton*>(_colonne, nullptr));

    //initialisation de chaque bouton dans le plateau
    for (int i = 0; i < _ligne; i++) {
        for (int j = 0; j < _colonne; j++) {
            CaseButton * button = new CaseButton();
            button->setX(i);
            button->setY(j);
            button->setFixedSize(100, 100);//taille du bouton

            connect(button, &CaseButton::leftClicked, _puissance4, &puissance4::onLeftClick);

            //ajoute chaque Case button dans la grille de boutons
            _grillelayout->addWidget(button, i, j);
            _boutton[i][j] = button;

        }
    }
}

//affiche le plateau de jeu dans la sortie de l'application sous forme de 0,1,2
void plateau::affichePlateauNum(){
    for (int i = 0; i < _ligne; i++) {
        for (int j = 0; j < _colonne; j++) {
            std::cout<<_boutton[i][j]->numeroOccupe()<<" ";
        }
    std::cout<<std::endl;
    }
}

// Destructeur du plateau
plateau::~plateau()
{

}

// Recupere le bouton au cordonné ligne,colonne sous forme de CaseButton
CaseButton *plateau::getButton(int ligne, int colonne)
{
    if (ligne >= 0 && ligne < _ligne && colonne >= 0 && colonne < _colonne) {
           return _boutton[ligne][colonne];  // Accéder à la case à la position donnée
       }
    return nullptr;  // Retourne nullptr si les indices sont hors des limites
}

int plateau::ligne() const { return _ligne; }
void plateau::setLigne(int newLigne) { _ligne = newLigne; }

int plateau::colonne() const { return _colonne; }
void plateau::setColonne(int newColonne) { _colonne = newColonne; }
