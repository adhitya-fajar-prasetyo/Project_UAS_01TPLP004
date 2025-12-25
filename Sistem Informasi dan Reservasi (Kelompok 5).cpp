#include <iostream>
#include <string>
#include <vector>// Untuk menyimpan item menu dan pesanan
#include <iomanip>// untuk merapikan output seperti setw, setprecision
#include <sstream>// untuk tanggal dengan nama bulan)
#include <ctime>// Untuk mendapatkan tanggal dan waktu saat ini
#include <cstdlib>// Untuk system("clear") atau system("cls")

// Kode ini menggunakan standar C++17
// Pastikan anda telah menginstall MinGW untuk windows atau GCC untuk linux atau clang untuk macOS
// Gunakan : pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain  untuk menginstall MinGW di windows dengan MSYS2
// Gunakan : sudo apt-get install build-essential gdb   untuk menginstall GCC di linux
// Gunakan : xcode-select --install    untuk menginstall clang di macOS

// Kode ini dibuat untuk sistem manajemen kafe sederhana dan saya mengambil beberapa inspirasi dari komunitas pemrograman C++
// Kode ini sudah saya jelasin dengan komentar agar mudah dipahami oleh pembaca pemula
// -L.S dari kelompok 5 01TPLP004

using namespace std;

// Fungsi untuk membersihkan layar
inline void clearScreen() {
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
}

// Struktur item menu
struct MenuItem {
    int id;
    string name;
    double price;
};

// Struktur item pesanan
struct OrderItem {
    MenuItem item;
    int quantity;
};

// Struktur reservasi
struct Reservation {
    int reservationNumber;
    string customerName;
    string date;
    string time;
    int numberOfPeople;
};

// Struktur pembayaran
struct Payment {
    string method;
    double amount;
    double change;
    string paymentTime;
};

// Deklarasi fungsi
void displayMainMenu();
void displayMenuItems(const vector<MenuItem>& menu);
void displayOrder(const vector<OrderItem>& order);
void processOrder(vector<MenuItem>& menu, vector<OrderItem>& order, Reservation& reservation);
void processReservation(Reservation& reservation);
void processPayment(const vector<OrderItem>& order, const Reservation& reservation);
void printReceipt(const vector<OrderItem>& order, const Reservation& reservation, const Payment& payment);
string getCurrentDate();
string getCurrentTime();
string formatDateWithMonthName(const string& date);
int dateToComparable(const string& date);

// Fungsi utama program
int main() {
    vector<MenuItem> menu;
    vector<OrderItem> order;
    Reservation reservation = {0, "", "", "", 0};
    
    // Inisialisasi item menu
    menu.push_back((MenuItem){1, "Espresso", 15000});
    menu.push_back((MenuItem){2, "Es Jeruk", 5000});
    menu.push_back((MenuItem){3, "Es Teh", 5000});
    menu.push_back((MenuItem){4, "Karamel Latte ", 10000});
    menu.push_back((MenuItem){5, "Americano", 18000});
    menu.push_back((MenuItem){6, "IndoMie", 8000});
    menu.push_back((MenuItem){7, "Ayam PopCorn", 15000});
    menu.push_back((MenuItem){8, "Ayam Goreng", 10000});
    menu.push_back((MenuItem){9, "Jus", 6000});
    menu.push_back((MenuItem){10, "Kopi Hitam", 5000});
    
    int choice;
    bool running = true;
    
    clearScreen();
    cout << "==============================================" << endl;
    cout << "\t   WELCOME TO Yens Café 165" << endl;
    cout << "==============================================" << endl;
    
    while (running) {
        displayMainMenu();
        cout << "Masukkan pilihan Anda: ";
        cin >> choice;
        
        // Proses pilihan menu
        switch (choice) {
            case 1:
                // Opsi 1: Lihat menu
                clearScreen();
                displayMenuItems(menu);
                cout << "\nTekan enter untuk kembali...";
                cin.ignore();
                cin.get();
                clearScreen();
                break;
            case 2:
                // Opsi 2: Tambah pesanan
                clearScreen();
                processOrder(menu, order, reservation);
                clearScreen();
                break;
            case 3:
                // Opsi 3: Lihat pesanan
                clearScreen();
                displayOrder(order);
                cout << "\nTekan enter untuk kembali...";
                cin.ignore();
                cin.get();
                clearScreen();
                break;
            case 4:
                // Opsi 4: Proses pembayaran
                clearScreen();
                if (!order.empty()) {
                    processPayment(order, reservation);
                    order.clear();
                    reservation = (Reservation){0, "", "", "", 0};
                } else {
                    cout << "\nTidak ada pesanan untuk diproses!\n" << endl;
                    cout << "Tekan enter untuk kembali...";
                    cin.ignore();
                    cin.get();
                }
                clearScreen();
                break;
            case 5:
                // Opsi 5: Buat reservasi
                clearScreen();
                processReservation(reservation);
                cout << "\nTekan enter untuk kembali...";
                cin.ignore();
                cin.get();
                clearScreen();
                break;
            case 6:
                // Opsi 6: Keluar
                clearScreen();
                cout << "\nTerima kasih telah menggunakan sistem Yens Café 165!\n" << endl;
                running = false;
                break;
            default:
                // Pilihan tidak valid
                cout << "\nPilihan tidak valid! Silakan coba lagi.\n" << endl;
                cout << "Tekan enter untuk melanjutkan...";
                cin.ignore();
                cin.get();
                clearScreen();
        }
    }
    
    return 0;
}

