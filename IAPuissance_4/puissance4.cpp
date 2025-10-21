#include "puissance4.h"
#include "plateau.h"
#include "population.h"
#include <QThread>

//Constructeur du puissance 4
puissance4::puissance4(QWidget *parent)
    :QMainWindow(parent){ // fenêtre principale du jeu

        //Titre de la fenêtre
        setWindowTitle(tr("Puissance 4"));
        this->layout()->setSizeConstraint(QLayout::SetFixedSize); //Contraint la fenêtre de pas s'agrandir

        setWindowIcon(QIcon(":/images/Puissance4.png")); //icone de la fenêtre

        //menu bar fichier
        QMenu * fichierMenu ;
        fichierMenu = menuBar()->addMenu(tr("Fichier"));

        //action de fichier
        QAction * recommencer_partie = new QAction(tr("Recommencer une nouvelle partie"),this);
        QAction * quitter = new QAction(tr("Quitter l'application"),this);

        fichierMenu->addAction(recommencer_partie);
        recommencer_partie->setShortcut(QKeySequence("Ctrl+O")); // crée un raccourci Ctrl+O pour recommencer une partie
        fichierMenu->addAction(quitter);
        quitter->setShortcut(QKeySequence("Ctrl+Q")); // crée un raccourci Ctrl+Q pour quitter la partie

        fichierMenu->setToolTipsVisible(true);

        //menu bar a propos
        QMenu * proposMenu;
        proposMenu = menuBar()->addMenu(tr("A Propos"));

        //action de a propos
        QAction * qtPage = new QAction(tr("À propos de Qt"),this);
        QAction * Puissance4Page = new QAction(tr("À propos du Puissance 4"),this);

        proposMenu->addAction(qtPage);
        qtPage->setShortcut(QKeySequence("Ctrl+T"));
        proposMenu->addAction(Puissance4Page);
        Puissance4Page->setShortcut(QKeySequence("Ctrl+P"));


        connect(qtPage, &QAction::triggered, this, &QApplication::aboutQt); //connect l'action a une page d'information de QtCreator
        connect(Puissance4Page, &QAction::triggered, this, &puissance4::afficherInfos); //connect l'action a un page d'information

        _generallayout = new QVBoxLayout();

        _layoutVertical = new QVBoxLayout();
        interfacejouer();
        _generallayout->addLayout(_layoutVertical);

        //creation du centralwidget
        QWidget *centralWidget = new QWidget(this);
        centralWidget->setLayout(_generallayout);
        setCentralWidget(centralWidget);

        connect(recommencer_partie, &QAction::triggered, this, &puissance4::RecommencerPartie);
        connect(quitter, &QAction::triggered, this, &exit);

}

// Permet de recommencer une partie
void puissance4::RecommencerPartie(){
    if(_plat != nullptr){
        //on supprime la grille pour pouvoir en recréer une
        _generallayout->removeWidget(_plat);
        delete _plat;
        _plat = nullptr;
    }

    //on supprime l'ia pour pouvoir en recréer une
    if(_IAjoueur != nullptr){
        delete _IAjoueur;
        _IAjoueur = nullptr;
    }
    _joueur = 1;

    //affiche l'interface de jeu
    interfacejouer();
}

//Destructeur du puissance 4
puissance4::~puissance4()
{
    // on supprime le plateau s'il existe
        if (_plat) {
            delete _plat;
        }

        // on supprime l'ia si elle existe
        if(_IAjoueur != nullptr){
            delete _IAjoueur;
        }
}

//Cette fonction est utile pour le mode ia de la programmation génétique contre ia (joueur parfait)
void puissance4::choixMode5(int coups,Individu parf,p4 tab){
    //création de l'ia avec comme numéro 2
    _IAjoueur = new IA(_plat,2);

    //initialisation du joueur 2
    if(_joueur == 2){
        int colonne = _IAjoueur->choisirColonne(); // l'ia choisit une colonne
        tab.jouer(colonne,2); // joue le coup de l'ia dans le tableau de l'ia de la programmation génétique
        CaseButton * button = caseChoisit(colonne);
        if (button) { //initialise la case choisit
            button->setNumeroOccupe(2);
            button->setCouleurCase(couleur::jaune);
            button->setDecouverte(true);
            button->setEnabled(false);
            update(); //met a jour l'affichage
        } else {
            qDebug() << "Erreur : L'IA n'a pas pu choisir de case.";
        }
        update();
    }
    else{
        //initialisation du joueur 1
        int coup=parf.coup_parfait(coups,1,tab); //donne le coup de l'ia de la programmation génétique
        coups+=1; //permet déterminer quel coup jouer dans le vecteur de l'ia de la programmation génétique
        CaseButton * button = caseChoisit(coup);
        if (button) { //initialise la case choisit
            button->setNumeroOccupe(1);
            button->setCouleurCase(couleur::rouge);
            button->setDecouverte(true);
            button->setEnabled(false);
            update();//met a jour l'affichage
        } else {
            qDebug() << "Erreur : L'IA n'a pas pu choisir de case.";
        }
        update();
    }

    _joueur = (_joueur == 1) ? 2 : 1; //on met à jour le joueur qui doit jouer

    //vérifie s'il y a une victoire
    if(victoire()){
        if(_joueur == 1){
            afficherVictoire(couleur::rouge);
        }
        else{
            afficherVictoire(couleur::jaune);
        }
        return;
    }

    //vérifie s'il y a égalité
    if(_plat->egalité()){
        matchNul();
    }

    //permet de prendre le temps pour voir chaque coup des ia
    QTimer::singleShot(1000, this, [this,  coups, parf, tab](){
           choixMode5(coups,parf,tab); //relance la fonction
    });
}

