#pragma once

#include "Earth.hpp"
#include "raylib.h"
#include <vector>

class Graphics {
public:
    Graphics(int largeur = 1280, int hauteur = 720, const char* titre = "EarthOrbit3D - Sim");
    ~Graphics();

    void run();

private:
    Earth terre;
    Camera3D camera;
    double tempsJours;
    std::vector<Vector3> pointsOrbite;

    void calculerOrbiteComplete();
    void update();
    void draw() const;

    Vector3 versVector3(const Vect3D& pos) const;
};