// Tampilkan menu utama
void displayMainMenu() {
    cout << "\n================= MENU UTAMA =================" << endl;
    cout << "1. Lihat Menu" << endl;
    cout << "2. Tambah Pesanan" << endl;
    cout << "3. Lihat Pesanan" << endl;
    cout << "4. Proses Pembayaran" << endl;
    cout << "5. Buat Reservasi" << endl;
    cout << "6. Keluar" << endl;
    cout << "==============================================" << endl;
}

// Tampilkan item menu
void displayMenuItems(const vector<MenuItem>& menu) {
    cout << "\n=============== MENU CAFE =================" << endl;
    cout << left << setw(5) << "ID" << setw(20) << "Nama Menu" << setw(10) << "Harga" << endl;
    cout << "------------------------------------------" << endl;
    
    for (vector<MenuItem>::const_iterator it = menu.begin(); it != menu.end(); ++it) {
        cout << left << setw(5) << it->id 
             << setw(20) << it->name 
             << "Rp " << setw(7) << fixed << setprecision(0) << it->price << endl;
    }
    cout << "==============================================" << endl;
}

// Tampilkan pesanan saat ini
void displayOrder(const vector<OrderItem>& order) {
    if (order.empty()) {
        cout << "\nBelum ada pesanan!\n" << endl;
        return;
    }
    
    double total = 0;
    cout << "\n=============== PESANAN ANDA ===============" << endl;
    cout << left << setw(3) << "Qty" << setw(20) << "Item" << setw(10) << "Harga" << setw(10) << "Subtotal" << endl;
    cout << "------------------------------------------" << endl;
    
    for (vector<OrderItem>::const_iterator it = order.begin(); it != order.end(); ++it) {
        double subtotal = it->item.price * it->quantity;
        total += subtotal;
        cout << left << setw(3) << it->quantity 
             << setw(20) << it->item.name 
             << "Rp " << setw(7) << fixed << setprecision(0) << it->item.price
             << "Rp " << setw(7) << fixed << setprecision(0) << subtotal << endl;
    }
    
    cout << "------------------------------------------" << endl;
    cout << "TOTAL: Rp " << fixed << setprecision(0) << total << endl;
    cout << "==============================================" << endl;
}

// Proses penambahan pesanan
void processOrder(vector<MenuItem>& menu, vector<OrderItem>& order, Reservation& reservation) {
    (void)reservation; // Menekan warning unused parameter
    int itemId, quantity;
    char addMore;
    
    // Loop untuk menambah pesanan
    do {
        clearScreen();
        displayMenuItems(menu);
        cout << "\nMasukkan ID menu yang dipesan: ";
        cin >> itemId;
        
        if (itemId < 1 || itemId > static_cast<int>(menu.size())) {
            cout << "ID menu tidak valid!" << endl;
            cout << "Tekan enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
            continue;
        }
        cout << "Masukkan jumlah: ";
        cin >> quantity;
        
        if (quantity <= 0) {
            cout << "Jumlah harus lebih dari 0!" << endl;
            cout << "Tekan enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
            continue;
        }
        bool found = false;
        for (vector<OrderItem>::iterator it = order.begin(); it != order.end(); ++it) {
            if (it->item.id == itemId) {
                it->quantity += quantity;
                found = true;
                break;
            }
        }
        
        if (!found) {
            OrderItem newOrder;
            newOrder.item = menu[itemId - 1];
            newOrder.quantity = quantity;
            order.push_back(newOrder);
        }
        cout << "\n? " << quantity << " x " << menu[itemId - 1].name << " berhasil ditambahkan!\n" << endl;
        
        cout << "Tambah pesanan lain? (y/n): ";
        cin >> addMore;
        
    } while (addMore == 'y' || addMore == 'Y');
}

