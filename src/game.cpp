#include "game.h"

// Mengisi Graph dengan 10 lokasi dunia Alan Wake dan jalur penghubungnya
void initWorldMap(Graph &G) {
    initGraph(G);

    // 1. Tambahkan 10 Vertex Lokasi
    insertVertex(G, createVertex("L01", "Forest Entrance",
        "Pintu masuk hutan pinus Bright Falls yang diselimuti kabut tipis.", false));
    insertVertex(G, createVertex("L02", "Dark Forest",
        "Hutan lebat tanpa penerangan. Bayangan gelap bergerak di balik pepohonan.", false));
    insertVertex(G, createVertex("L03", "Abandoned Road",
        "Jalan aspal tua yang retak dengan rambu jalan berkarat.", false));
    insertVertex(G, createVertex("L04", "Old Cabin",
        "Kabin kayu terbengkalai dengan jendela pecah dan halaman gelap.", false));
    insertVertex(G, createVertex("L05", "Safe Haven A - Streetlight Plaza",
        "Area persimpangan yang diterangi lampu jalan sorot yang menyala terang.", true));
    insertVertex(G, createVertex("L06", "Ranger Station",
        "Pos penjaga hutan yang kosong; radio darurat mengeluarkan suara statis.", false));
    insertVertex(G, createVertex("L07", "Abandoned Bridge",
        "Jembatan besi tua di atas jurang sungai berarus deras.", false));
    insertVertex(G, createVertex("L08", "Safe Haven B - Emergency Generator Camp",
        "Perkemahan darurat dengan generator listrik dan lampu halogen menyala.", true));
    insertVertex(G, createVertex("L09", "Rocky Cliff Path",
        "Jalur tebing curam menuju mercusuar di tepi danau.", false));
    insertVertex(G, createVertex("L10", "Safe Haven C - Cauldron Lake Lighthouse",
        "Mercusuar utama dengan cahaya suar raksasa yang menghalau kegelapan.", true));

    // 2. Hubungkan antar lokasi dengan jalur dua arah (Bidirectional Edges)
    addBidirectionalEdge(G, "L01", "L02", 2);
    addBidirectionalEdge(G, "L01", "L03", 1);
    addBidirectionalEdge(G, "L02", "L04", 3);
    addBidirectionalEdge(G, "L03", "L04", 2);
    addBidirectionalEdge(G, "L03", "L05", 2);
    addBidirectionalEdge(G, "L04", "L05", 3);
    addBidirectionalEdge(G, "L05", "L06", 2);
    addBidirectionalEdge(G, "L05", "L07", 3);
    addBidirectionalEdge(G, "L06", "L07", 2);
    addBidirectionalEdge(G, "L07", "L08", 4);
    addBidirectionalEdge(G, "L08", "L09", 4);
    addBidirectionalEdge(G, "L09", "L10", 5);
}

// Memulai atau mereset sesi permainan baru
void startNewGame(Graph &G, PlayerState &P, CheckpointStack &S) {
    // Reset status discovery seluruh vertex
    Vertex* v = G.firstVertex;
    while (v != nullptr) {
        v->isDiscovered = false;
        v = v->nextVertex;
    }

    // Kosongkan riwayat checkpoint
    clearStack(S);

    // Tempatkan pemain di titik awal (L01 - Forest Entrance)
    Vertex* startLoc = searchVertex(G, "L01");
    if (startLoc != nullptr) {
        startLoc->isDiscovered = true;
    }

    P.currentLocation = startLoc;
    P.isProtected = false;
    P.darknessExposure = 10;
    P.gameOverCount = 0;
    P.totalCheckpoints = 0;
}

// Menampilkan detail lokasi pemain saat ini beserta tujuan tetangga
void viewCurrentLocation(Graph G, PlayerState P) {
    if (P.currentLocation == nullptr) {
        cout << "Posisi pemain tidak valid.\n";
        return;
    }

    Vertex* cur = P.currentLocation;
    cout << "============================================================\n";
    cout << "LOKASI SAAT INI : [" << cur->locationID << "] " << cur->locationName << "\n";
    cout << "Deskripsi       : " << cur->description << "\n";
    cout << "Tipe Area       : " << (cur->isSafeHaven ? "SAFE HAVEN (Zona Cahaya)" : "Zona Gelap (Berbahaya)") << "\n";
    cout << "Status Cahaya   : " << (P.isProtected ? "TERLINDUNGI" : "TERPAPAR KEGELAPAN") << "\n";
    cout << "------------------------------------------------------------\n";
    cout << "Jalur Tujuan yang Terhubung:\n";
    displayAdjacentVertices(G, cur->locationID);
    cout << "============================================================\n";
}

