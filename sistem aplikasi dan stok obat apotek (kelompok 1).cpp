bagian 1
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Obat {
    string nama;
    string jenis;
    string dosis;
    int stok;
    int harga;
    string supplier;
};

vector<Obat> daftarObat;

// ================= REGISTRASI OBAT =================
void registrasiObat() {
    Obat o;

    cin.ignore();
    cout << "Nama Obat   : ";
    getline(cin, o.nama);
    cout << "Jenis Obat  : ";
    getline(cin, o.jenis);
    cout << "Dosis       : ";
    getline(cin, o.dosis);
    cout << "Harga       : ";
    cin >> o.harga;
    cout << "Stok        : ";
    cin >> o.stok;
    cin.ignore();
    cout << "Supplier    : ";
    getline(cin, o.supplier);

    // Cek kelengkapan data
    if (o.nama == "" || o.jenis == "" || o.dosis == "" ||
        o.harga <= 0 || o.stok <= 0 || o.supplier == "") {
        cout << "Data tidak lengkap! Obat tidak disimpan.\n";
        return;
    }

    daftarObat.push_back(o);
    cout << "Data obat berhasil disimpan.\n";
}

// ================= PENGECEKAN STOK =================
void cekStokObat() {
    if (daftarObat.empty()) {
        cout << "Belum ada data obat.\n";
        return;
    }

    cin.ignore();
    string nama;
    cout << "Masukkan nama obat: ";
    getline(cin, nama);

    for (int i = 0; i < daftarObat.size(); i++) {
        if (daftarObat[i].nama == nama) {
            cout << "Stok saat ini: " << daftarObat[i].stok << endl;

            if (daftarObat[i].stok < 10) {
                cout << "Status: STOK MENIPIS\n";
                cout << "Jumlah obat datang dari supplier: ";
                int tambah;
                cin >> tambah;

                if (tambah > 0) {
                    daftarObat[i].stok += tambah;
                    cout << "Stok berhasil diperbarui.\n";
                }
            } else {
                cout << "Status: STOK AMAN\n";
            }
            return;
        }
    }

    cout << "Obat tidak ditemukan.\n";
}

// ================= HAPUS DATA OBAT =================
void hapusObat() {
    if (daftarObat.empty()) {
        cout << "Tidak ada data obat.\n";
        return;
    }

    cin.ignore();
    string nama, password;
    cout << "Nama obat yang akan dihapus: ";
    getline(cin, nama);
    cout << "Masukkan password: ";
    getline(cin, password);

    if (password != "admin") {
        cout << "Password salah!\n";
        return;
    }

    cout << "Apakah Anda yakin? (ya/tidak): ";
    string konfirmasi;
    cin >> konfirmasi;

    if (konfirmasi == "ya") {
        for (int i = 0; i < daftarObat.size(); i++) {
            if (daftarObat[i].nama == nama) {
                daftarObat.erase(daftarObat.begin() + i);
                cout << "Data obat berhasil dihapus.\n";
                return;
            }
        }
        cout << "Obat tidak ditemukan.\n";
    } else {
        cout << "Penghapusan dibatalkan.\n";
    }
}

// ================= TAMPILKAN DATA =================
void tampilkanObat() {
    cout << "\n=== DATA OBAT ===\n";
    for (int i = 0; i < daftarObat.size(); i++) {
        cout << "Nama     : " << daftarObat[i].nama << endl;
        cout << "Jenis    : " << daftarObat[i].jenis << endl;
        cout << "Dosis    : " << daftarObat[i].dosis << endl;
        cout << "Harga    : " << daftarObat[i].harga << endl;
        cout << "Stok     : " << daftarObat[i].stok << endl;
        cout << "Supplier : " << daftarObat[i].supplier << endl;
        cout << "----------------------\n";
    }
}

