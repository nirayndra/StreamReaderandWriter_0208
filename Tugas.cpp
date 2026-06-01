#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <stdexcept>

using namespace std;

// 1. struktur kelas toko elektronik (etalase)
class TokoElektronik {
private:
    // menggunakan std::array kapasitas 3 supaya mendukung method .at()
    array<string, 3> etalase;

public:
    // constructor untuk mengisi data awal secara otomatis
    TokoElektronik() {
        etalase[0] = "Laptop ASUS ROG";
        etalase[1] = "Smartphone Samsung S24";
        etalase[2] = "Smart TV LG 43 Inch";
    }

    // method untuk mengambil produk berdasarkan nomor rak
    string ambilProduk(size_t nomorRak) {
        try {
            // mengakses indeks menggunakan .at() untuk memicu out_of_range jika melosot
            return etalase.at(nomorRak);
        }
        catch (const out_of_range& e) {
            // 2. mekanisme exception handling
            // menangkap out_of_range bawaan, lalu melempar pesan kustom bertipe string
            throw string("Gagal Mengambil Barang : Rak nomor " + to_string(nomorRak) + " kosong atau tidak tersedia!");
        }
    }
};

// 3. fitur manajemen gudang berbasis file (crud)

// fungsi helper untuk menampilkan semua barang saat menu dibuka (read)
void tampilkanGudang() {
    ifstream fileBaca("gudang.txt");
    string namaBarang;
    int nomor = 1;

    cout << "\n=== daftar barang di gudang (gudang.txt) ===\n";
    if (!fileBaca.is_open()) {
        cout << "[gudang masih kosong / file belum dibuat]\n";
        return;
    }

    // membaca file baris demi baris
    bool adaBarang = false;
    while (getline(fileBaca, namaBarang)) {
        if (!namaBarang.empty()) {
            cout << nomor << ". " << namaBarang << endl;
            nomor++;
            adaBarang = true;
        }
    }
    if (!adaBarang) {
        cout << "[gudang kosong]\n";
    }
    fileBaca.close();
    cout << "===========================================\n";
}

// fungsi tambah barang (create)
void tambahBarang() {
    ofstream fileTulis("gudang.txt", ios::app); // ios::app artinya append (nambah di bawahnya)
    string namaBarang;

    cout << "masukkan nama barang baru: ";
    cin.ignore(); // membersihkan buffer input
    getline(cin, namaBarang);

    if (!namaBarang.empty()) {
        fileTulis << namaBarang << endl;
        cout << "barang berhasil ditambahkan ke gudang!\n";
    }
    fileTulis.close();
}

// fungsi update barang
void updateBarang() {
    tampilkanGudang();
    ifstream fileBaca("gudang.txt");
    if (!fileBaca.is_open()) return;

    // baca semua data ke memori dulu menggunakan array bantuan sementara
    string baris;
    string listBarang[100];
    int totalBarang = 0;

    while (getline(fileBaca, baris)) {
        if (!baris.empty()) {
            listBarang[totalBarang] = baris;
            totalBarang++;
        }
    }
    fileBaca.close();

    if (totalBarang == 0) return;

    int pilihan;
    cout << "pilih nomor barang yang ingin diubah: ";
    cin >> pilihan;

    if (pilihan > 0 && pilihan <= totalBarang) {
        cout << "masukkan nama baru untuk '" << listBarang[pilihan - 1] << "': ";
        cin.ignore();
        getline(cin, listBarang[pilihan - 1]);

        // tulis ulang semua data yang baru ke file
        ofstream fileTulis("gudang.txt");
        for (int i = 0; i < totalBarang; i++) {
            fileTulis << listBarang[i] << endl;
        }
        fileTulis.close();
        cout << "data barang berhasil diperbarui!\n";
    } else {
        cout << "nomor barang tidak valid!\n";
    }
}

// fungsi delete barang
void deleteBarang() {
    tampilkanGudang();
    ifstream fileBaca("gudang.txt");
    if (!fileBaca.is_open()) return;

    string baris;
    string listBarang[100];
    int totalBarang = 0;

    while (getline(fileBaca, baris)) {
        if (!baris.empty()) {
            listBarang[totalBarang] = baris;
            totalBarang++;
        }
    }
    fileBaca.close();

    if (totalBarang == 0) return;

    int pilihan;
    cout << "pilih nomor barang yang ingin dihapus: ";
    cin >> pilihan;

    if (pilihan > 0 && pilihan <= totalBarang) {
        // tulis kembali semua barang kecuali yang dipilih untuk dihapus
        ofstream fileTulis("gudang.txt");
        for (int i = 0; i < totalBarang; i++) {
            if (i != (pilihan - 1)) {
                fileTulis << listBarang[i] << endl;
            }
        }
        fileTulis.close();
        cout << "barang berhasil dihapus dari gudang!\n";
    } else {
        cout << "nomor barang tidak valid!\n";
    }
}

// fungsi jalankan simulasi etalase (exception handling)
void jalankanSimulasiEtalase(TokoElektronik& toko) {
    cout << "\n=== simulasi pengambilan barang etalase ===\n";

    // skenario 1: ambil indeks ke-1 (harus sukses)
    cout << "[skenario 1] mengambil barang di rak indeks ke-1...\n";
    try {
        string barang = toko.ambilProduk(1);
        cout << "hasil: sukses mengambil -> " << barang << "\n\n";
    }
    catch (const string& pesanError) {
        // menangkap pesan error kustom bertipe string
        cout << "hasil: terjadi error -> " << pesanError << "\n\n";
    }

    // skenario 2: ambil indeks ke-5 (harus gagal)
    cout << "[skenario 2] mengambil barang di rak indeks ke-5...\n";
    try {
        string barang = toko.ambilProduk(5);
        cout << "hasil: sukses mengambil -> " << barang << "\n\n";
    }
    catch (const string& pesanError) {
        // menangkap pesan error kustom yang di-throw dari kelas TokoElektronik
        cout << "hasil: terjadi error -> " << pesanError << "\n\n";
    }
    cout << "===========================================\n";
}

// 4. pengujian pada fungsi main()
int main() {
    TokoElektronik tokoGibran;
    int pilihanMenu;

    do {
        // otomatis menampilkan daftar barang gudang setiap menu utama terbuka
        tampilkanGudang();

        cout << "\n--- menu utama toko gibran jaya ---\n";
        cout << "1. tambah barang gudang (create)\n";
        cout << "2. ubah barang gudang (update)\n";
        cout << "3. hapus barang gudang (delete)\n";
        cout << "4. jalankan simulasi etalase (exception handling)\n";
        cout << "5. keluar aplikasi\n";
        cout << "pilih opsi (1-5): ";
        cin >> pilihanMenu;

        switch (pilihanMenu) {
            case 1:
                tambahBarang();
                break;
            case 2:
                updateBarang();
                break;
            case 3:
                deleteBarang();
                break;
            case 4:
                jalankanSimulasiEtalase(tokoGibran);
                break;
            case 5:
                cout << "terima kasih telah menggunakan sistem toko gibran jaya!\n";
                break;
            default:
                cout << "pilihan tidak tersedia. silakan coba lagi.\n";
        }

        cout << "\n";
    } while (pilihanMenu != 5);

    return 0;
}