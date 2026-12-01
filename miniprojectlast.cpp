#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// STRUCT digunakan untuk mengelompokkan data buku
struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

// ARRAY STRUCT digunakan untuk menyimpan beberapa data buku
Buku buku[7] = {
    {"01", "Laskar_Pelangi", "Andrea_Hirata", "Bentang", true},
    {"02", "Bumi", "Tere_Liye", "Gramedia", false},
    {"03", "Dilan_1990", "Pidi_Baiq", "Pastel", false},
    {"04", "Laut_Bercerita", "Leila_Chudori", "Kepustakaan", true},
    {"05", "Negeri_5_Menara", "Ahmad_Fuadi", "Gramedia", true},
    {"06", "Sang_Pemimpi", "Andrea_Hirata", "Bentang", true},
    {"07", "Perahu_Kertas", "Dee_Lestari", "Bentang", true}
};

string namaSiswa = "Andi";

// FUNCTION untuk menghitung jumlah buku yang sedang dipinjam
int hitungPinjaman() {
    int jumlah = 0;

    // FOR digunakan untuk memeriksa seluruh data buku
    for (int i = 0; i < 7; i++) {
        if (buku[i].tersedia == false) {
            jumlah++;
        }
    }

    return jumlah;
}

// FUNCTION untuk mencari buku berdasarkan ID
int cariBuku(string id) {
    for (int i = 0; i < 7; i++) {
        if (buku[i].id == id) {
            return i;
        }
    }

    return -1;
}

// FUNCTION untuk menampilkan seluruh data buku
void tampilkanBuku() {
    cout << "================ DAFTAR BUKU ================" << endl;
    cout << left << setw(8) << "ID";
    cout << setw(25) << "Judul";
    cout << setw(22) << "Pengarang";
    cout << setw(15) << "Penerbit";
    cout << "Status" << endl;

    for (int i = 0; i < 7; i++) {
        cout << left << setw(8) << buku[i].id;
        cout << setw(25) << buku[i].judul;
        cout << setw(22) << buku[i].pengarang;
        cout << setw(15) << buku[i].penerbit;

        // IF-ELSE digunakan untuk menentukan status buku
        if (buku[i].tersedia == true) {
            cout << "Available";
        } else {
            cout << "Dipinjam";
        }

        cout << endl;
    }
}

// FUNCTION untuk menampilkan buku yang sedang dipinjam siswa
void tampilkanPinjaman() {
    cout << "===== DATA PINJAMAN SISWA =====" << endl;
    cout << "Nama siswa: " << namaSiswa << endl;
    cout << "Jumlah pinjaman: " << hitungPinjaman() << endl;
    cout << "Buku yang sedang dipinjam:" << endl;

    bool ada = false;

    for (int i = 0; i < 7; i++) {
        if (buku[i].tersedia == false) {
            cout << buku[i].id << " - ";
            cout << buku[i].judul << endl;
            ada = true;
        }
    }

    if (ada == false) {
        cout << "Tidak ada buku yang dipinjam" << endl;
    }
}

// FUNCTION untuk menjalankan proses peminjaman buku
void pinjamBuku() {

    // IF digunakan untuk membatasi maksimal 2 buku
    if (hitungPinjaman() >= 2) {
        cout << "Pinjaman ditolak, sudah pinjam 2 buku" << endl;
        return;
    }

    string id;

    cout << "Masukkan ID buku yang ingin dipinjam: ";
    cin >> id;

    int index = cariBuku(id);

    // IF-ELSE digunakan untuk mengecek ID dan ketersediaan buku
    if (index == -1) {
        cout << "Invalid input, ID buku tidak ditemukan" << endl;
    }
    else if (buku[index].tersedia == false) {
        cout << "Buku tidak tersedia untuk dipinjam" << endl;
    }
    else {
        buku[index].tersedia = false;
        cout << "Peminjaman berhasil" << endl;
    }
}

// FUNCTION untuk menjalankan proses pengembalian buku
void kembalikanBuku() {
    string id;

    cout << "Masukkan ID buku yang dikembalikan: ";
    cin >> id;

    int index = cariBuku(id);

    if (index == -1) {
        cout << "ID buku tidak ditemukan" << endl;
    }
    else if (buku[index].tersedia == true) {
        cout << "Buku ini tidak sedang dipinjam" << endl;
    }
    else {
        buku[index].tersedia = true;
        cout << "Pengembalian berhasil" << endl;
    }
}

// MAIN merupakan program utama
int main() {
    char pilihan;

    // DO-WHILE digunakan agar menu terus muncul sampai pengguna keluar
    do {
        cout << "====================================" << endl;
        cout << "   SISTEM PEMINJAMAN PERPUSTAKAAN" << endl;
        cout << "====================================" << endl;
        cout << "T. Lihat tabel buku" << endl;
        cout << "S. Lihat pinjaman saya" << endl;
        cout << "P. Pinjam buku" << endl;
        cout << "K. Kembalikan buku" << endl;
        cout << "L. Keluar" << endl;
        cout << "====================================" << endl;
        cout << "Masukkan pilihan: ";
        cin >> pilihan;

        // SWITCH-CASE digunakan untuk menjalankan menu sesuai pilihan
        switch (pilihan) {
            case 'T':
            case 't':
                tampilkanBuku();
                break;

            case 'S':
            case 's':
                tampilkanPinjaman();
                break;

            case 'P':
            case 'p':
                pinjamBuku();
                break;

            case 'K':
            case 'k':
                kembalikanBuku();
                break;

            case 'L':
            case 'l':
                cout << "Program ditutup, terima kasih" << endl;
                break;

            // DEFAULT dijalankan jika input tidak sesuai menu
            default:
                cout << "Invalid input, silakan pilih menu kembali" << endl;
        }

    } while (pilihan != 'L' && pilihan != 'l');

    return 0;
}