// Memindahkan pemain ke lokasi tetangga jika terhubung oleh Edge valid
void movePlayer(Graph &G, PlayerState &P, string destID) {
    if (P.currentLocation == nullptr) return;

    string currentID = P.currentLocation->locationID;

    if (currentID == destID) {
        cout << "[!] Anda sudah berada di lokasi [" << destID << "].\n";
        return;
    }

    // Validasi koneksi edge pada Graph
    if (!isConnected(G, currentID, destID)) {
        cout << "[GAGAL] Tidak ada jalur langsung dari " << P.currentLocation->locationName
             << " menuju [" << destID << "].\n";
        return;
    }

    Vertex* target = searchVertex(G, destID);
    if (target == nullptr) {
        cout << "[GAGAL] Lokasi tujuan tidak ditemukan.\n";
        return;
    }

    // Cari tingkat ancaman pada edge yang dilewati
    int edgeThreat = 1;
    Edge* e = P.currentLocation->firstEdge;
    while (e != nullptr) {
        if (e->destinationID == destID) {
            edgeThreat = e->threatLevel;
            break;
        }
        e = e->nextEdge;
    }

    string prevName = P.currentLocation->locationName;
    P.currentLocation = target;
    target->isDiscovered = true;

    // Jika masuk ke lokasi biasa, perlindungan cahaya hilang dan paparan kegelapan naik
    if (!target->isSafeHaven) {
        P.isProtected = false;
        P.darknessExposure += (edgeThreat * 10);
        if (P.darknessExposure > 100) P.darknessExposure = 100;
    } else {
        // Masuk ke Safe Haven secara otomatis memberikan perlindungan cahaya awal
        P.isProtected = true;
        P.darknessExposure = 0;
    }

    cout << "\n------------------------------------------------------------\n";
    cout << "PERPINDAHAN BERHASIL\n";
    cout << "------------------------------------------------------------\n";
    cout << "Lokasi Sebelumnya : " << prevName << "\n";
    cout << "Lokasi Sekarang   : [" << target->locationID << "] " << target->locationName << "\n";
    if (target->isSafeHaven) {
        cout << "[INFO] Anda memasuki area bercahaya (SAFE HAVEN)! Cahaya menghalau kegelapan.\n";
        cout << "       Gunakan menu 'Activate Safe Haven' untuk menyimpan Checkpoint.\n";
    } else {
        cout << "[PERINGATAN] Area gelap! Paparan Kegelapan meningkat menjadi "
             << P.darknessExposure << "%.\n";
    }
    cout << "------------------------------------------------------------\n";
}

// Mengaktifkan Safe Haven di lokasi saat ini dan mencatat Checkpoint ke Stack
void activateSafeHaven(PlayerState &P, CheckpointStack &S) {
    if (P.currentLocation == nullptr) return;

    Vertex* cur = P.currentLocation;

    // Tolak jika lokasi bukan Safe Haven
    if (!cur->isSafeHaven) {
        cout << "\n[GAGAL] Lokasi [" << cur->locationID << "] " << cur->locationName
             << " bukan merupakan Safe Haven!\n";
        cout << "        Checkpoint hanya dapat diaktifkan di area bercahaya.\n";
        return;
    }

    // Cek apakah checkpoint teratas di Stack sudah merupakan lokasi ini
    CheckpointNode* topCP = peek(S);
    if (topCP != nullptr && topCP->locationID == cur->locationID) {
        P.isProtected = true;
        P.darknessExposure = 0;
        cout << "\n[INFO] Safe Haven di " << cur->locationName
             << " sudah tercatat sebagai Checkpoint aktif terbaru (CP-" << topCP->checkpointID << ").\n";
        cout << "       Perlindungan cahaya diperbarui dan paparan kegelapan direset ke 0%.\n";
        return;
    }

    // Push checkpoint baru ke puncak Stack
    P.totalCheckpoints++;
    CheckpointNode* newCP = createCheckpointNode(
        P.totalCheckpoints,
        cur->locationID,
        cur->locationName,
        P.totalCheckpoints
    );
    push(S, newCP);

    P.isProtected = true;
    P.darknessExposure = 0;

    cout << "\n============================================================\n";
    cout << "SAFE HAVEN & CHECKPOINT DIAKTIFKAN!\n";
    cout << "============================================================\n";
    cout << "ID Checkpoint : CP-" << newCP->checkpointID << "\n";
    cout << "Lokasi Aman   : [" << cur->locationID << "] " << cur->locationName << "\n";
    cout << "Status        : Terlindungi cahaya (Paparan Kegelapan: 0%)\n";
    cout << "Catatan Stack : Checkpoint disimpan sebagai titik respawn terbaru.\n";
    cout << "============================================================\n";
}