// ================= MAIN =================
int main() {
    int pilihan;

    do {
        cout << "\n=== MENU SISTEM APOTEK ===\n";
        cout << "1. Registrasi Data Obat\n";
        cout << "2. Pengecekan Stok Obat\n";
        cout << "3. Penghapusan Data Obat\n";
        cout << "4. Lihat Data Obat\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: registrasiObat(); break;
            case 2: cekStokObat(); break;
            case 3: hapusObat(); break;
            case 4: tampilkanObat(); break;
            case 5: cout << "Program selesai.\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 5);

    return 0;
}


bagian 2
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ================= STRUKTUR DATA =================
struct Obat {
    string nama;
    int stok;
    int harga;
};

struct Transaksi {
    string namaObat;
    int jumlah;
    int totalHarga;
};

struct Retur {
    string namaObat;
    int jumlah;
    string alasan;
};

vector<Obat> daftarObat;
vector<Transaksi> daftarTransaksi;
vector<Retur> daftarRetur;

// ================= INISIALISASI =================
void inisialisasiObat() {
    Obat o1 = {"Paracetamol", 50, 5000};
    Obat o2 = {"Amoxicillin", 30, 10000};
    Obat o3 = {"Vitamin C", 100, 7000};

    daftarObat.push_back(o1);
    daftarObat.push_back(o2);
    daftarObat.push_back(o3);
}

// ================= CARI OBAT =================
int cariIndexObat(string nama) {
    for (int i = 0; i < daftarObat.size(); i++) {
        if (daftarObat[i].nama == nama)
            return i;
    }
    return -1;
}

// ================= PENJUALAN OBAT =================
void penjualanObat() {
    string nama;
    int jumlah;

    cin.ignore();
    cout << "Input obat yang dibeli pelanggan: ";
    getline(cin, nama);

    int index = cariIndexObat(nama);
    if (index == -1) {
        cout << "Obat tidak ditemukan.\n";
        return;
    }

    cout << "Jumlah: ";
    cin >> jumlah;

    // Cek stok cukup?
    if (daftarObat[index].stok < jumlah) {
        cout << "Stok tidak cukup.\n";
        return;
    }

    // Hitung total harga
    int total = daftarObat[index].harga * jumlah;

    // Kurangi stok
    daftarObat[index].stok -= jumlah;

    // Simpan transaksi
    Transaksi t;
    t.namaObat = nama;
    t.jumlah = jumlah;
    t.totalHarga = total;
    daftarTransaksi.push_back(t);

    // Cetak struk
    cout << "\n=== STRUK TRANSAKSI ===\n";
    cout << "Obat   : " << nama << endl;
    cout << "Jumlah : " << jumlah << endl;
    cout << "Total  : Rp " << total << endl;
}

// ================= PEMESANAN OBAT =================
void pemesananObat() {
    int stokMinimum = 10;
    bool adaPesanan = false;

    // Cek stok minimum
    for (int i = 0; i < daftarObat.size(); i++) {
        if (daftarObat[i].stok < stokMinimum) {
            cout << "Stok menipis: " << daftarObat[i].nama << endl;
            adaPesanan = true;
        }
    }

    if (!adaPesanan) {
        cout << "Semua stok aman.\n";
        return;
    }

    cout << "Kirim pesanan ke supplier? (ya/tidak): ";
    string konfirmasi;
    cin >> konfirmasi;

    if (konfirmasi == "ya") {
        for (int i = 0; i < daftarObat.size(); i++) {
            if (daftarObat[i].stok < stokMinimum) {
                daftarObat[i].stok += 50; // stok datang dari supplier
            }
        }
        cout << "Pesanan dikirim dan diterima.\n";
    } else {
        cout << "Pemesanan dibatalkan.\n";
    }
}

// ================= RETUR OBAT =================
void returObat() {
    string nama, alasan;
    int jumlah;

    cin.ignore();
    cout << "Identifikasi obat rusak/kedaluwarsa/salah kirim\n";
    cout << "Nama obat: ";
    getline(cin, nama);

    int index = cariIndexObat(nama);
    if (index == -1) {
        cout << "Obat tidak ditemukan.\n";
        return;
    }

    cout << "Jumlah retur: ";
    cin >> jumlah;

    cin.ignore();
    cout << "Alasan retur: ";
    getline(cin, alasan);

    cout << "Supplier menerima retur? (ya/tidak): ";
    string diterima;
    cin >> diterima;

    if (diterima == "ya") {
        daftarObat[index].stok -= jumlah;

        Retur r;
        r.namaObat = nama;
        r.jumlah = jumlah;
        r.alasan = alasan;
        daftarRetur.push_back(r);

        cout << "Retur berhasil diproses.\n";
    } else {
        cout << "Retur ditolak.\n";
        cout << "Alasan: " << alasan << endl;
    }
}

// ================= MAIN =================
int main() {
    inisialisasiObat();

    int pilihan;
    do {
        cout << "\n=== MENU APOTEK ===\n";
        cout << "1. Penjualan Obat\n";
        cout << "2. Pemesanan Obat ke Supplier\n";
        cout << "3. Retur Obat ke Supplier\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: penjualanObat(); break;
            case 2: pemesananObat(); break;
            case 3: returObat(); break;
            case 4: cout << "Program selesai.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 4);

    return 0;
}

bagian 3
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ================= STRUKTUR DATA =================
struct Obat {
    string nama;
    int stok;
    int tahunKedaluwarsa;
};

vector<Obat> daftarObat;

// ================= INISIALISASI DATA =================
void inisialisasiObat() {
    Obat o1;
    o1.nama = "Paracetamol";
    o1.stok = 50;
    o1.tahunKedaluwarsa = 2026;

    Obat o2;
    o2.nama = "Amoxicillin";
    o2.stok = 30;
    o2.tahunKedaluwarsa = 2023;

    Obat o3;
    o3.nama = "Vitamin C";
    o3.stok = 100;
    o3.tahunKedaluwarsa = 2025;

    daftarObat.push_back(o1);
    daftarObat.push_back(o2);
    daftarObat.push_back(o3);
}

// ================= LOGIN =================
bool login() {
    string username, password;

    cout << "=== LOGIN PENGGUNA ===\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    if (username == "admin" && password == "12345") {
        cout << "Login berhasil.\n";
        return true;
    } else {
        cout << "Login salah! Silakan ulangi.\n";
        return false;
    }
}

// ================= CEK KEDALUWARSA =================
void kelolaObatKedaluwarsa() {
    int tahunSekarang;
    cout << "Masukkan tahun sekarang: ";
    cin >> tahunSekarang;

    cout << "\n=== PENGECEKAN OBAT KEDALUWARSA ===\n";

    for (int i = 0; i < daftarObat.size(); i++) {
        if (daftarObat[i].tahunKedaluwarsa < tahunSekarang) {
            cout << "Obat kedaluwarsa: " << daftarObat[i].nama << endl;
            daftarObat[i].stok = 0; // dikeluarkan dari stok
        }
    }

    cout << "Laporan obat rusak/kedaluwarsa telah dibuat.\n";
}

// ================= LAPORAN STOK =================
void laporanStok() {
    int pilihan;
    cout << "\nPilih jenis laporan:\n";
    cout << "1. Harian\n";
    cout << "2. Mingguan\n";
    cout << "3. Bulanan\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    cout << "\n=== LAPORAN STOK ===\n";
    for (int i = 0; i < daftarObat.size(); i++) {
        cout << "Nama Obat : " << daftarObat[i].nama << endl;
        cout << "Stok      : " << daftarObat[i].stok << endl;
        cout << "Exp Tahun : " << daftarObat[i].tahunKedaluwarsa << endl;
        cout << "---------------------\n";
    }

    cout << "Laporan berhasil digenerate dan ditampilkan.\n";
}

// ================= MENU DASHBOARD =================
void dashboard() {
    int pilihan;
    do {
        cout << "\n=== DASHBOARD SISTEM ===\n";
        cout << "1. Pengelolaan Obat Kedaluwarsa\n";
        cout << "2. Pembuatan Laporan Stok\n";
        cout << "3. Logout\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                kelolaObatKedaluwarsa();
                break;
            case 2:
                laporanStok();
                break;
            case 3:
                cout << "Logout berhasil.\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 3);
}

// ================= MAIN =================
int main() {
    inisialisasiObat();

    // Login sampai benar
    while (!login()) {
        // diminta mengulang login
    }

    dashboard();
    return 0;
}






