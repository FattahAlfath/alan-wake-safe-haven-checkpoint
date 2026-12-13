#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include "game.h"

using namespace std;

// Helper untuk membersihkan buffer input jika pengguna memasukkan karakter non-angka
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Helper untuk mengubah input ID lokasi menjadi huruf kapital (misal "l05" -> "L05")
string toUpperCase(string str) {
    for (size_t i = 0; i < str.length(); i++) {
        str[i] = toupper(static_cast<unsigned char>(str[i]));
    }
    return str;
}

// Menampilkan ASCII World Map ringkas agar navigasi mudah dipahami di konsol
void displayAsciiMap() {
    cout << "\n==================== PETA DUNIA BRIGHT FALLS ====================\n";
    cout << " [L01] Forest Entrance\n";
    cout << "   |--- [L02] Dark Forest -------\\\n";
    cout << "   |--- [L03] Abandoned Road ----+--- [L04] Old Cabin\n";
    cout << "          |                                |\n";
    cout << "          +------> [L05] SAFE HAVEN A <----+\n";
    cout << "                     |           |\n";
    cout << "                     |     [L06] Ranger Station\n";
    cout << "                     |           |\n";
    cout << "                     +---> [L07] Abandoned Bridge\n";
    cout << "                                 |\n";
    cout << "                           [L08] SAFE HAVEN B\n";
    cout << "                                 |\n";
    cout << "                           [L09] Rocky Cliff Path\n";
    cout << "                                 |\n";
    cout << "                           [L10] SAFE HAVEN C (Lighthouse)\n";
    cout << "=================================================================\n";
}

void displayMainMenu(PlayerState P) {
    cout << "\n=================================================================\n";
    cout << "        ALAN WAKE: SAFE HAVEN & CHECKPOINT SIMULATION\n";
    cout << "=================================================================\n";
    cout << " Posisi : [" << P.currentLocation->locationID << "] "
         << P.currentLocation->locationName
         << (P.currentLocation->isSafeHaven ? " [SAFE HAVEN]" : "") << "\n";
    cout << " Cahaya : " << (P.isProtected ? "TERLINDUNGI" : "TERPAPAR")
         << " | Kegelapan: " << P.darknessExposure << "%\n";
    cout << "-----------------------------------------------------------------\n";
    cout << " 1. Start New Game (Reset Simulasi)\n";
    cout << " 2. View World Map & Adjacency List\n";
    cout << " 3. View Current Location & Neighboring Paths\n";
    cout << " 4. Move Player (Pindah Lokasi)\n";
    cout << " 5. Activate Safe Haven (Simpan Checkpoint)\n";
    cout << " 6. View Checkpoint History (Stack)\n";
    cout << " 7. Trigger Game Over (Simulasi Serangan & Respawn)\n";
    cout << " 8. View Full Game Status\n";
    cout << " 0. Exit\n";
    cout << "=================================================================\n";
    cout << " Pilih Menu [0-8]: ";
}

int main() {
    Graph worldGraph;
    CheckpointStack cpStack;
    PlayerState player;

    // Inisialisasi awal dunia gim dan mulai sesi baru
    initWorldMap(worldGraph);
    initStack(cpStack);
    startNewGame(worldGraph, player, cpStack);

    int choice = -1;
    bool running = true;

    cout << "Memulai simulasi Alan Wake: Safe Haven & Checkpoint...\n";

    while (running) {
        displayMainMenu(player);

        if (!(cin >> choice)) {
            cout << "\n[ERROR] Input tidak valid! Masukkan angka menu (0-8).\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: {
                startNewGame(worldGraph, player, cpStack);
                cout << "\n[INFO] Permainan baru dimulai! Posisi direset ke [L01] Forest Entrance.\n";
                break;
            }
            case 2: {
                displayAsciiMap();
                cout << "\n--- DETAIL ADJACENCY LIST GRAPH ---\n";
                displayAllVertices(worldGraph, player.currentLocation->locationID);
                break;
            }
            case 3: {
                cout << "\n";
                viewCurrentLocation(worldGraph, player);
                break;
            }
            case 4: {
                cout << "\nLokasi saat ini: [" << player.currentLocation->locationID << "] "
                     << player.currentLocation->locationName << "\n";
                cout << "Tujuan yang terhubung langsung:\n";
                displayAdjacentVertices(worldGraph, player.currentLocation->locationID);

                cout << "\nMasukkan ID Lokasi Tujuan (contoh: L02, atau 0 untuk batal): ";
                string targetID;
                cin >> targetID;
                targetID = toUpperCase(targetID);

                if (targetID == "0") {
                    cout << "[INFO] Perpindahan dibatalkan.\n";
                } else {
                    movePlayer(worldGraph, player, targetID);
                }
                break;
            }
            case 5: {
                activateSafeHaven(player, cpStack);
                break;
            }
            case 6: {
                cout << "\n============================================================\n";
                cout << "           RIWAYAT CHECKPOINT AKTIF (STACK LIFO)\n";
                cout << "============================================================\n";
                displayStack(cpStack);
                cout << "============================================================\n";
                break;
            }
            case 7: {
                triggerGameOver(worldGraph, player, cpStack);
                break;
            }
            case 8: {
                viewGameStatus(worldGraph, player, cpStack);
                break;
            }
            case 0: {
                clearStack(cpStack);
                cout << "\nTerima kasih telah menjalankan simulasi Alan Wake. Keluar program...\n";
                running = false;
                break;
            }
            default: {
                cout << "\n[ERROR] Pilihan menu tidak tersedia. Pilih angka 0 sampai 8.\n";
                break;
            }
        }
    }

    return 0;
}