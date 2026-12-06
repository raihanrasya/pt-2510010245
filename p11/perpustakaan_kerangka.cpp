// Perpustakaan Mini (kerangka), Pertemuan 11: Perancangan Top-Down. Tahap 1 rancangan.md.
// Konstanta, semua prototipe sesuai tabel fungsi, main lengkap, sepuluh fungsi berupa stub.
// Stub hanya mengumumkan dirinya dan mengembalikan nilai aman; detail dirinci di tahap 2-4.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BUKU = 20;

// Tingkat 1: sub-masalah yang dipanggil main
void tampilkanDaftar(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
// Tingkat 2: pembantu (bacaBulat juga dipakai main)
int bacaBulat(const string &label, int bawah, int atas);
string bacaTeks(const string &label);
void cetakKepala();
void cetakBaris(int nomor, const string &judul, const string &pengarang, bool tersedia);
int hitungTersedia(const bool tersedia[], int jumlah);
bool cocokJudul(const string &judul, const string &kata);

int main() {
    string judul[MAKS_BUKU] = {"Laskar Pelangi", "Bumi Manusia", "Negeri 5 Menara",
                               "Filosofi Teras", "Dilan 1990", "Algoritma dan Pemrograman"};
    string pengarang[MAKS_BUKU] = {"Andrea Hirata", "Pramoedya A. Toer", "Ahmad Fuadi",
                                   "Henry Manampiring", "Pidi Baiq", "Rinaldi Munir"};
    bool tersedia[MAKS_BUKU] = {true, true, true, true, false, true};
    int jumlah_buku = 6;

    int pilihan = 0;
    do {
        cout << "\n=== Perpustakaan Mini ===\n";
        cout << "1. Daftar buku\n";
        cout << "2. Pinjam buku\n";
        cout << "3. Kembalikan buku\n";
        cout << "4. Cari judul\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanDaftar(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 2:
                pinjamBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 3:
                kembalikanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 4:
                cariJudul(judul, pengarang, tersedia, jumlah_buku);
                break;
            default:
                cout << "Perpustakaan ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

// Mencetak seluruh buku bernomor beserta statusnya dan ringkasan jumlah tersedia.
void tampilkanDaftar(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    cout << "[stub] tampilkanDaftar\n";
}

// Memilih satu buku dari daftar lalu menandainya dipinjam bila masih tersedia.
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    cout << "[stub] pinjamBuku\n";
}

// Memilih satu buku dari daftar lalu menandainya tersedia bila memang sedang dipinjam.
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    cout << "[stub] kembalikanBuku\n";
}

// Mencetak semua buku yang judulnya memuat kata kunci (huruf besar/kecil diabaikan).
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    cout << "[stub] cariJudul\n";
}

// Pembacaan aman bilangan bulat dalam rentang bawah..atas.
// Stub: belum membaca apa pun, langsung mengembalikan bawah (di main = 0, menu langsung selesai).
int bacaBulat(const string &label, int bawah, int atas) {
    cout << "[stub] bacaBulat " << label << " -> " << bawah << "\n";
    return bawah;
}

// Membaca satu baris teks yang tidak kosong.
string bacaTeks(const string &label) {
    cout << "[stub] bacaTeks\n";
    return "";
}

// Mencetak baris judul kolom daftar buku.
void cetakKepala() {
    cout << "[stub] cetakKepala\n";
}

// Mencetak satu baris buku: nomor, judul, pengarang, dan statusnya.
void cetakBaris(int nomor, const string &judul, const string &pengarang, bool tersedia) {
    cout << "[stub] cetakBaris\n";
}

// Menghitung banyaknya buku yang berstatus tersedia.
int hitungTersedia(const bool tersedia[], int jumlah) {
    cout << "[stub] hitungTersedia\n";
    return 0;
}

// Benar bila judul memuat kata (tanpa membedakan huruf besar/kecil).
bool cocokJudul(const string &judul, const string &kata) {
    cout << "[stub] cocokJudul\n";
    return false;
}