//Cette fonction est utile le mode ia (joueur parfait) contre ia de la programmation génétique
void puissance4::choixMode3(int coups,Individu parf,p4 tab){
    //création de l'ia avec comme numéro 1
    _IAjoueur = new IA(_plat,1);

    //initialisation du joueur 1
    if(_joueur == 1){
        int colonne = _IAjoueur->choisirColonne(); //l'ia choisit la colonne où elle va jouer
        tab.jouer(colonne,1); // joue le coup de l'ia dans le tableau de l'ia de la programmation génétique
        CaseButton * button = caseChoisit(colonne);
        if (button) { //initialise la case choisit
            button->setNumeroOccupe(1);
            button->setCouleurCase(couleur::rouge);
            button->setDecouverte(true);
            button->setEnabled(false);
            update();
        } else {
            qDebug() << "Erreur : L'IA n'a pas pu choisir de case.";
        }
        update();
    }
    else{
        //initialisation du joueur 2
        int coup=parf.coup_parfait(coups,2,tab); // donne le coup de l'ia de la programmation génétique
        coups+=1; // permet déterminer quel coup jouer dans le vecteur de l'ia de la programmation génétique
        CaseButton * button = caseChoisit(coup);
        if (button) {
            button->setNumeroOccupe(2);
            button->setCouleurCase(couleur::jaune);
            button->setDecouverte(true);
            button->setEnabled(false);
            update();
            _plat->affichePlateauNum();
        } else {
            qDebug() << "Erreur : L'IA n'a pas pu choisir de case.";
        }
        update();
    }

    _joueur = (_joueur == 1) ? 2 : 1; //on met à jour le joueur qui doit jouer

    //vérifie s'il y a une victoire
    if(victoire()){
        if(_joueur == 1){
            afficherVictoire(couleur::rouge);
        }
        else{
            afficherVictoire(couleur::jaune);
        }
        return;
    }

    //vérifie s'il y a égalité
    if(_plat->egalité()){
        matchNul();
    }


    //permet de prendre le temps pour voir chaque coup des ia
    QTimer::singleShot(1000, this, [this,  coups, parf, tab](){
           choixMode3(coups,parf,tab);
    });
}

