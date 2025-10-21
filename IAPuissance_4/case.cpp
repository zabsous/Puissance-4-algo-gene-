#include "case.h"
#include "qpainter.h"

bool CaseButton::decouverte() const
{
    return _decouverte;
}

void CaseButton::setDecouverte(bool newDecouverte)
{
    _decouverte = newDecouverte;
}

int CaseButton::getX() const
{
    return _x;
}

void CaseButton::setX(int newX)
{
    _x = newX;
}

int CaseButton::getY() const
{
    return _y;
}

void CaseButton::setY(int newY)
{
    _y = newY;
}


couleur CaseButton::couleurCase() const
{
    return _couleurCase;
}

void CaseButton::setCouleurCase(couleur newCouleurCase)
{
    _couleurCase = newCouleurCase;
}

int CaseButton::numeroOccupe() const
{
    return _numeroOccupe;
}

void CaseButton::setNumeroOccupe(int newNumeroOccupe)
{
    _numeroOccupe = newNumeroOccupe;
}

// Définition du constructeur
CaseButton::CaseButton(QWidget* parent)
    : QPushButton(parent), _decouverte(false){
}

// Définition du destructeur
CaseButton::~CaseButton() {
    // Pas besoin d'un code spécifique pour nettoyer car QPushButton gère sa propre destruction
}

// Fonction qui émet un signal lors d'un clic gauche sur une case
void CaseButton::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) { //vérifie si le boutton est cliqué par le clic gauche
        emit leftClicked(this); //émet un signal
    }
    QPushButton::mousePressEvent(event);
}

// Fonction qui permet de dessiner la case avec sa couleur
void CaseButton::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing); // Pour un rendu plus lisse

            // Définition des couleurs
            QColor caseColor(Qt::blue); // Fond de la grille
            QColor mineColor; // Fond de la case
            switch (_couleurCase) {
            case couleur::blanc:
                mineColor = Qt::white;
                break;
            case couleur::rouge: //joueur 1
                mineColor = Qt::red;
                break;
            case couleur::jaune: // joueur 2
                mineColor = Qt::yellow;
                break;
            }

            // Dessiner l'arrière-plan de la case
            painter.setBrush(caseColor);
            painter.setPen(Qt::NoPen);
            painter.drawRect(0, 0, width(), height());

            // Dessiner le jeton rond (cercle centré)
            int padding = 5; // Marge intérieure pour éviter que le rond touche les bords
            int diameter = width() - 2 * padding;
            int x = padding;
            int y = padding;

            painter.setBrush(mineColor);
            painter.setPen(QPen(Qt::black, 2)); // Contour noir pour le jeton
            painter.drawEllipse(x, y, diameter, diameter);
}