// Proses reservasi
void processReservation(Reservation& reservation) {
    string inputDate;
    int people;
    
    cout << "\n=========== BUAT RESERVASI =============" << endl;
    
    cout << "Masukkan nama pelanggan: ";
    cin.ignore();
    getline(cin, reservation.customerName);
    
    cout << "Masukkan tanggal reservasi (DD-MM-YYYY): ";
    cin >> inputDate;
    
    string currentDate = getCurrentDate();
    int inputComparable = dateToComparable(inputDate);
    int currentComparable = dateToComparable(currentDate);
    if (inputComparable == 0 || inputComparable < currentComparable) {
        cout << "Tanggal tidak boleh sebelum hari ini atau format salah! Menggunakan tanggal hari ini." << endl;
        reservation.date = currentDate;
    } else {
        reservation.date = inputDate;
    }
    
    cout << "Masukkan jumlah orang: ";
    cin >> people;
    reservation.numberOfPeople = people;
    
    static int lastReservationNumber = 1000;
    reservation.reservationNumber = ++lastReservationNumber;
    reservation.time = getCurrentTime();
    
    cout << "\n Reservasi berhasil dibuat!" << endl;
    cout << "Nomor Reservasi: " << reservation.reservationNumber << endl;
    cout << "Untuk: " << reservation.customerName << endl;
    cout << "Pada: " << formatDateWithMonthName(reservation.date) << " " << reservation.time << endl;
    cout << "==============================================" << endl;
}

// Proses pembayaran
void processPayment(const vector<OrderItem>& order, const Reservation& reservation) {
    Payment payment;
    int paymentChoice;
    double total = 0;
    
    // Hitung total pembayaran
    for (vector<OrderItem>::const_iterator it = order.begin(); it != order.end(); ++it) {
        total += it->item.price * it->quantity;
    }
    
    payment.amount = total;
    payment.paymentTime = getCurrentTime(); 
    
    cout << "\n=========== PEMBAYARAN ==============" << endl;
    cout << "Total yang harus dibayar: Rp " << fixed << setprecision(0) << total << endl;
    cout << "Pilih metode pembayaran:" << endl;
    cout << "1. Cash (Tunai)" << endl;
    cout << "2. QRIS (E-Wallet)" << endl;
    cout << "Pilihan: ";
    cin >> paymentChoice;
    
    if (paymentChoice == 1) {
        payment.method = "CASH";
        double cash;
        cout << "Masukkan jumlah uang: Rp ";
        cin >> cash;
        
        if (cash < total) {
            cout << "Uang tidak cukup!" << endl;
            cout << "Tekan enter untuk kembali...";
            cin.ignore();
            cin.get();
            return;
        }
        
        payment.change = cash - total;
        cout << "Kembalian: Rp " << fixed << setprecision(0) << payment.change << endl;
        
    } else if (paymentChoice == 2) {
        payment.method = "QRIS";
        // Periksa saldo QRIS
        if (total > 50000) {
            cout << "QRIS saldo tidak cukup. Saldo Anda: Rp 50000" << endl;
            cout << "Tekan enter untuk kembali...";
            cin.ignore();
            cin.get();
            return;
        }
        cout << "\nSilakan scan QR code di bawah ini:" << endl;
        cout << "+--------------------------------------+" << endl;
        cout << "|           Yens Café 165 QRIS         |" << endl;
        cout << "|                                      |" << endl;
        cout << "|              QR CODE HERE]           |" << endl;
        cout << "|                                      |" << endl;
        cout << "| Total: Rp " << setw(23) << left << fixed << setprecision(0) << total << "    |" << endl;
        cout << "+--------------------------------------+" << endl;
        cout << "\nTekan enter setelah pembayaran selesai...";
        cin.ignore();
        cin.get();
        payment.change = 0;
    } else {
        cout << "Pilihan tidak valid!" << endl;
        cout << "Tekan enter untuk kembali...";
        cin.ignore();
        cin.get();
        return;
    }
    
    cout << "\nPembayaran berhasil!" << endl;
    cout << "Tekan enter untuk mencetak struk...";
    cin.ignore();
    cin.get();
    
    clearScreen();
    printReceipt(order, reservation, payment);
    
    cout << "\n\nTekan enter untuk kembali ke menu utama...";
    cin.get();
}