//interface de début pour pouvoir lancer une partie
void puissance4::interfacejouer(){

    QLayoutItem *item;
        while ((item = _layoutVertical->takeAt(0)) != nullptr) {
            if (item->widget()) {
                delete item->widget();  // Supprimer les widgets existants
            }
            delete item;  // Supprimer l'item du layout
        }

    QLabel * label = new QLabel(tr("Entrer le nombre de colonne que vous voulez (entre 5 et 8) :"),this);
    label->setStyleSheet("font-size: 15px; font-weight: bold; color: black;");
    _layoutVertical->addWidget(label);

    QLineEdit *lineEdit = new QLineEdit(this);
    lineEdit->setValidator(new QIntValidator(5, 8, this));
    _layoutVertical->addWidget(lineEdit);

    //creation des boutons radio
    QRadioButton * choix_mode1 = new QRadioButton(tr("1. Joueur commence contre IA"),this);
    QRadioButton * choix_mode2 = new QRadioButton(tr("2. IA commence contre Joueur"),this);
    QRadioButton * choix_mode3 = new QRadioButton(tr("3. IA contre IA programmation génétique (simulation)"),this);
    QRadioButton * choix_mode4 = new QRadioButton(tr("4. Joueur contre joueur"),this);
    QRadioButton * choix_mode5 = new QRadioButton(tr("5. IA programmation génétique contre IA (simulation)"),this);

    //selectionne un par défaut facile
    choix_mode1->setChecked(true);
    _choixMode = 1;

    //ajout les widgets au layout vertical
    _layoutVertical->addWidget(choix_mode1);
    _layoutVertical->addWidget(choix_mode2);
    _layoutVertical->addWidget(choix_mode3);
    _layoutVertical->addWidget(choix_mode4);
    _layoutVertical->addWidget(choix_mode5);

    //bouton pour jouer
    QPushButton * jouer = new QPushButton(tr("Jouer"), this);
    jouer->setFixedSize(450, 50); //taille du bouton
    _layoutVertical->addWidget(jouer);

    //connect le bouton ok et creer la grille avec le niveau convenu et ensuite ferme dialog
    connect(jouer, &QPushButton::clicked, [=]()
        {
            if (!lineEdit->text().isEmpty()) {
                int ligne = lineEdit->text().toInt();
                int colonne = lineEdit->text().toInt();

                if (ligne >= 5 && ligne <= 8) { //vérifie si le chiffre est bien entre 5 et 8
                    if (choix_mode1->isChecked()) { // permet de savoir quelle mode a été cliqué
                        _choixMode = 1;
                    } else if (choix_mode2->isChecked()) {
                        _choixMode = 2;
                    } else if (choix_mode3->isChecked()) {
                        _choixMode = 3;
                    } else if (choix_mode4->isChecked()) {
                        _choixMode = 4;
                    } else if (choix_mode5->isChecked()) {
                        _choixMode = 5;
                    }
                    startPartie(ligne, colonne);  // lance la partie (même valeur pour les lignes et colonnes)

                } else {
                    QMessageBox::warning(this, "Erreur", "Veuillez entrer un nombre entre 5 et 8.");
                }
            } else {
                    QMessageBox::warning(this, "Erreur", "Veuillez entrer un nombre valide.");
                }
            });

    if(_plat != nullptr){
        //on supprime la grille pour pouvoir en recreer une
        _generallayout->removeWidget(_plat);
        delete _plat;
        _plat = nullptr;
    }

    //supprime l'ia
    if(_IAjoueur != nullptr){
        delete _IAjoueur;
        _IAjoueur = nullptr;
    }
}

//Fonction qui permet de lancer la partie
void puissance4::startPartie(int ligne, int colonne){

    //si le layout existe deja (si une partie a deja été lancer)
    if(_layoutVertical != nullptr){
        QLayoutItem * item;
                        while ((item = _layoutVertical->takeAt(0)) != nullptr) {
                            if (item->widget()) {
                                delete item->widget();  // Supprimer les widgets
                            }
                            delete item;  // Supprimer l'item lui-même
                        }
    }
        //creer la grille et l'ajoute au layout
        _plat = new plateau(this,ligne,colonne,this);
        _generallayout->addWidget(_plat);

        //creation des ia avec le numero du joueur si elle joue en premier ou non
        if(_choixMode == 1){
            _IAjoueur = new IA(_plat,2);
        }
        if(_choixMode == 2){
            _IAjoueur = new IA(_plat,1);

            //l'ia joue car l'ia commence dans ce mode
            CaseButton * button = caseChoisit(_IAjoueur->choisirColonne());
            if (button) {
                button->setNumeroOccupe(1);
                button->setCouleurCase(couleur::rouge);
                button->setDecouverte(true);
                button->setEnabled(false);
                update();
                _plat->affichePlateauNum();
                _joueur = 2;
            } else {
                qDebug() << "Erreur : L'IA n'a pas pu choisir de case.";
            }
            update();
        }

        //choix du mode 3 et 5 sont différent car c'est ia contre ia et donc on a decide de faire une fonction a part
        if(_choixMode == 3){
            Population p(50,50); // création de la population avec ca taille
            Individu parf=p.nvpopulation(); // individu parfait de la population
            auto tab=p4(_plat->ligne()); //tableau
            choixMode3(0,parf,tab); //lance le mode 3 avec comme joueur l'individu parfait de la population

        }

        if(_choixMode == 5){
            Population p(50,50);
            Individu parf=p.nvpopulation();
            auto tab=p4(_plat->ligne());
            choixMode5(0,parf,tab);//lance le mode 5

        }
}

// Affichage d'information
void puissance4::afficherInfos() {
    QMessageBox::information(this, tr("À Propos"),
                             tr("Ce Puissance 4 a été développé par DEVAUX-PELIER Baptiste et LELIEVRE Thomas.\n"));
}

