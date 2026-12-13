# Alan Wake: Safe Haven & Checkpoint Simulation

Simulasi berbasis konsol (*Command Line Interface*) yang mereplikasi mekanik **Safe Haven & Checkpoint** dari gim *Alan Wake*, dikembangkan untuk memenuhi Tugas Besar Mata Kuliah **Struktur Data** (Semester Ganjil 2026/2027).

## Identitas Mahasiswa
- **Nama:** Abdul Fattah
- **NIM:** 103042500023
- **Kelompok:** Kelompok 5
- **Program Studi:** S1 Informatika — Telkom University

---

## Deskripsi Mekanik Gim
Dalam gim *Alan Wake*, area bercahaya (*Safe Haven*) berfungsi sebagai zona perlindungan dari ancaman kegelapan sekaligus titik simpan otomatis (*Checkpoint*). Ketika pemain mengalami *Game Over*, permainan akan mengembalikan posisi pemain ke titik *Checkpoint* terakhir yang aktif.

Simulasi konsol ini menyederhanakan mekanik tersebut ke dalam 10 lokasi terhubung di wilayah *Bright Falls*, lengkap dengan perhitungan tingkat paparan kegelapan (*Darkness Exposure*), status perlindungan cahaya, aktivasi *Safe Haven*, riwayat *Checkpoint*, serta mekanisme *Game Over & Respawn*.

---

## Struktur Data yang Digunakan
Seluruh struktur data diimplementasikan secara manual menggunakan `struct` dan *pointer* dinamis tanpa memanfaatkan *container* siap pakai (seperti STL `vector`, `list`, `stack`, atau `map`):

1. **Graph (Adjacency List)** — `src/graph.h`, `src/graph.cpp`
   - Merepresentasikan 10 lokasi permainan (`Vertex`) dan jalur penghubung dua arah (`Edge`) beserta tingkat ancamannya.
   - Digunakan untuk memvalidasi pergerakan pemain (`isConnected`), menelusuri lokasi tetangga (`displayAdjacentVertices`), dan melacak status eksplorasi wilayah (`isDiscovered`).
2. **Stack (Singly Linked List)** — `src/stack.h`, `src/stack.cpp`
   - Merepresentasikan riwayat aktivasi *checkpoint* dengan prinsip *Last-In, First-Out* (LIFO).
   - Operasi `push` mencatat *Safe Haven* baru ke puncak tumpukan, sedangkan operasi `peek` membaca elemen `top` untuk menentukan lokasi *respawn* saat terjadi *Game Over* tanpa menghapus titik simpan tersebut.

---

## Fitur Utama Program
1. **Start New Game:** Mengatur ulang seluruh status eksplorasi peta, mengosongkan Stack *checkpoint*, dan menempatkan pemain di `[L01] Forest Entrance`.
2. **View World Map & Adjacency List:** Menampilkan peta ASCII serta daftar seluruh lokasi dan koneksi antar-simpulnya.
3. **View Current Location:** Menampilkan deskripsi lokasi aktif, status cahaya pelindung, dan daftar jalur tujuan yang terhubung.
4. **Move Player:** Memindahkan pemain antar lokasi berdasarkan validasi *edge* pada Graph.
5. **Activate Safe Haven:** Memverifikasi zona cahaya, melindungi pemain dari kegelapan (`0%`), dan menyimpan *checkpoint* baru ke puncak Stack.
6. **View Checkpoint History:** Menampilkan seluruh riwayat *checkpoint* yang pernah diaktifkan dari terbaru (`TOP`) hingga terlama.
7. **Trigger Game Over:** Mensimulasikan serangan kegelapan dan mengembalikan posisi pemain ke *checkpoint* aktif terakhir (`peek` Stack).
8. **View Full Game Status:** Menampilkan ringkasan lengkap kondisi pemain, progres eksplorasi peta, dan status Stack.

---

## Cara Kompilasi & Menjalankan Program

### Prasyarat
- Compiler C++ yang mendukung standar C++11 atau lebih baru (`g++` / MinGW).

### Langkah Kompilasi (Terminal / PowerShell)
Masuk ke direktori utama repositori, lalu jalankan:
```bash
g++ -std=c++11 src/main.cpp src/graph.cpp src/stack.cpp src/game.cpp -o alan_wake_sim