#include "puissance4.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //Création d'une instance
    puissance4 p;

    //Affichage de la fenêtre principale
    p.show();

    return a.exec();
}
