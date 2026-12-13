#include "stack.h"

// Menginisialisasi Stack kosong (O(1))
void initStack(CheckpointStack &S) {
    S.top = nullptr;
    S.count = 0;
}

// Mengecek apakah Stack checkpoint kosong (O(1))
bool isEmpty(CheckpointStack S) {
    return (S.top == nullptr);
}

// Alokasi node checkpoint baru di memori heap (O(1))
CheckpointNode* createCheckpointNode(int cpID, string locID, string locName, int actNum) {
    CheckpointNode* node = new CheckpointNode;
    node->checkpointID = cpID;
    node->locationID = locID;
    node->locationName = locName;
    node->activationNumber = actNum;
    node->next = nullptr;
    return node;
}

// Menambahkan checkpoint aktif terbaru ke puncak Stack (O(1))
void push(CheckpointStack &S, CheckpointNode* newNode) {
    if (newNode == nullptr) return;
    newNode->next = S.top;
    S.top = newNode;
    S.count++;
}

// Menghapus dan mengembalikan elemen puncak Stack (O(1))
CheckpointNode* pop(CheckpointStack &S) {
    if (isEmpty(S)) {
        return nullptr;
    }
    CheckpointNode* temp = S.top;
    S.top = S.top->next;
    temp->next = nullptr;
    S.count--;
    return temp;
}

// Melihat checkpoint aktif terakhir tanpa menghapusnya dari Stack (O(1))
CheckpointNode* peek(CheckpointStack S) {
    return S.top;
}

// Mengosongkan seluruh isi Stack (digunakan saat Start New Game) (O(N))
void clearStack(CheckpointStack &S) {
    while (!isEmpty(S)) {
        CheckpointNode* deleted = pop(S);
        delete deleted;
    }
}

// Menampilkan seluruh riwayat checkpoint dari yang terbaru (TOP) ke terlama (O(N))
void displayStack(CheckpointStack S) {
    if (isEmpty(S)) {
        cout << "Belum ada checkpoint yang diaktifkan (Stack Kosong).\n";
        return;
    }

    CheckpointNode* curr = S.top;
    int pos = 1;
    while (curr != nullptr) {
        cout << pos << ". [CP-" << curr->checkpointID << "] "
             << curr->locationName << " (" << curr->locationID << ")";
        if (pos == 1) {
            cout << "  <-- TOP (ACTIVE RESPAWN POINT)";
        }
        cout << "\n";
        curr = curr->next;
        pos++;
    }
}