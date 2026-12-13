# Arsitektur Sistem & Desain Algoritma

## 1. Hubungan Struktur Data (Graph & Stack)
Sistem memisahkan tanggung jawab pengelolaan data ke dalam dua struktur data utama:
- **Graph (Adjacency List):** Merepresentasikan topologi peta 10 lokasi dunia *Alan Wake* (`L01` s.d. `L10`). Setiap `Vertex` menyimpan informasi lokasi (`isSafeHaven`, `isDiscovered`), sedangkan `Edge` menyimpan jalur dua arah (*bidirectional*) beserta tingkat ancaman kegelapan (`threatLevel`).
- **Stack (Singly Linked List):** Mencatat riwayat aktivasi *checkpoint* pada zona *Safe Haven* menggunakan prinsip *Last-In, First-Out* (LIFO).

Alur interaksi kedua struktur data:
1. Pemain berpindah antar simpul berdasarkan validasi `Edge` pada **Graph** (`movePlayer`).
2. Saat pemain tiba di simpul dengan atribut `isSafeHaven == true` dan mengaktifkannya (`activateSafeHaven`), sistem mengalokasikan `CheckpointNode` baru dan melakukan `push` ke **Stack**.
3. Saat peristiwa *Game Over* terjadi (`triggerGameOver`), sistem memanggil operasi `peek` untuk membaca elemen `top` **Stack** dan mengembalikan `currentLocation` pemain ke titik aman terakhir tanpa menghapus riwayat tersebut dari **Stack**.

## 2. Analisis Kompleksitas Waktu & Ruang
Misalkan $V$ adalah jumlah lokasi (simpul), $E$ adalah jumlah jalur penghubung (sisi), dan $C$ adalah jumlah *checkpoint* yang diaktifkan:

| Operasi / Subprogram | Struktur Data | Time Complexity | Space Complexity | Keterangan |
| :--- | :--- | :---: | :---: | :--- |
| `searchVertex` | Graph | $O(V)$ | $O(1)$ | Penelusuran linear daftar simpul |
| `isConnected` | Graph | $O(V + \deg(v))$ | $O(1)$ | Mencari simpul asal lalu memeriksa *edge* tetangga |
| `displayAllVertices` | Graph | $O(V + E)$ | $O(1)$ | Menelusuri seluruh *vertex* dan *adjacency list* |
| `push` / `pop` / `peek` | Stack | $O(1)$ | $O(1)$ | Manipulasi langsung pada pointer `top` |
| `displayStack` | Stack | $O(C)$ | $O(1)$ | Menelusuri seluruh node riwayat *checkpoint* |
| **Total Memori** | Graph + Stack | — | $O(V + E + C)$ | Alokasi dinamis sesuai jumlah data aktif |

## 3. Pseudocode Subprogram Utama

### A. `movePlayer(G, P, destID)`
```text

activateSafeHaven(P, S)
PROCEDURE movePlayer(IN/OUT G: Graph, IN/OUT P: PlayerState, IN destID: string)
    IF P.currentLocation.locationID == destID THEN
        OUTPUT "Anda sudah berada di lokasi tersebut"
        RETURN
    ENDIF
    IF NOT isConnected(G, P.currentLocation.locationID, destID) THEN
        OUTPUT "Gagal: Tidak ada jalur langsung menuju tujuan"
        RETURN
    ENDIF
    target <- searchVertex(G, destID)
    P.currentLocation <- target
    target.isDiscovered <- TRUE
    IF target.isSafeHaven == TRUE THEN
        P.isProtected <- TRUE
        P.darknessExposure <- 0
    ELSE
        P.isProtected <- FALSE
        P.darknessExposure <- MIN(100, P.darknessExposure + edgeThreat * 10)
    ENDIF
ENDPROCEDURE

triggerGameOver(G, P, S)
PROCEDURE activateSafeHaven(IN/OUT P: PlayerState, IN/OUT S: CheckpointStack)
    IF P.currentLocation.isSafeHaven == FALSE THEN
        OUTPUT "Gagal: Lokasi ini bukan Safe Haven"
        RETURN
    ENDIF
    topCP <- peek(S)
    IF topCP != NULL AND topCP.locationID == P.currentLocation.locationID THEN
        P.isProtected <- TRUE
        P.darknessExposure <- 0
        OUTPUT "Safe Haven sudah tercatat sebagai Checkpoint aktif terbaru"
        RETURN
    ENDIF
    P.totalCheckpoints <- P.totalCheckpoints + 1
    newNode <- createCheckpointNode(P.totalCheckpoints, P.currentLocation)
    push(S, newNode)
    P.isProtected <- TRUE
    P.darknessExposure <- 0
ENDPROCEDURE

PROCEDURE triggerGameOver(IN G: Graph, IN/OUT P: PlayerState, IN S: CheckpointStack)
    P.gameOverCount <- P.gameOverCount + 1
    latestCP <- peek(S)
    IF latestCP == NULL THEN
        P.currentLocation <- searchVertex(G, "L01")
        P.isProtected <- FALSE
        P.darknessExposure <- 10
    ELSE
        P.currentLocation <- searchVertex(G, latestCP.locationID)
        P.isProtected <- TRUE
        P.darknessExposure <- 0
    ENDIF
ENDPROCEDURE