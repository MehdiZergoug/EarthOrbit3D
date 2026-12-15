#include "Earth.hpp"

// (1) Anomalie moyenne (M)
double Earth::anomalieMoyenne(const double t) const {
    // Trajectoire orbitale moyenne
    double m = std::fmod(M0_TERRE + N_TERRE * t, DEUX_PI);
    if (m < 0.0) {
        m += DEUX_PI;
    }
    return m;
}

// (2) Equation de Kepler (E)
double Earth::keplerEquation(const double m) const {
    // Approximations successives (methode de Newton) pour ajuster M
    double E = m;
    for (int i = 0; i < 4; i++) {
        double numerator = E - (E_TERRE * std::sin(E)) - m;
        double denominator = 1.0 - (E_TERRE * std::cos(E));
        E = E - (numerator / denominator);
    }
    return E;
}

// (3) Calcul de la position 3D de la Terre
Vect3D Earth::calculerPositionTerre(const double t) const {
    // Calcul de M et E avec t
    const double m = anomalieMoyenne(t);
    const double E = keplerEquation(m);

    // Position 2D dans le plan de l'ellipse
    const double xp = A_TERRE * (std::cos(E) - E_TERRE);
    const double yp = A_TERRE * std::sqrt(1.0 - (E_TERRE * E_TERRE)) * std::sin(E);

    // Rotation 3D complete vers le repere ecliptique
    Vect3D vect3D;
    vect3D.X = xp * (COS_OMEGA * COS_W - SIN_OMEGA * SIN_W * COS_I) - yp * (COS_OMEGA * SIN_W + SIN_OMEGA * COS_W * COS_I);
    vect3D.Y = xp * (SIN_OMEGA * COS_W + COS_OMEGA * SIN_W * COS_I) + yp * (COS_OMEGA * COS_W * COS_I - SIN_OMEGA * SIN_W);
    vect3D.Z = xp * (SIN_W * SIN_I) + yp * (COS_W * SIN_I);

    return vect3D;
}