// Mensimulasikan Game Over dan mengembalikan pemain ke Checkpoint terakhir (Peek Stack)
void triggerGameOver(Graph &G, PlayerState &P, CheckpointStack &S) {
    P.gameOverCount++;

    cout << "\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    cout << "                         GAME OVER\n";
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    cout << "Kegelapan menelan Alan Wake di [" << P.currentLocation->locationID << "] "
         << P.currentLocation->locationName << ".\n\n";

    // Ambil checkpoint terakhir dari puncak Stack tanpa menghapusnya
    CheckpointNode* latestCP = peek(S);

    if (latestCP == nullptr) {
        // Edge case: Belum ada checkpoint yang pernah diaktifkan
        Vertex* startLoc = searchVertex(G, "L01");
        P.currentLocation = startLoc;
        P.isProtected = false;
        P.darknessExposure = 10;

        cout << "[RESPAWN DEFAULT] Belum ada Checkpoint yang pernah diaktifkan.\n";
        cout << "                  Pemain dikembalikan ke titik awal permainan:\n";
        cout << "                  [" << startLoc->locationID << "] " << startLoc->locationName << "\n";
    } else {
        // Respawn ke lokasi yang ditunjuk oleh TOP Stack
        Vertex* respawnLoc = searchVertex(G, latestCP->locationID);
        if (respawnLoc != nullptr) {
            P.currentLocation = respawnLoc;
            P.isProtected = true;
            P.darknessExposure = 0;

            cout << "[RESPAWN CHECKPOINT] Mengambil titik aman terakhir dari TOP Stack...\n";
            cout << "                     Checkpoint Aktif : CP-" << latestCP->checkpointID << "\n";
            cout << "                     Lokasi Respawn   : [" << respawnLoc->locationID << "] "
                 << respawnLoc->locationName << "\n";
            cout << "                     Status Pemain    : Pulih & Terlindungi Cahaya (0% Kegelapan)\n";
        }
    }
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
}

// Menampilkan ringkasan lengkap status pemain, Graph, dan Stack
void viewGameStatus(Graph G, PlayerState P, CheckpointStack S) {
    int totalLoc = 0;
    int discoveredLoc = 0;
    Vertex* v = G.firstVertex;
    while (v != nullptr) {
        totalLoc++;
        if (v->isDiscovered) discoveredLoc++;
        v = v->nextVertex;
    }

    CheckpointNode* topCP = peek(S);

    cout << "\n============================================================\n";
    cout << "                   STATUS SIMULASI GIM\n";
    cout << "============================================================\n";
    cout << "Lokasi Saat Ini     : [" << P.currentLocation->locationID << "] "
         << P.currentLocation->locationName << "\n";
    cout << "Perlindungan Cahaya : " << (P.isProtected ? "Aktif (Aman)" : "Tidak Aktif (Rentan)") << "\n";
    cout << "Paparan Kegelapan   : " << P.darknessExposure << "%\n";
    cout << "Jumlah Game Over    : " << P.gameOverCount << " kali\n";
    cout << "Eksplorasi Peta     : " << discoveredLoc << " / " << totalLoc << " lokasi terungkap\n";
    cout << "Checkpoint Terakhir : ";
    if (topCP != nullptr) {
        cout << "CP-" << topCP->checkpointID << " (" << topCP->locationName << ")\n";
    } else {
        cout << "Belum ada\n";
    }
    cout << "Total Riwayat Stack : " << S.count << " checkpoint tersimpan\n";
    cout << "============================================================\n";
}