// Slot pour gérer le clic gauche
void puissance4::onLeftClick(CaseButton* caseB) {
    CaseButton * caseButton = colonneClicker(caseB);
    if (!caseButton) {
            qDebug() << "Erreur: Impossible de jouer ici.";
            return;
        }
    caseButton->setDecouverte(true);
    caseButton->setEnabled(false);

    //initialise la case par rapport au joueur qui a jouer
    if(_joueur == 1){
        caseButton->setCouleurCase(couleur::rouge);
        caseButton->setNumeroOccupe(1);
        update();
        _joueur = 2;
    }
    else{
        caseButton->setNumeroOccupe(2);
        caseButton->setCouleurCase(couleur::jaune);
        update();
        _joueur = 1;
    }

    //regarde s'il ya une victoire
    if(victoire()){
        if(_joueur == 1){
            afficherVictoire(couleur::jaune);
        }
        else{
            afficherVictoire(couleur::rouge);
        }
        return;
    }

    //regarde si il y a egalite
    if(_plat->egalité()){
        matchNul();
    }

    //cela depend du mode jouer pour que l'ia joue juste apres un clique du joueur (apres que le joueur est jouer)
    if(_choixMode == 1 || _choixMode == 2){
        int numeroOccupe = 1;
        couleur couleurCase = couleur::rouge;
        //ia choisit case jouer par rapport au plateau du jeu
        CaseButton * button = caseChoisit(_IAjoueur->choisirColonne());
        if (button) {
            if(_choixMode == 1){
                couleurCase = couleur::jaune;
                numeroOccupe = 2;
            }
            button->setNumeroOccupe(numeroOccupe);
            button->setCouleurCase(couleurCase);
            button->setDecouverte(true);
            button->setEnabled(false);
            update();

            //regarde si il y a egalite
            if(_plat->egalité()){
                matchNul();
            }

            _joueur = (_joueur == 1) ? 2 : 1; //met a jour le numero du joueur qui doir jouer le prochain coup

            //regarde si il y a une victoire
            if(victoire()){
                if(_joueur == 1){
                    afficherVictoire(couleur::jaune);
                }
                else{
                    afficherVictoire(couleur::rouge);
                }
                return;
            }

        } else {
            qDebug() << "Erreur : L'IA n'a pas pu choisir de case.";
        }

    }
}

//Permet de recupérer le bouton à partir de la colonne jouer
CaseButton * puissance4::colonneClicker(CaseButton* caseButton){
    if (!_plat) {
            qDebug() << "Erreur: Plateau non initialisé";
            return nullptr;
    }
    int colonne = caseButton->getY();
    for(int i=_plat->ligne()-1; i>=0;--i){ // pacours de la colonne vers le bas pour récuperer le premier bouton qui est vide
       CaseButton * _bouttonColonne = _plat->getButton(i,colonne);
       if(!_bouttonColonne->decouverte()){
           return _bouttonColonne;
       }
    }
    return nullptr;
}


//Vérifie s'il y a une victoire
bool puissance4::victoire() {
    if (!_plat) {
        qDebug() << "Erreur: Plateau non initialisé.";
        return false;
    }

    int lignes = _plat->ligne();
    int colonnes = _plat->colonne();

    // Vérifier chaque case pour un alignement gagnant
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            CaseButton* caseActuelle = _plat->getButton(i, j);
            if (!caseActuelle || !caseActuelle->decouverte()) {
                continue; // Ignorer les cases vides
            }

            couleur couleurJoueur = caseActuelle->couleurCase();

            // Vérification horizontale (→)
            if (j <= colonnes - 4 &&
                _plat->getButton(i, j + 1) && _plat->getButton(i, j + 1)->couleurCase() == couleurJoueur &&
                _plat->getButton(i, j + 2) && _plat->getButton(i, j + 2)->couleurCase() == couleurJoueur &&
                _plat->getButton(i, j + 3) && _plat->getButton(i, j + 3)->couleurCase() == couleurJoueur) {
                return true;
            }

            // Vérification verticale (↓)
            if (i <= lignes - 4 &&
                _plat->getButton(i + 1, j) && _plat->getButton(i + 1, j)->couleurCase() == couleurJoueur &&
                _plat->getButton(i + 2, j) && _plat->getButton(i + 2, j)->couleurCase() == couleurJoueur &&
                _plat->getButton(i + 3, j) && _plat->getButton(i + 3, j)->couleurCase() == couleurJoueur) {
                return true;
            }

            // Vérification diagonale principale (\)
            if (i <= lignes - 4 && j <= colonnes - 4 &&
                _plat->getButton(i + 1, j + 1) && _plat->getButton(i + 1, j + 1)->couleurCase() == couleurJoueur &&
                _plat->getButton(i + 2, j + 2) && _plat->getButton(i + 2, j + 2)->couleurCase() == couleurJoueur &&
                _plat->getButton(i + 3, j + 3) && _plat->getButton(i + 3, j + 3)->couleurCase() == couleurJoueur) {
                return true;
            }

            // Vérification diagonale secondaire (/)
            if (i >= 3 && j <= colonnes - 4 &&
                _plat->getButton(i - 1, j + 1) && _plat->getButton(i - 1, j + 1)->couleurCase() == couleurJoueur &&
                _plat->getButton(i - 2, j + 2) && _plat->getButton(i - 2, j + 2)->couleurCase() == couleurJoueur &&
                _plat->getButton(i - 3, j + 3) && _plat->getButton(i - 3, j + 3)->couleurCase() == couleurJoueur) {
                return true;
            }
        }
    }
    return false;
}

