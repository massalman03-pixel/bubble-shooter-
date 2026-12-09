# BUBBLE SHOOTER

Game arcade berbasis terminal yang dibuat menggunakan C++17 dan ncurses.

## Cara Bermain

1. Pilih PLAY GAME untuk memulai.
2. Pilih level pada peta perjalanan.
3. Gunakan tombol A/D atau panah kiri/kanan untuk menggerakkan penembak.
4. Tekan SPACE untuk menembakkan gelembung.
5. Tekan X untuk menukar gelembung.
6. Tekan P untuk menjeda permainan.
7. Tekan Q untuk kembali ke menu.
8. Cocokkan gelembung dengan warna yang sama untuk mendapatkan skor.

## Teknologi

- C++
- C++17
- ncurses

## Struktur Proyek

```text
BUBBLE-SHOOTER/
├── src/
│   └── main.cpp
├── data/
│   └── scores.txt
└── README.md
```

## Anggota Kelompok

| Nama | Pembagian Tugas |
|---|---|
| Deva Arditia Suwitka| Penyusun kode |
| Naufal Reifan Nazriel Auli| Penyusun kode |
| Salman Alfarozy | Pembuat laporan |
| Ilham Hapisin| Pencari referensi |

## Kompilasi di Linux / Ubuntu

Pasang compiler dan ncurses:

```bash
sudo apt update
sudo apt install build-essential libncurses-dev git
```

Kompilasi:

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bubble-shooter -lncurses
```

Jalankan:

```bash
./bubble-shooter
```

## Menjalankan di OnlineGDB

1. Buka https://www.onlinegdb.com/online_c++_compiler
2. Masukkan kode dari src/main.cpp.
3. Pilih C++17.
4. Atur Extra Compiler Flags menjadi -lncurses.
5. Pilih Interactive Console.
6. Tekan RUN.

## Menjalankan di Windows PowerShell

Game menggunakan ncurses. Gunakan WSL Ubuntu agar dapat dijalankan dari lingkungan Linux di Windows.

```bash
git clone "https://github.com/aditdeva032-web/BUBBLE-SHOOTER..git" BUBBLE-SHOOTER
cd BUBBLE-SHOOTER.
sudo apt update
sudo apt install build-essential libncurses-dev
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bubble-shooter -lncurses
./bubble-shooter
```

## Penyimpanan Skor

File data/scores.txt disediakan untuk menyimpan catatan skor dan terakhir level yang di menangkan.
