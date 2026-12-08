
#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <iomanip>
#include <limits>
using namespace std;

// ARRAY DAN POINTER: DATA LAPANGAN
struct Lapangan {
    string nama;
    int harga;
};

Lapangan lapangan[3] = {
    {"Futsal", 100000},
    {"Badminton", 40000},
    {"Basket", 80000}
};

Lapangan* ptrLapangan = lapangan;

// DATA BOOKING
struct Booking {
    int id;
    string nama;
    int jenis;
    string tanggal;
    int jam;
    int durasi;
    int total;
    bool aktif;
};

// SINGLE LINKED LIST
struct Node {
    Booking data;
    Node* next;
};

Node* head = nullptr;

// QUEUE
struct Antrean {
    string nama;
    int jenis;
    string tanggal;
    int jam;
    int durasi;
};

queue<Antrean> antrean;

// STACK
stack<Booking> riwayatBatal;

int idBerikutnya = 1;

// INPUT INTEGER
int inputAngka(string pesan) {
    int angka;
    while (true) {
        cout << pesan;
        if (cin >> angka) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return angka;
        }

        cout << "Input harus berupa angka!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// MEMILIH JENIS LAPANGAN
void tampilkanLapangan() {
    cout << "\n===== DAFTAR LAPANGAN =====\n";

    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". "
             << ptrLapangan[i].nama
             << " - Rp" << ptrLapangan[i].harga
             << "/jam\n";
    }
}

// MENCARI BOOKING BERDASARKAN ID
Node* cariID(int id) {
    Node* bantu = head;

    while (bantu != nullptr) {
        if (bantu->data.id == id) {
            return bantu;
        }
        bantu = bantu->next;
    }

    return nullptr;
}

// SINGLE LINKED LIST: MENAMBAHKAN BOOKING
void tambahNode(Booking data) {
    Node* baru = new Node;
    baru->data = data;
    baru->next = nullptr;

    if (head == nullptr) {
        head = baru;
    } else {
        Node* bantu = head;

        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }

        bantu->next = baru;
    }
}

// MENGECEK BENTROK JADWAL
bool jadwalTersedia(
    int jenis, string tanggal, int jam,
    int durasi, int idDiabaikan = -1
) {
    if (jam < 0 || jam >= 24 ||
        durasi <= 0 || jam + durasi > 24) {
        return false;
    }

    Node* bantu = head;

    while (bantu != nullptr) {
        Booking b = bantu->data;

        if (b.aktif &&
            b.id != idDiabaikan &&
            b.jenis == jenis &&
            b.tanggal == tanggal) {

            int akhirBaru = jam + durasi;
            int akhirLama = b.jam + b.durasi;

            if (jam < akhirLama && akhirBaru > b.jam) {
                return false;
            }
        }

        bantu = bantu->next;
    }

    return true;
}

// MEMBUAT BOOKING
void buatBooking(
    string nama, int jenis, string tanggal,
    int jam, int durasi
) {
    Booking baru;

    baru.id = idBerikutnya++;
    baru.nama = nama;
    baru.jenis = jenis;
    baru.tanggal = tanggal;
    baru.jam = jam;
    baru.durasi = durasi;
    baru.total = ptrLapangan[jenis].harga * durasi;
    baru.aktif = true;

    tambahNode(baru);

    cout << "\nBooking berhasil ditambahkan!\n";
    cout << "ID Booking : " << baru.id << endl;
    cout << "Total Harga: Rp" << baru.total << endl;
}

// TAMBAH BOOKING
void tambahBooking() {
    string nama, tanggal;

    tampilkanLapangan();

    cout << "\nNama pelanggan: ";
    getline(cin, nama);

    int jenis = inputAngka("Pilih lapangan (1-3): ") - 1;

    if (jenis < 0 || jenis >= 3) {
        cout << "Jenis lapangan tidak valid!\n";
        return;
    }

    cout << "Tanggal booking (DD-MM-YYYY): ";
    getline(cin, tanggal);

    int jam = inputAngka("Jam mulai (0-23): ");
    int durasi = inputAngka("Durasi sewa (jam): ");

    if (jam < 0 || jam >= 24 ||
        durasi <= 0 || jam + durasi > 24) {
        cout << "Jam atau durasi tidak valid!\n";
        return;
    }

    if (jadwalTersedia(jenis, tanggal, jam, durasi)) {
        buatBooking(nama, jenis, tanggal, jam, durasi);
    } else {
        Antrean a;
        a.nama = nama;
        a.jenis = jenis;
        a.tanggal = tanggal;
        a.jam = jam;
        a.durasi = durasi;

        antrean.push(a);

        cout << "\nJadwal penuh!\n";
        cout << "Pelanggan masuk ke antrean.\n";
    }
}

