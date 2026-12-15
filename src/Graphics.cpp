#include "Graphics.hpp"
#include <cstddef>

// Position et configuration initiale de la camera et de l'orbite
Graphics::Graphics(int largeur, int hauteur, const char* titre) 
    : tempsJours(9844.0) {
    InitWindow(largeur, hauteur, titre);
    SetTargetFPS(60);

    camera = { 0 };
    camera.position = { 0.0f, 2.2f, 2.2f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    calculerOrbiteComplete();
}

Graphics::~Graphics() {
    CloseWindow();
}

Vector3 Graphics::versVector3(const Vect3D& pos) const {
    return { (float)pos.X, (float)pos.Z, (float)pos.Y };
}

// Chaque position de la terre
void Graphics::calculerOrbiteComplete() {
    pointsOrbite.reserve(366);
    for (int jour = 0; jour <= 365; jour++) {
        Vect3D pos = terre.calculerPositionTerre(tempsJours + jour);
        pointsOrbite.push_back(versVector3(pos));
    }
}

void Graphics::update() {
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        UpdateCamera(&camera, CAMERA_FREE);
    }

    tempsJours += 0.5;
}

void Graphics::draw() const {
    Vect3D posActuelle = terre.calculerPositionTerre(tempsJours);
    Vector3 posTerre3D = versVector3(posActuelle);

    BeginDrawing();
        ClearBackground(BLACK);

        BeginMode3D(camera);
            DrawGrid(10, 0.5f);
            
            DrawSphere({ 0.0f, 0.0f, 0.0f }, 0.12f, YELLOW);

            for (std::size_t i = 0; i + 1 < pointsOrbite.size(); i++) {
                DrawLine3D(pointsOrbite[i], pointsOrbite[i + 1], DARKBLUE);
            }

            DrawSphere(posTerre3D, 0.04f, SKYBLUE);
        EndMode3D();

        DrawText(TextFormat("Jour J2000 : %.1f", tempsJours), 15, 15, 20, RAYWHITE);
        DrawText(TextFormat("Pos (UA) : X=%.3f Y=%.3f Z=%.6f", posActuelle.X, posActuelle.Y, posActuelle.Z), 15, 40, 18, LIGHTGRAY);
        DrawText("Maintenir clic droit + WASD pour bouger la camera", 15, 685, 16, GRAY);
    EndDrawing();
}

void Graphics::run() {
    while (!WindowShouldClose()) {
        update();
        draw();
    }
}