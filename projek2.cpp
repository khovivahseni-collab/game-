#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <fstream>
#include <cctype>
#include <cstdlib>
#include <algorithm>
using namespace std;

mt19937 rng(random_device{}());
const string FILE_ANGKA = "skor_angka.txt";
const string FILE_KATA  = "skor_kata.txt";

int acakInt(int a, int b) {
    return uniform_int_distribution<int>(a, b)(rng);
}

int bacaAngka(const string& teks, int mn, int mx) {
    int x;
    while (true) {
        cout << teks;
        if (cin >> x && x >= mn && x <= mx) return x;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Masukkan angka " << mn << "-" << mx << ".\n";
    }
}

// ---------- Skor tertinggi (satu file per game) ----------
void muatSkor(const string& file, string& nama, int& skor) {
    nama = "-"; skor = 0;
    ifstream f(file);
    if (f) f >> nama >> skor;
}

void simpanSkor(const string& file, int skor) {
    string nama; int rekor;
    muatSkor(file, nama, rekor);
    if (skor > rekor) {
        string pemain;
        cout << "REKOR BARU! Masukkan namamu (satu kata): ";
        cin >> pemain;
        ofstream f(file);
        f << pemain << " " << skor << "\n";
        cout << "Rekor tersimpan!\n";
    } else {
        cout << "Rekor masih " << rekor << " (" << nama << ").\n";
    }
}

// =====================================================
//                    GAME 1: TEBAK ANGKA
// =====================================================
bool babakAngka(int b, int& skor) {
    const int maks[]      = {10, 50, 100};
    const int percobaan[] = {3, 3, 3};
    int rahasia = acakInt(1, maks[b]);
    int sisa = percobaan[b];

    cout << "TEBAK ANGKA: angka 1-" << maks[b] << ", percobaan " << sisa << "\n";
    while (sisa > 0) {
        int t = bacaAngka("Tebakanmu: ", 1, maks[b]);
        sisa--;
        if (t == rahasia) {
            int poin = (sisa + 1) * 10 + (b + 1) * 15;
            skor += poin;
            cout << "BENAR! +" << poin << " poin\n";
            return true;
        }
        cout << (t < rahasia ? "Terlalu kecil" : "Terlalu besar");
        if (abs(t - rahasia) <= maks[b] / 10) cout << " (tapi hampir!)";
        cout << ". Sisa percobaan: " << sisa << "\n";
    }
    cout << "Angkanya adalah " << rahasia << ".\n";
    return false;
}

// =====================================================
//                    GAME 2: TEBAK KATA
// =====================================================
struct Soal {
    string kata;        // jawaban (huruf kecil, tanpa spasi)
    string pertanyaan;  // pertanyaan yang jawabannya = kata
    string clue;        // petunjuk tambahan
};

bool babakKata(int b, int& skor) {
    vector<vector<Soal>> bank = {
        { // Tier 1
            {"kucing", "Hewan apa yang supka mengeong dan makan ikan?", "Hewan peliharaan berkumis"},
            {"buku",   "Benda apa yang dibaca dan punya banyak halaman?", "Disebut jendela ilmu"},
            {"meja",   "Perabot apa yang dipakai untuk menaruh laptop saat belajar?", "Punya empat kaki tapi tidak bisa berjalan"},
            {"sapu",   "Alat apa yang dipakai untuk membersihkan lantai?", "Biasanya dari ijuk atau plastik"}
        },
        { // Tier 2
            {"komputer", "Perangkat apa yang punya CPU, monitor, dan keyboard?", "Dipakai untuk mengolah data"},
            {"jendela",  "Bagian rumah apa yang dibuka agar udara dan cahaya masuk?", "Biasanya dari kaca"},
            {"sepeda",   "Kendaraan apa yang beroda dua dan digerakkan dengan dikayuh?", "Ramah lingkungan"},
            {"laptop",   "Komputer jinjing disebut apa?", "Bisa dibawa ke kampus"}
        },
        { // Tier 3
            {"algoritma", "Apa nama langkah-langkah logis untuk menyelesaikan masalah?", "Dasar dari semua program"},
            {"internet",  "Jaringan global apa yang menghubungkan miliaran perangkat?", "Dipakai untuk browsing"},
            {"keyboard",  "Perangkat input apa yang dipakai untuk mengetik?", "Punya tombol QWERTY"},
            {"database",  "Apa nama tempat penyimpanan data yang terstruktur?", "Contohnya MySQL"}
        },
        { // Tier 4
            {"pemrograman", "Proses menulis kode untuk membuat perangkat lunak disebut apa?", "Dikerjakan oleh programmer"},
            {"kecerdasan",  "Lengkapi: AI adalah ... buatan", "Kata lain dari inteligensi"},
            {"universitas", "Tempat mahasiswa menempuh pendidikan tinggi disebut apa?", "Contohnya Unila"},
            {"kompilator",  "Program apa yang menerjemahkan kode sumber menjadi kode mesin?", "Bahasa Inggrisnya: compiler"}
        }
    };
    const int maksSalah[] = {8, 7, 6, 5};

    int tier = b + 1;   // babak 1 -> Tier 2, babak 2 -> Tier 3, babak 3 -> Tier 4
    const Soal& s = bank[tier][acakInt(0, (int)bank[tier].size() - 1)];
    const string& rahasia = s.kata;
    string tampil(rahasia.size(), '_');
    string dipakai;
    int salah = 0;
    bool clueDibuka = false;

    cout << "TEBAK KATA\n";
    cout << "Pertanyaan: " << s.pertanyaan << "\n";
    cout << "Jawabannya " << rahasia.size() << " huruf, maks salah "
         << maksSalah[tier] << "\n";
    cout << "(Ketik ? untuk membuka clue, -10 poin)\n";

    while (salah < maksSalah[tier] && tampil != rahasia) {
        cout << "\nKata: ";
        for (char c : tampil) cout << c << ' ';
        cout << "\nDipakai: " << (dipakai.empty() ? "-" : dipakai)
             << " | Sisa salah: " << maksSalah[tier] - salah << "\n";
        cout << "Tebak huruf: ";
        string in;
        if (!(cin >> in)) exit(0);

        if (in[0] == '?') {
            clueDibuka = true;
            cout << "  Clue: " << s.clue << "\n";
            continue;
        }

        char h = tolower(in[0]);
        if (!isalpha((unsigned char)h)) { cout << "  Harus huruf.\n"; continue; }
        if (dipakai.find(h) != string::npos) { cout << "  Sudah dipakai.\n"; continue; }
        dipakai += h;

        bool ada = false;
        for (size_t i = 0; i < rahasia.size(); i++)
            if (rahasia[i] == h) { tampil[i] = h; ada = true; }
        if (ada) cout << "Benar!\n";
        else { salah++; cout << "Salah!\n"; }
    }

    if (tampil == rahasia) {
        int poin = (maksSalah[tier] - salah) * 10 + (b + 1) * 15 + (int)rahasia.size();
        if (clueDibuka) poin = max(0, poin - 10);
        skor += poin;
        cout << "\nJawaban: " << rahasia << " -> BENAR! +" << poin << " poin";
        if (clueDibuka) cout << " (dipotong karena clue)";
        cout << "\n";
        return true;
    }
    cout << "\nJawabannya adalah \"" << rahasia << "\".\n";
    return false;
}

