# Alan Wake: Safe Haven & Checkpoint Simulation

Simulasi berbasis konsol (*Command Line Interface*) dari mekanik **Safe Haven & Checkpoint** yang terinspirasi dari gim *Alan Wake*, dikembangkan untuk memenuhi Tugas Besar Mata Kuliah **Struktur Data** (Semester Ganjil 2026/2027).

## Identitas Mahasiswa
- **Nama:** Abdul Fattah
- **NIM:** 103042500023
- **Kelompok:** Kelompok 5
- **Program Studi:** S1 Informatika — Telkom University

## Arsitektur Struktur Data
1. **Graph (Adjacency List):** Merepresentasikan peta lokasi dunia gim dan jalur navigasi antarwilayah secara dinamis.
2. **Stack (Linked List):** Menyimpan riwayat aktivasi *checkpoint* pada zona *Safe Haven* menggunakan prinsip *Last-In, First-Out* (LIFO) untuk menentukan lokasi *respawn* saat terjadi *Game Over*.

## Struktur Direktori
- `src/` — Kode sumber C++ modular (ADT Graph, ADT Stack, Logika Gim, dan Main Menu)
- `docs/` — Dokumentasi arsitektur, pseudocode, dan skenario pengujian
- `screenshots/` — Tangkapan layar hasil eksekusi program

## Status Pengembangan
- [x] Inisialisasi repositori & perancangan arsitektur ADT
- [ ] Implementasi ADT Graph (`graph.h`, `graph.cpp`)
- [ ] Implementasi ADT Stack (`stack.h`, `stack.cpp`)
- [ ] Integrasi mekanik Safe Haven, Checkpoint, & Respawn (`game.h`, `game.cpp`)
- [ ] Antarmuka menu konsol & pengujian skenario (`main.cpp`)