// MENAMPILKAN BOOKING
void tampilkanBooking() {
    Node* bantu = head;

    cout << "\n========== DATA BOOKING ==========\n";

    if (bantu == nullptr) {
        cout << "Belum ada data booking.\n";
        return;
    }

    while (bantu != nullptr) {
        Booking b = bantu->data;

        cout << "\nID Booking : " << b.id << endl;
        cout << "Nama       : " << b.nama << endl;
        cout << "Lapangan   : " << ptrLapangan[b.jenis].nama << endl;
        cout << "Tanggal    : " << b.tanggal << endl;
        cout << "Jam        : " << b.jam << ":00\n";
        cout << "Durasi     : " << b.durasi << " jam\n";
        cout << "Total      : Rp" << b.total << endl;
        cout << "Status     : "
             << (b.aktif ? "Aktif" : "Dibatalkan") << endl;

        bantu = bantu->next;
    }
}

// MENGUBAH BOOKING
void ubahBooking() {
    int id = inputAngka("\nMasukkan ID booking: ");

    Node* bantu = cariID(id);

    if (bantu == nullptr || !bantu->data.aktif) {
        cout << "Booking tidak ditemukan atau sudah dibatalkan.\n";
        return;
    }

    Booking& b = bantu->data;

    cout << "Nama pelanggan baru: ";
    getline(cin, b.nama);

    tampilkanLapangan();

    int jenis = inputAngka("Pilih lapangan baru (1-3): ") - 1;

    if (jenis < 0 || jenis >= 3) {
        cout << "Jenis lapangan tidak valid!\n";
        return;
    }

    cout << "Tanggal baru: ";
    string tanggal;
    getline(cin, tanggal);

    int jam = inputAngka("Jam baru (0-23): ");
    int durasi = inputAngka("Durasi baru: ");

    if (!jadwalTersedia(jenis, tanggal, jam, durasi, id)) {
        cout << "Jadwal tidak tersedia atau input tidak valid!\n";
        return;
    }

    b.jenis = jenis;
    b.tanggal = tanggal;
    b.jam = jam;
    b.durasi = durasi;
    b.total = ptrLapangan[jenis].harga * durasi;

    cout << "Booking berhasil diubah!\n";
}

// MEMPROSES ANTREAN
void prosesAntrean() {
    while (!antrean.empty()) {
        Antrean a = antrean.front();

        if (!jadwalTersedia(
            a.jenis, a.tanggal, a.jam, a.durasi
        )) {
            break;
        }

        antrean.pop();

        cout << "\nAntrean atas nama " << a.nama
             << " mendapatkan jadwal!\n";

        buatBooking(
            a.nama, a.jenis, a.tanggal,
            a.jam, a.durasi
        );
    }
}

// MEMBATALKAN BOOKING DAN MENYIMPAN KE STACK
void hapusBooking() {
    int id = inputAngka("\nMasukkan ID booking: ");

    Node* bantu = cariID(id);

    if (bantu == nullptr || !bantu->data.aktif) {
        cout << "Booking tidak ditemukan!\n";
        return;
    }

    bantu->data.aktif = false;

    riwayatBatal.push(bantu->data);

    cout << "Booking berhasil dibatalkan!\n";

    prosesAntrean();
}

// MENCARI BOOKING
void cariBooking() {
    int pilihan;

    cout << "\n1. Cari berdasarkan ID\n";
    cout << "2. Cari berdasarkan nama\n";

    pilihan = inputAngka("Pilih: ");

    Node* bantu = head;
    bool ditemukan = false;

    if (pilihan == 1) {
        int id = inputAngka("Masukkan ID: ");

        bantu = cariID(id);

        if (bantu != nullptr) {
            ditemukan = true;
        }

        if (ditemukan) {
            Booking b = bantu->data;

            cout << "\nID: " << b.id
                 << "\nNama: " << b.nama
                 << "\nLapangan: " << ptrLapangan[b.jenis].nama
                 << "\nTanggal: " << b.tanggal
                 << "\nTotal: Rp" << b.total
                 << "\nStatus: "
                 << (b.aktif ? "Aktif" : "Dibatalkan")
                 << endl;
        } else {
            cout << "Booking tidak ditemukan!\n";
        }

    } else if (pilihan == 2) {
        string nama;

        cout << "Masukkan nama: ";
        getline(cin, nama);

        while (bantu != nullptr) {
            if (bantu->data.nama == nama) {
                Booking b = bantu->data;

                cout << "\nID: " << b.id
                     << "\nNama: " << b.nama
                     << "\nLapangan: " << ptrLapangan[b.jenis].nama
                     << "\nTanggal: " << b.tanggal
                     << "\nTotal: Rp" << b.total
                     << "\nStatus: "
                     << (b.aktif ? "Aktif" : "Dibatalkan")
                     << endl;

                ditemukan = true;
            }

            bantu = bantu->next;
        }

        if (!ditemukan) {
            cout << "Booking tidak ditemukan!\n";
        }

    } else {
        cout << "Pilihan tidak valid!\n";
    }
}