// Cetak struk
void printReceipt(const vector<OrderItem>& order, const Reservation& reservation, const Payment& payment) {
    cout << "================================================" << endl;
    cout << "\t\tSTRUK PEMBAYARAN" << endl;
    cout << "\t\t Yens Café 165" << endl;
    cout << "================================================" << endl;
    
    cout << "Tanggal:\t\t" << formatDateWithMonthName(getCurrentDate()) << " " << getCurrentTime() << endl;
    cout << "------------------------------------------------" << endl;
    
    if (reservation.reservationNumber > 0) {
        cout << "INFORMASI RESERVASI" << endl;
        cout << "Nomor:\t\t\t\t" << reservation.reservationNumber << endl;
        cout << "Nama:\t\t\t\t" << reservation.customerName << endl;
        cout << "Tanggal:\t\t\t" << formatDateWithMonthName(reservation.date) << endl;
        cout << "Jumlah Orang:\t\t\t" << reservation.numberOfPeople << endl;
        cout << "------------------------------------------------" << endl;
    }
    
    // DETAIL PESANAN
    double total = 0;
    for (vector<OrderItem>::const_iterator it = order.begin(); it != order.end(); ++it) {
        double subtotal = it->item.price * it->quantity;
        total += subtotal;
        cout << it->quantity << "x " << it->item.name << "\t\t\tRp " << fixed << setprecision(0) << subtotal << endl;
    }
    cout << "------------------------------------------------" << endl;
    cout << "Subtotal:\t\t\tRp " << fixed << setprecision(0) << total << endl;
    
    if (payment.method == "QRIS") {
        cout << "Diskon:\t\t\t\tRp " << fixed << setprecision(0) << (total * 0.05) << endl;
        total *= 0.95; // Diskon 5% untuk QRIS
    }
    
    cout << "Total:\t\t\t\tRp " << fixed << setprecision(0) << total << endl;

    // INFORMASI PEMBAYARAN
    cout << "Metode:\t\t\t\t" << payment.method << endl;
    cout << "Waktu:\t\t\t\t" << payment.paymentTime << endl; // Sekarang paymentTime adalah anggota struct Payment
    cout << "Status:\t\t\t\tLUNAS" << endl;
    cout << "================================================" << endl;
    
    cout << "        TERIMA KASIH TELAH BERKUNJUNG!" << endl;
    cout << "    Kami tunggu kunjungan Anda berikutnya!" << endl;
    cout << "          Rate kami di Google Maps!" << endl;
    cout << "       Instagram: @YensCafe165.official" << endl;
}

// Dapatkan tanggal saat ini
string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y", ltm);
    return string(buffer);
}

// Dapatkan waktu saat ini
string getCurrentTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    char buffer[9];
    strftime(buffer, sizeof(buffer), "%H:%M:%S", ltm);
    return string(buffer);
}

// Konversi tanggal ke angka
int dateToComparable(const string& date) {
    // format tanggal DD-MM-YYYY
    if (date.size() != 10) return 0;
    if (date[2] != '-' || date[5] != '-') return 0;
    string day = date.substr(0, 2);
    string month = date.substr(3, 2);
    string year = date.substr(6, 4);
    try {
        int d = stoi(day);
        int m = stoi(month);
        int y = stoi(year);
        if (d < 1 || d > 31 || m < 1 || m > 12) return 0;
        return y * 10000 + m * 100 + d;
    } catch (...) {
        return 0;
    }
}

// Format tanggal dengan nama bulan
string formatDateWithMonthName(const string& date) {
    const char* monthNames[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    
    if (date.size() < 10) return date;
    string day = date.substr(0, 2);
    string month = date.substr(3, 2);
    string year = date.substr(6, 4);
    
    // Konversi bulan ke integer
    int monthInt = atoi(month.c_str());
    
    if (monthInt < 1 || monthInt > 12) {
        return date;
    }
    
    // Bentuk tanggal dengan nama bulan
    stringstream formattedDate;
    formattedDate << day << "-" << monthNames[monthInt - 1] << "-" << year;
    
    return formattedDate.str();
}