#include "graph.h"

// Menginisialisasi Graph kosong
void initGraph(Graph &G) {
    G.firstVertex = nullptr;
}

// Alokasi simpul lokasi baru di memori heap
Vertex* createVertex(string id, string name, string desc, bool isSafe) {
    Vertex* V = new Vertex;
    V->locationID = id;
    V->locationName = name;
    V->description = desc;
    V->isSafeHaven = isSafe;
    V->isDiscovered = false;
    V->firstEdge = nullptr;
    V->nextVertex = nullptr;
    return V;
}

// Alokasi sisi jalur baru menuju destinationID
Edge* createEdge(string destID, int threat) {
    Edge* E = new Edge;
    E->destinationID = destID;
    E->threatLevel = threat;
    E->nextEdge = nullptr;
    return E;
}

// Menambahkan Vertex baru di akhir daftar simpul Graph (O(V))
void insertVertex(Graph &G, Vertex* newVertex) {
    if (G.firstVertex == nullptr) {
        G.firstVertex = newVertex;
    } else {
        Vertex* temp = G.firstVertex;
        while (temp->nextVertex != nullptr) {
            temp = temp->nextVertex;
        }
        temp->nextVertex = newVertex;
    }
}

// Mencari Vertex berdasarkan locationID (O(V))
Vertex* searchVertex(Graph G, string id) {
    Vertex* temp = G.firstVertex;
    while (temp != nullptr) {
        if (temp->locationID == id) {
            return temp;
        }
        temp = temp->nextVertex;
    }
    return nullptr;
}

// Menambahkan jalur satu arah dari sourceID ke destID (O(V + deg(source)))
void insertEdge(Graph &G, string sourceID, string destID, int threat) {
    Vertex* src = searchVertex(G, sourceID);
    Vertex* dst = searchVertex(G, destID);

    if (src != nullptr && dst != nullptr) {
        // Cegah duplikasi edge
        Edge* check = src->firstEdge;
        while (check != nullptr) {
            if (check->destinationID == destID) return;
            check = check->nextEdge;
        }

        Edge* newE = createEdge(destID, threat);
        if (src->firstEdge == nullptr) {
            src->firstEdge = newE;
        } else {
            Edge* temp = src->firstEdge;
            while (temp->nextEdge != nullptr) {
                temp = temp->nextEdge;
            }
            temp->nextEdge = newE;
        }
    }
}

// Menambahkan jalur dua arah (bolak-balik) antar dua lokasi
void addBidirectionalEdge(Graph &G, string idA, string idB, int threat) {
    insertEdge(G, idA, idB, threat);
    insertEdge(G, idB, idA, threat);
}

// Memvalidasi apakah terdapat jalur langsung dari sourceID ke destID
bool isConnected(Graph G, string sourceID, string destID) {
    Vertex* src = searchVertex(G, sourceID);
    if (src == nullptr) return false;

    Edge* e = src->firstEdge;
    while (e != nullptr) {
        if (e->destinationID == destID) {
            return true;
        }
        e = e->nextEdge;
    }
    return false;
}

// Menampilkan daftar lokasi tetangga yang terhubung dari id tertentu
void displayAdjacentVertices(Graph G, string id) {
    Vertex* src = searchVertex(G, id);
    if (src == nullptr) {
        cout << "Lokasi tidak ditemukan.\n";
        return;
    }

    Edge* e = src->firstEdge;
    if (e == nullptr) {
        cout << "Tidak ada jalur keluar dari lokasi ini.\n";
        return;
    }

    int idx = 1;
    while (e != nullptr) {
        Vertex* dest = searchVertex(G, e->destinationID);
        if (dest != nullptr) {
            cout << idx << ". [" << dest->locationID << "] " << dest->locationName;
            if (dest->isSafeHaven) {
                cout << " (SAFE HAVEN)";
            }
            cout << " - Tingkat Ancaman: " << e->threatLevel << "/5\n";
            idx++;
        }
        e = e->nextEdge;
    }
}

// Menampilkan seluruh lokasi pada Graph beserta koneksinya (Adjacency List)
void displayAllVertices(Graph G, string currentLocID) {
    Vertex* v = G.firstVertex;
    if (v == nullptr) {
        cout << "Peta dunia masih kosong.\n";
        return;
    }

    while (v != nullptr) {
        cout << "[" << v->locationID << "] " << v->locationName;
        if (v->isSafeHaven) cout << " [SAFE HAVEN]";
        if (v->locationID == currentLocID) cout << " <-- POSISI ANDA";
        cout << "\n    Status: " << (v->isDiscovered ? "Terungkap (Discovered)" : "Belum Dikunjungi");
        cout << "\n    Terhubung ke: ";

        Edge* e = v->firstEdge;
        if (e == nullptr) {
            cout << "Tidak ada";
        } else {
            while (e != nullptr) {
                cout << e->destinationID;
                if (e->nextEdge != nullptr) cout << " -> ";
                e = e->nextEdge;
            }
        }
        cout << "\n------------------------------------------------------------\n";
        v = v->nextVertex;
    }
}