//Affichage lors d'une victoire
void puissance4::afficherVictoire(couleur _couleur){
    _plat->desactiverBoutton(); //desactive tous les boutons
    QDialog dialog(this); //fenêtre de dialog
    dialog.setWindowTitle(tr("Victoire")); //titre de la fenêtre

    //les layouts
    QVBoxLayout *verticallayout = new QVBoxLayout(&dialog);
    QHBoxLayout *interface_layout = new QHBoxLayout();

    QLabel *labelImage = new QLabel(&dialog);
    QLabel *labelTexte = new QLabel(&dialog);

    //regarde quelle joueur a gagner pour pouvoir adapter l'affichage pour chauqe équipe
    if (_joueur == 2) {
        labelImage->setPixmap(QPixmap(":/images/drapeau_rouge.png").scaled(100, 100, Qt::KeepAspectRatio)); //image
        labelTexte->setText(tr("Les Rouges ont gagné !!!")); //texte
        labelTexte->setStyleSheet("font-size: 35px; font-weight: bold; color: red;");
    } else {
        labelImage->setPixmap(QPixmap(":/images/drapeau_jaune.png").scaled(100, 100, Qt::KeepAspectRatio));
        labelTexte->setText(tr("Les Jaunes ont gagné !!!"));
        labelTexte->setStyleSheet("font-size: 35px; font-weight: bold; color: yellow;");
    }

    interface_layout->addWidget(labelImage);
    interface_layout->addWidget(labelTexte);
    verticallayout->addLayout(interface_layout);

    QHBoxLayout *horizontallayout = new QHBoxLayout();

    //boutons
    QPushButton *ok = new QPushButton("OK", &dialog);
    QPushButton *fin = new QPushButton(tr("Fin"), &dialog);

    horizontallayout->addWidget(ok);
    horizontallayout->addWidget(fin);
    verticallayout->addLayout(horizontallayout);

    //connect le bouton pour enlevé la fenêtre de dialog et pour quitter l'appliation
    connect(ok, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(fin, &QPushButton::clicked, &dialog, &exit);

    dialog.exec();
}

void puissance4::matchNul(){
    _plat->desactiverBoutton();
    QDialog dialog(this);
    dialog.setWindowTitle(tr("Egalité"));

    QVBoxLayout *verticallayout = new QVBoxLayout(&dialog);
    QHBoxLayout *interface_layout = new QHBoxLayout();

    QLabel *labelImage = new QLabel(&dialog);
    QLabel *labelTexte = new QLabel(&dialog);

    labelImage->setPixmap(QPixmap(":/images/drapeau_blanc.png").scaled(100, 100, Qt::KeepAspectRatio));
    labelTexte->setText(tr("Egalité, personne n'a gagné !!!"));
    labelTexte->setStyleSheet("font-size: 35px; font-weight: bold; color: black;");

    interface_layout->addWidget(labelImage);
    interface_layout->addWidget(labelTexte);
    verticallayout->addLayout(interface_layout);

    QHBoxLayout *horizontallayout = new QHBoxLayout();
    QPushButton *ok = new QPushButton("OK", &dialog);
    QPushButton *fin = new QPushButton(tr("Fin"), &dialog);

    horizontallayout->addWidget(ok);
    horizontallayout->addWidget(fin);
    verticallayout->addLayout(horizontallayout);

    connect(ok, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(fin, &QPushButton::clicked, &dialog, &exit);

    dialog.exec();
}

//Récupère la case à partir de la colonne
CaseButton *puissance4::caseChoisit(int colonne)
{
    int lignes = _plat->ligne();
    for (int row = lignes - 1; row >= 0; --row){
        if(_plat->getButton(row, colonne)->couleurCase() == couleur::blanc){
            return _plat->getButton(row, colonne);
        }
    }
    return nullptr;
}
