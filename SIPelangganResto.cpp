#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Entry {
    int tableNumber;
    string customerName;
    SlotState state; 
};

int hashFunction(int key) {
    return (key % SIZE + SIZE) % SIZE;
}

void initTable(Entry table[]) {
    for (int i = 0; i < SIZE; ++i)
        table[i].state = EMPTY;
}

bool insert(Entry table[], int tableNumber, string name) {
    int idx = hashFunction(tableNumber);
    int firstDeleted = -1;

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == OCCUPIED) {
            if (table[i].tableNumber == tableNumber) {
                table[i].customerName = name;
                return true;
            }
        } else if (table[i].state == DELETED) {
            if (firstDeleted == -1) firstDeleted = i;
        } else {
            if (firstDeleted != -1) i = firstDeleted;
            table[i].tableNumber = tableNumber;
            table[i].customerName = name;
            table[i].state = OCCUPIED;
            return true;
        }
    }
    return false;
}

Entry* search(Entry table[], int tableNumber) {
    int idx = hashFunction(tableNumber);
    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;
        if (table[i].state == EMPTY) return nullptr;
        if (table[i].state == OCCUPIED && table[i].tableNumber == tableNumber)
            return &table[i];
    }
    return nullptr;
}

bool removeKey(Entry table[], int tableNumber) {
    Entry* e = search(table, tableNumber);
    if (!e) return false;
    e->state = DELETED;
    return true;
}

void display(Entry table[]) {
    cout << "\n=== Data Pelanggan Restoran (Hash Table) ===\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << "Slot " << i << ": ";
        if (table[i].state == EMPTY) cout << "KOSONG\n";
        else if (table[i].state == DELETED) cout << "DIHAPUS\n";
        else cout << "Meja " << table[i].tableNumber << " - " << table[i].customerName << "\n";
    }
}

int main() {
    Entry table[SIZE];
    initTable(table);

    int pilihan;
    do {
        cout << "\n====================================\n";
        cout << "   SISTEM DATA PELANGGAN RESTORAN   \n";
        cout << "====================================\n";
        cout << "1. Tambah Pelanggan\n";
        cout << "2. Cari Pelanggan Berdasarkan Nomor Meja\n";
        cout << "3. Hapus Data Pelanggan\n";
        cout << "4. Tampilkan Semua Data\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: {
                int meja;
                string nama;
                cout << "Masukkan nomor meja: ";
                cin >> meja;
                cout << "Masukkan nama pelanggan: ";
                cin.ignore();
                getline(cin, nama);
                if (insert(table, meja, nama))
                    cout << "Data pelanggan berhasil ditambahkan.\n";
                else
                    cout << "Gagal menambahkan data (tabel penuh).\n";
                break;
            }
            case 2: {
                int meja;
                cout << "Masukkan nomor meja yang ingin dicari: ";
                cin >> meja;
                Entry* hasil = search(table, meja);
                if (hasil)
                    cout << "Pelanggan di meja " << meja << " adalah: " << hasil->customerName << "\n";
                else
                    cout << "Data tidak ditemukan.\n";
                break;
            }
            case 3: {
                int meja;
                cout << "Masukkan nomor meja yang ingin dihapus: ";
                cin >> meja;
                if (removeKey(table, meja))
                    cout << "Data pelanggan meja " << meja << " berhasil dihapus.\n";
                else
                    cout << "Data tidak ditemukan.\n";
                break;
            }
            case 4:
                display(table);
                break;
            case 5:
                cout << "Terima kasih! Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 5);

    return 0;
}