// =====================================================
//     TURNAMEN (dipakai bersama oleh kedua game)
// =====================================================
// judul    : nama game yang tampil di layar
// file     : file rekor milik game tersebut
// jalankan : fungsi babak (babakAngka atau babakKata)
void turnamen(const string& judul, const string& file, bool (*jalankan)(int, int&)) {
    const int TOTAL = 3;
    const int PESERTA_AWAL = 8;   // 8 -> 4 -> 2 -> 1 (pas 3 babak)
    int skor = 0;
    bool kartu = true;  // Kartu Penyelamat

    cout << "\n=====================================\n";
    cout << "   TURNAMEN " << judul << "\n";
    cout << "=====================================\n";
    cout << PESERTA_AWAL << " peserta, " << TOTAL << " babak. Gagal = TERELIMINASI!\n";
    cout << "Kamu punya 1 Kartu Penyelamat (mengulang babak sekali).\n";

    for (int b = 0; b < TOTAL; b++) {
        int peserta = PESERTA_AWAL >> b;
        bool lulus = false;

        while (!lulus) {
            cout << "\n########## BABAK " << b + 1 << "/" << TOTAL
                 << " ##########\n";
            cout << "Peserta tersisa: " << peserta << " | Skor: " << skor
                 << " | Kartu Penyelamat: " << (kartu ? "ADA" : "HABIS") << "\n";

            lulus = jalankan(b, skor);

            if (!lulus) {
                if (kartu) {
                    kartu = false;
                    cout << "\nGAGAL! Tapi Kartu Penyelamat dipakai. Ulangi babak ini!\n";
                } else {
                    cout << "\n*************************************\n";
                    cout << " KAMU TERELIMINASI di babak " << b + 1 << "!\n";
                    cout << " Posisi akhir: peringkat " << peserta / 2 + 1
                         << " - " << peserta << " dari " << PESERTA_AWAL << "\n";
                    cout << " Skor akhir: " << skor << "\n";
                    cout << "*************************************\n";
                    simpanSkor(file, skor);
                    return;
                }
            }
        }

        if (b < TOTAL - 1)
            cout << "\nLOLOS! " << peserta / 2 << " peserta lanjut ke babak berikutnya.\n";
    }

    skor += kartu ? 100 : 0;
    cout << "\n=====================================\n";
    cout << "  SELAMAT! KAMU JUARA 1!\n";
    if (kartu) cout << "  Bonus Kartu Penyelamat utuh: +100\n";
    cout << "  Skor akhir: " << skor << "\n";
    cout << "=====================================\n";
    simpanSkor(file, skor);
}

// ---------- Menu ----------
int main() {
    while (true) {
        string namaA, namaK; int rekorA, rekorK;
        muatSkor(FILE_ANGKA, namaA, rekorA);
        muatSkor(FILE_KATA,  namaK, rekorK);

        cout << "\n=====================================\n";
        cout << "        KUMPULAN GAME TEBAK-TEBAKAN\n";
        cout << "=====================================\n";
        cout << "  Rekor Tebak Angka: " << rekorA << " (" << namaA << ")\n";
        cout << "  Rekor Tebak Kata : " << rekorK << " (" << namaK << ")\n";
        cout << "\n1. Game Tebak Angka\n2. Game Tebak Kata\n3. Keluar\n";

        int m = bacaAngka("Pilih menu: ", 1, 3);
        if (m == 1)      turnamen("TEBAK ANGKA", FILE_ANGKA, babakAngka);
        else if (m == 2) turnamen("TEBAK KATA",  FILE_KATA,  babakKata);
        else { cout << "Sampai jumpa!\n"; break; }
    }
    return 0;
}