// CEK JADWAL LAPANGAN
void cekJadwal() {
    string tanggal;

    cout << "\nMasukkan tanggal: ";
    getline(cin, tanggal);

    int jam = inputAngka("Jam mulai (0-23): ");
    int durasi = inputAngka("Durasi sewa: ");

    if (jam < 0 || jam >= 24 ||
        durasi <= 0 || jam + durasi > 24) {
        cout << "Jam atau durasi tidak valid!\n";
        return;
    }

    cout << "\n===== JADWAL LAPANGAN =====\n";

    for (int i = 0; i < 3; i++) {
        cout << ptrLapangan[i].nama << " : ";

        if (jadwalTersedia(i, tanggal, jam, durasi)) {
            cout << "Tersedia\n";
        } else {
            cout << "Sudah dibooking\n";
        }
    }
}

// STATISTIK BOOKING DAN PENDAPATAN
void statistikBooking() {
    Node* bantu = head;

    int totalBooking = 0;
    int totalPendapatan = 0;
    int tertinggi = 0;
    int terendah = numeric_limits<int>::max();

    while (bantu != nullptr) {
        Booking b = bantu->data;

        if (b.aktif) {
            totalBooking++;
            totalPendapatan += b.total;

            if (b.total > tertinggi) {
                tertinggi = b.total;
            }

            if (b.total < terendah) {
                terendah = b.total;
            }
        }

        bantu = bantu->next;
    }

    cout << "\n======= STATISTIK BOOKING =======\n";
    cout << "Total booking aktif : " << totalBooking << endl;
    cout << "Total pendapatan    : Rp" << totalPendapatan << endl;

    if (totalBooking > 0) {
        cout << "Pendapatan tertinggi: Rp" << tertinggi << endl;
        cout << "Pendapatan terendah : Rp" << terendah << endl;

        double rataRata =
            static_cast<double>(totalPendapatan) / totalBooking;

        cout << fixed << setprecision(2);
        cout << "Rata-rata pendapatan: Rp" << rataRata << endl;
    } else {
        cout << "Belum ada pendapatan.\n";
    }
}

// MENAMPILKAN ANTREAN
void tampilkanAntrean() {
    queue<Antrean> salinan = antrean;

    cout << "\n======= ANTREAN BOOKING =======\n";

    if (salinan.empty()) {
        cout << "Tidak ada antrean.\n";
        return;
    }

    int nomor = 1;

    while (!salinan.empty()) {
        Antrean a = salinan.front();

        cout << nomor++ << ". " << a.nama
             << " - " << ptrLapangan[a.jenis].nama
             << " - " << a.tanggal
             << " - Jam " << a.jam << ":00\n";

        salinan.pop();
    }
}

// MENAMPILKAN RIWAYAT PEMBATALAN
void tampilkanRiwayat() {
    stack<Booking> salinan = riwayatBatal;

    cout << "\n======= RIWAYAT PEMBATALAN =======\n";

    if (salinan.empty()) {
        cout << "Belum ada riwayat pembatalan.\n";
        return;
    }

    while (!salinan.empty()) {
        Booking b = salinan.top();

        cout << "ID: " << b.id
             << " | Nama: " << b.nama
             << " | Lapangan: " << ptrLapangan[b.jenis].nama
             << " | Total: Rp" << b.total << endl;

        salinan.pop();
    }
}

// MENU UTAMA
int main() {
    int pilihan;

    do {
        cout << "\n================================\n";
        cout << "       BOOKING LAPANGAN\n";
        cout << "================================\n";
        cout << "1. Tambah Booking\n";
        cout << "2. Tampilkan Booking\n";
        cout << "3. Ubah Booking\n";
        cout << "4. Hapus Booking\n";
        cout << "5. Cari Booking\n";
        cout << "6. Cek Jadwal Lapangan\n";
        cout << "7. Antrean Booking\n";
        cout << "8. Statistik Booking\n";
        cout << "9. Riwayat Pembatalan\n";
        cout << "10. Keluar\n";

        pilihan = inputAngka("\nPilih menu: ");

        switch (pilihan) {
            case 1:
                tambahBooking();
                break;

            case 2:
                tampilkanBooking();
                break;

            case 3:
                ubahBooking();
                break;

            case 4:
                hapusBooking();
                break;

            case 5:
                cariBooking();
                break;

            case 6:
                cekJadwal();
                break;

            case 7:
                tampilkanAntrean();
                break;

            case 8:
                statistikBooking();
                break;

            case 9:
                tampilkanRiwayat();
                break;

            case 10:
                cout << "\nTerima kasih telah menggunakan program!\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 10);

    // MENGHAPUS NODE DARI MEMORI
    while (head != nullptr) {
        Node* hapus = head;
        head = head->next;
        delete hapus;
    }

    return 0;
}
