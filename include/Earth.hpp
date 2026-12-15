#pragma once

#include <cmath>
#include <numbers>

/*
Structure Vecteur 3D pour les coordonnees heliocentriques ecliptiques (en UA).
*/
struct Vect3D {
    double X{};
    double Y{};
    double Z{};
};

/*
Classe modelisant la trajectoire orbitale 3D de la Terre (repere heliocentrique ecliptique).
't' represente le nombre de jours ecoules depuis le 1er janvier 2000 a 12h00 TT (J2000.0).
Inclut le calcul complet de l'inclinaison 3D (axe Z) pour pouvoir ajouter d'autres planetes.
*/
class Earth {
public:
    Earth() = default;

    // (3) Calcul de la position 3D de la Terre
    Vect3D calculerPositionTerre(double t) const;

private:
    // Constantes mathematiques
    static constexpr double PI        = std::numbers::pi;
    static constexpr double DEUX_PI   = 2.0 * PI;

    // Constantes orbitales de la Terre (J2000.0)
    static constexpr double A_TERRE     = 1.00000011;     // Demi-grand axe (UA)
    static constexpr double E_TERRE     = 0.01671022;     // Excentricite
    static constexpr double M0_TERRE    = -0.04333373;    // Anomalie moyenne a t=0 (rad)
    static constexpr double N_TERRE     = 0.017202124;    // Moyen mouvement (rad/jour)

    // Angles d'orientation 3D (en radians)
    static constexpr double I_TERRE     = 8.726646e-7;    // Inclinaison (0.00005 deg -> rad)
    static constexpr double OMEGA_TERRE = -0.19653524;    // Longitude du noeud ascendant (-11.26064 deg -> rad)
    static constexpr double W_TERRE     = 1.99330267;     // Argument du perihelie (114.20783 deg -> rad)

    // Pre-calculs trigonometriques pour rotation 3D
    static inline const double COS_OMEGA = std::cos(OMEGA_TERRE);
    static inline const double SIN_OMEGA = std::sin(OMEGA_TERRE);
    static inline const double COS_I     = std::cos(I_TERRE);
    static inline const double SIN_I     = std::sin(I_TERRE);
    static inline const double COS_W     = std::cos(W_TERRE);
    static inline const double SIN_W     = std::sin(W_TERRE);

    // (1) Anomalie moyenne (M)
    double anomalieMoyenne(double t) const;

    // (2) Equation de Kepler (E)
    double keplerEquation(double m) const;
};
