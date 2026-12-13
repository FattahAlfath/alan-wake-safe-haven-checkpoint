#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>

using namespace std;

// Forward declaration
struct Vertex;

// Struktur data Edge (menghubungkan satu lokasi ke lokasi tetangga)
struct Edge {
    string destinationID;
    int threatLevel;      // Tingkat bahaya jalur (1-5) untuk konteks simulasi
    Edge* nextEdge;
};

// Struktur data Vertex (merepresentasikan satu lokasi di peta dunia)
struct Vertex {
    string locationID;
    string locationName;
    string description;
    bool isSafeHaven;     // Penanda apakah lokasi memiliki cahaya pelindung & checkpoint
    bool isDiscovered;    // Penanda apakah lokasi sudah pernah dikunjungi pemain
    Edge* firstEdge;
    Vertex* nextVertex;
};

// Struktur utama Graph (Adjacency List)
struct Graph {
    Vertex* firstVertex;
};

// --- Operasi Primitif ADT Graph ---
void initGraph(Graph &G);
Vertex* createVertex(string id, string name, string desc, bool isSafe);
Edge* createEdge(string destID, int threat);

void insertVertex(Graph &G, Vertex* newVertex);
Vertex* searchVertex(Graph G, string id);
void insertEdge(Graph &G, string sourceID, string destID, int threat);
void addBidirectionalEdge(Graph &G, string idA, string idB, int threat);

bool isConnected(Graph G, string sourceID, string destID);
void displayAdjacentVertices(Graph G, string id);
void displayAllVertices(Graph G, string currentLocID);

#endif