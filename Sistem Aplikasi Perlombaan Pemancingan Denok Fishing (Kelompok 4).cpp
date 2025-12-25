#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Pemancing {
    string nama;
    int sesi;
    int noLapak;
    double beratIkan;
    bool sudahBayar;
};

vector<Pemancing> daftarPeserta;
const int BIAYA_DAFTAR = 60000;
const int KAPASITAS_MAX = 40;

void pendaftaran() {
    if (daftarPeserta.size() >= KAPASITAS_MAX) {
        cout << "Maaf, kuota penuh (Max 40 orang)!" << endl;
        return;
    }

    Pemancing p;
    cout << "\n--- FORM PENDAFTARAN DENOK FISHING ---" << endl;
    
    cout << "Masukkan Nama Pemancing: ";
    cin.ignore();
    getline(cin, p.nama);

    cout << "Pilih Sesi (1/2/3): ";
    cin >> p.sesi;

    p.noLapak = daftarPeserta.size() + 1; 
    p.beratIkan = 0;
    
    cout << "Total yang harus dibayar: Rp" << BIAYA_DAFTAR << endl;
    cout << "Pilih metode pembayaran (pilih nomor):" << endl;
    cout << "1. QRIS" << endl;
    cout << "2. DANA" << endl;
    cout << "3. GoPay" << endl;
    cout << "4. Batal Pembayaran" << endl;
    cout << "Pilihanmu: ";
    int metodeBayar;
    cin >> metodeBayar;

    bool pembayaranBerhasil = false;
    string namaMetodeBayar = "Belum Dibayar";

    switch (metodeBayar) {
        case 1:
            namaMetodeBayar = "QRIS";
            cout << "Memproses pembayaran via QRIS... (Scan QR Code di kasir ya!)" << endl;
            cout << "Pembayaran QRIS berhasil!" << endl;
            pembayaranBerhasil = true;
            break;
        case 2:
            namaMetodeBayar = "DANA";
            cout << "Memproses pembayaran via DANA... (Pastikan saldo cukup ya!)" << endl;
            cout << "Pembayaran DANA berhasil!" << endl;
            pembayaranBerhasil = true;
            break;
        case 3:
            namaMetodeBayar = "GoPay";
            cout << "Memproses pembayaran via GoPay... (Cek notifikasi di aplikasi GoPay-mu ya!)" << endl;
            cout << "Pembayaran GoPay berhasil!" << endl;
            pembayaranBerhasil = true;
            break;
        case 4:
            cout << "Pembayaran dibatalkan." << endl;
            pembayaranBerhasil = false;
            break;
        default:
            cout << "Pilihan tidak valid. Pembayaran dibatalkan." << endl;
            pembayaranBerhasil = false;
            break;
    }

    if (pembayaranBerhasil) {
        p.sudahBayar = true;
        daftarPeserta.push_back(p);
        
        cout << "\n[STRUK] Pendaftaran Berhasil!" << endl;
        cout << "Nama: " << p.nama << endl;
        cout << "Lapak: " << p.noLapak << endl;
        cout << "Metode Pembayaran: " << namaMetodeBayar << endl;
        cout << "Status: LUNAS" << endl;
    } else {
        cout << "Pendaftaran dibatalkan karena pembayaran tidak berhasil atau dibatalkan." << endl;
    }
}

void inputTangkapan() {
    string namaCari;
    cout << "\n--- INPUT HASIL TIMBANGAN (GALATAMA) ---" << endl;
    cout << "Masukkan Nama Pemancing: ";
    cin.ignore();
    getline(cin, namaCari);

    bool found = false;
    for (auto &p : daftarPeserta) {
        if (p.nama == namaCari) {
            cout << "Berat Ikan Sebelumnya: " << p.beratIkan << " kg" << endl;
            cout << "Masukkan Berat Ikan Baru (kg): ";
            cin >> p.beratIkan;
            found = true;
            cout << "Data tersimpan." << endl;
            break;
        }
    }
    if (!found) cout << "Peserta tidak ditemukan!" << endl;
}

bool compareBerat(const Pemancing &a, const Pemancing &b) {
    return a.beratIkan > b.beratIkan;
}

void lihatKlasemen() {
    if (daftarPeserta.empty()) {
        cout << "Belum ada peserta." << endl;
        return;
    }

    sort(daftarPeserta.begin(), daftarPeserta.end(), compareBerat);

    cout << "\n--- KLASEMEN SEMENTARA GALATAMA ---" << endl;
    cout << setfill('-') << setw(50) << "-" << setfill(' ') << endl;
    cout << setw(5) << "Rank" << setw(20) << "Nama" << setw(10) << "Lapak" << setw(10) << "Berat(Kg)" << endl;
    cout << setfill('-') << setw(50) << "-" << setfill(' ') << endl;

    int rank = 1;
    for (const auto &p : daftarPeserta) {
        cout << setw(5) << rank++ 
             << setw(20) << p.nama 
             << setw(10) << p.noLapak 
             << setw(10) << p.beratIkan << endl;
    }
}

int main() {
    int pilihan;
    char kembali;

    do {
        cout << "\n========================================" << endl;
        cout << "    SISTEM INFORMASI DENOK FISHING      " << endl;
        cout << "========================================" << endl;
        cout << "1. Pendaftaran Baru (Bayar & Tiket)" << endl;
        cout << "2. Input Timbangan Ikan (Lomba)" << endl;
        cout << "3. Lihat Klasemen & Data Peserta" << endl;
        cout << "4. Keluar" << endl;
        cout << "Pilihanmu [1-4]: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                pendaftaran();
                break;
            case 2:
                inputTangkapan();
                break;
            case 3:
                lihatKlasemen();
                break;
            case 4:
                cout << "Terima kasih sudah menggunakan layanan Denok Fishing. Sampai jumpa lagi!" << endl;
                return 0;
            default:
                cout << "Pilihan tidak valid. Tolong masukkan angka 1 sampai 4 ya!" << endl;
        }

        cout << "\nkembali ke menu utama? (y/n): ";
        cin >> kembali;

    } while (kembali == 'y' || kembali == 'Y');

    cout << "Terima kasih sudah menggunakan layanan Denok Fishing. Sampai jumpa lagi!" << endl;
    return 0;
}