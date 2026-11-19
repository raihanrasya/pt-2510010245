// SiNilai v0.7 (refactoring dari v0.6): sembilan fungsi, satu tugas untuk tiap fungsi.
// Aturan main: nilai tunggal dikembalikan dengan return, beberapa nilai sekaligus diisi lewat
// parameter referensi, dan semua data berpindah lewat parameter (tidak ada variabel global).
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// Konstanta saja yang berada di luar fungsi; nilainya tidak pernah berubah.
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

int main() {
    cout << "=== SiNilai v0.7 ===\n";
    const int total = bacaJumlah();
    cout << fixed << setprecision(2);

    double akumulasi = 0;
    int lulus_n = 0;
    int tally[5] = {0, 0, 0, 0, 0};  // penghitung huruf A, B, C, D, E
    double terbaik = -1;
    string nama_terbaik;

    int no = 1;
    do {
        string nama;
        string npm;
        double hadir = 0;
        double tugas = 0;
        double ujian1 = 0;
        double ujian2 = 0;

        cout << "\n--- Mahasiswa ke-" << no << " dari " << total << " ---\n";
        bacaData(nama, npm, hadir, tugas, ujian1, ujian2);

        const double skor = hitungNilaiAkhir(hadir, tugas, ujian1, ujian2);
        const string mutu = hurufMutu(skor);
        const bool lulus = skor >= 60;
        cetakBaris(nama, skor, mutu, lulus);

        akumulasi += skor;
        lulus_n += lulus ? 1 : 0;
        perbaruiPenghitung(mutu[0], tally[0], tally[1], tally[2], tally[3], tally[4]);
        if (skor > terbaik) {
            terbaik = skor;
            nama_terbaik = nama;
        }
        no++;
    } while (no <= total);

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << total << "\n";
    cout << "Lulus            : " << lulus_n << "\n";
    cout << "Belum lulus      : " << total - lulus_n << "\n";
    cout << "Rata-rata kelas  : " << akumulasi / total << "\n";
    cout << "Tertinggi        : " << nama_terbaik << " (" << terbaik << ")\n";
    cetakSebaran(tally[0], tally[1], tally[2], tally[3], tally[4]);
    return 0;
}

// Menanyakan jumlah mahasiswa sampai dijawab bilangan bulat >= 1.
int bacaJumlah() {
    int hasil = 0;
    cout << "Jumlah mahasiswa (paling sedikit 1): ";
    for (;;) {
        cin >> hasil;
        if (!cin.fail() && hasil >= 1) {
            break;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Coba lagi: ";
    }
    cin.ignore(1000, '\n');
    return hasil;
}

// Menanyakan nama sampai sah (ada huruf, tanpa angka), lalu merapikan huruf besar-kecilnya.
string bacaNama() {
    string nama;
    bool diterima = false;
    while (!diterima) {
        cout << "Nama      : ";
        getline(cin, nama);

        size_t posisi_huruf = nama.find_first_not_of(' ');
        bool berisi_angka = false;
        for (char ch : nama) {
            berisi_angka = berisi_angka || isdigit(ch);
        }

        if (posisi_huruf == string::npos) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (berisi_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            diterima = true;
        }
    }

    // Tahap 1: semua huruf kecil. Tahap 2: huruf pertama tiap kata dibesarkan.
    for (char& ch : nama) {
        ch = tolower(ch);
    }
    for (size_t i = 0; i < nama.size(); i++) {
        if (nama[i] != ' ' && (i == 0 || nama[i - 1] == ' ')) {
            nama[i] = toupper(nama[i]);
        }
    }
    return nama;
}

// Dipakai empat kali dengan label berbeda; validasinya cukup ditulis dan diperbaiki sekali.
double bacaKomponen(string label) {
    double angka = 0;
    cout << label << " : ";
    cin >> angka;
    while (cin.fail() || !(angka >= 0 && angka <= 100)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 100. " << label << " : ";
        cin >> angka;
    }
    return angka;
}

// Tidak ada return: variabel-variabel milik pemanggil diisi langsung lewat referensi.
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama();
    cout << "NPM       : ";
    getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    const double komponen[4] = {kehadiran, mingguan, uts, uas};
    const double bobot[4] = {BOBOT_KEHADIRAN, BOBOT_MINGGUAN, BOBOT_UTS, BOBOT_UAS};
    double jumlah = 0;
    for (int i = 0; i < 4; i++) {
        jumlah += komponen[i] * bobot[i];
    }
    return jumlah;
}

// Tabel batas bawah dari yang tertinggi; return pertama yang cocok menghentikan fungsi.
string hurufMutu(double nilai_akhir) {
    const double batas[6] = {85, 80, 75, 70, 60, 50};
    const string huruf[6] = {"A", "B+", "B", "C+", "C", "D"};
    for (int i = 0; i < 6; i++) {
        if (nilai_akhir >= batas[i]) {
            return huruf[i];
        }
    }
    return "E";
}

void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus) {
    const string status = lulus ? "Lulus" : "Belum lulus";
    cout << "  " << left << setw(20) << nama << right << setw(7) << nilai_akhir
         << "  " << left << setw(3) << huruf << status << "\n";
}

// a sampai e menunjuk penghitung milik pemanggil (di main: elemen tally), bukan salinannya.
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    if (awal == 'A') {
        a++;
    } else if (awal == 'B') {
        b++;
    } else if (awal == 'C') {
        c++;
    } else if (awal == 'D') {
        d++;
    } else {
        e++;
    }
}

// Semua parameter pass by value: yang dilakukan hanya membaca dan mencetak.
void cetakSebaran(int a, int b, int c, int d, int e) {
    const int jumlah[5] = {a, b, c, d, e};
    cout << "Sebaran huruf mutu:\n";
    for (int k = 0; k < 5; k++) {
        cout << "  " << "ABCDE"[k] << " : " << string(jumlah[k], '#') << " (" << jumlah[k] << ")\n";
    }
}
