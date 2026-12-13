#ifndef GAME_H
#define GAME_H

#include "graph.h"
#include "stack.h"

// Struktur state pemain selama simulasi berlangsung
struct PlayerState {
    Vertex* currentLocation;
    bool isProtected;         // True jika sedang berada di Safe Haven yang aktif
    int darknessExposure;     // Tingkat paparan kegelapan (0 - 100%)
    int gameOverCount;        // Jumlah kejadian Game Over
    int totalCheckpoints;     // Penghitung ID checkpoint
};

// --- Subprogram Inisialisasi & Reset Dunia Gim ---
void initWorldMap(Graph &G);
void startNewGame(Graph &G, PlayerState &P, CheckpointStack &S);

// --- Subprogram Mekanik Utama (Di Luar Operasi Primitif ADT) ---
void viewCurrentLocation(Graph G, PlayerState P);
void movePlayer(Graph &G, PlayerState &P, string destID);
void activateSafeHaven(PlayerState &P, CheckpointStack &S);
void triggerGameOver(Graph &G, PlayerState &P, CheckpointStack &S);
void viewGameStatus(Graph G, PlayerState P, CheckpointStack S);

#endif