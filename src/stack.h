#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>

using namespace std;

// Struktur data Node Checkpoint pada Stack
struct CheckpointNode {
    int checkpointID;
    string locationID;
    string locationName;
    int activationNumber;   // Urutan aktivasi ke-berapa
    CheckpointNode* next;
};

// Struktur utama Stack (Linked List representation)
struct CheckpointStack {
    CheckpointNode* top;
    int count;
};

// --- Operasi Primitif ADT Stack ---
void initStack(CheckpointStack &S);
bool isEmpty(CheckpointStack S);
CheckpointNode* createCheckpointNode(int cpID, string locID, string locName, int actNum);

void push(CheckpointStack &S, CheckpointNode* newNode);
CheckpointNode* pop(CheckpointStack &S);
CheckpointNode* peek(CheckpointStack S);
void clearStack(CheckpointStack &S);
void displayStack(CheckpointStack S);

#endif