#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

// ===== STRUCT =====
struct Karyawan {
    int id;
    char nama[50];
};

struct Barang {
    char nama[50];
    int harga;
    int stok;
};

// ===== LOGIN =====
bool loginAdmin() {
    string user, pass;

    cout << "\nUsername: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if (user == "admin" && pass == "123") return true;

    cout << "Login gagal!\n";
    system("pause");
    return false;
}

// ===== ADMIN =====
void tambahKaryawan() {
    FILE *file = fopen("karyawan.txt", "a");

    int n;
    cout << "Jumlah karyawan: ";
    cin >> n;
    cin.ignore();

    Karyawan k;

    for (int i = 0; i < n; i++) {
        cout << "\nID: ";
        cin >> k.id;
        cin.ignore();

        cout << "Nama: ";
        cin.getline(k.nama, 50);

        fprintf(file, "%d|%s\n", k.id, k.nama);
    }

    fclose(file);
    cout << "Data berhasil disimpan!\n";
    system("pause");
}

void lihatKaryawan() {
    FILE *file = fopen("karyawan.txt", "r");

    if (!file) {
        cout << "Data kosong!\n";
        system("pause");
        return;
    }

    Karyawan k;
    while (fscanf(file, "%d|%[^\n]\n", &k.id, k.nama) == 2) {
        cout << k.id << " - " << k.nama << endl;
    }

    fclose(file);
    system("pause");
}

void cariKaryawan() {
    FILE *file = fopen("karyawan.txt", "r");

    if (!file) {
        cout << "Data kosong!\n";
        system("pause");
        return;
    }

    int id;
    cout << "Cari ID: ";
    cin >> id;

    Karyawan k;
    bool ketemu = false;

    while (fscanf(file, "%d|%[^\n]\n", &k.id, k.nama) == 2) {
        if (k.id == id) {
            cout << "Ditemukan: " << k.nama << endl;
            ketemu = true;
        }
    }

    if (!ketemu) cout << "Tidak ditemukan\n";

    fclose(file);
    system("pause");
}

// ===== SORT =====
void bubbleSort(Barang b[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (strcmp(b[j].nama, b[j+1].nama) > 0)
                swap(b[j], b[j+1]);
}

// ===== BARANG =====
void tambahBarang() {
    FILE *file = fopen("barang.txt", "a");

    int n;
    cout << "Jumlah barang: ";
    cin >> n;
    cin.ignore();

    Barang b;

    for (int i = 0; i < n; i++) {
        cout << "\nNama: ";
        cin.getline(b.nama, 50);

        cout << "Harga: ";
        cin >> b.harga;

        cout << "Stok: ";
        cin >> b.stok;
        cin.ignore();

        fprintf(file, "%s|%d|%d\n", b.nama, b.harga, b.stok);
    }

    fclose(file);
    cout << "Data berhasil disimpan!\n";
    system("pause");
}

void lihatBarang() {
    FILE *file = fopen("barang.txt", "r");

    if (!file) {
        cout << "Data kosong!\n";
        system("pause");
        return;
    }

    Barang b[100];
    int n = 0;

    while (n < 100 && fscanf(file, "%[^|]|%d|%d\n", b[n].nama, &b[n].harga, &b[n].stok) == 3) {
        n++;
    }

    fclose(file);

    if (n == 0) {
        cout << "Data kosong!\n";
        system("pause");
        return;
    }

    int pilih;
    cout << "\n1. Ascending\n2. Descending\nPilih: ";
    cin >> pilih;

    // ASCENDING
    if (pilih == 1) {
        bubbleSort(b, n);
    }
    // DESCENDING
    else if (pilih == 2) {
        bubbleSort(b, n);
        for (int i = 0; i < n/2; i++) {
            swap(b[i], b[n-i-1]);
        }
    }
    else {
        cout << "Pilihan tidak valid!\n";
        system("pause");
        return;
    }

    cout << "\n=== DATA BARANG ===\n";
    for (int i = 0; i < n; i++) {
        cout << b[i].nama << " | " << b[i].harga << " | " << b[i].stok << endl;
    }

    system("pause");
}

void editBarang() {
    FILE *file = fopen("barang.txt", "r");

    if (!file) {
        cout << "Data kosong!\n";
        system("pause");
        return;
    }

    Barang b[100];
    int n = 0;

    while (n < 100 && fscanf(file, "%[^|]|%d|%d\n", b[n].nama, &b[n].harga, &b[n].stok) == 3) {
        n++;
    }

    fclose(file);

    char cari[50];
    cin.ignore();
    cout << "Nama barang: ";
    cin.getline(cari, 50);

    bool ketemu = false;

    for (int i = 0; i < n; i++) {
        if (strcmp(b[i].nama, cari) == 0) {
            cout << "Nama baru: ";
            cin.getline(b[i].nama, 50);

            cout << "Harga baru: ";
            cin >> b[i].harga;

            cout << "Stok baru: ";
            cin >> b[i].stok;
            cin.ignore();

            ketemu = true;
            break;
        }
    }

    if (!ketemu) cout << "Barang tidak ditemukan!\n";

    file = fopen("barang.txt", "w");

    for (int i = 0; i < n; i++) {
        fprintf(file, "%s|%d|%d\n", b[i].nama, b[i].harga, b[i].stok);
    }

    fclose(file);
    system("pause");
}

void cariBarang() {
    FILE *file = fopen("barang.txt", "r");

    if (!file) {
        cout << "Data kosong!\n";
        system("pause");
        return;
    }

    Barang b[100];
    int n = 0;

    while (n < 100 && fscanf(file, "%[^|]|%d|%d\n", b[n].nama, &b[n].harga, &b[n].stok) == 3) {
        n++;
    }

    fclose(file);

    int metode;
    cout << "\n1. Sequential Search\n2. Binary Search\nPilih metode: ";
    cin >> metode;

    char cari[50];
    cin.ignore();
    cout << "Nama barang: ";
    cin.getline(cari, 50);

    bool ketemu = false;

    if (metode == 1) {
        for (int i = 0; i < n; i++) {
            if (strcmp(b[i].nama, cari) == 0) {
                cout << "\nBarang ditemukan!\n";
                cout << "Nama  : " << b[i].nama << endl;
                cout << "Harga : " << b[i].harga << endl;
                cout << "Stok  : " << b[i].stok << endl;
                ketemu = true;
                break;
            }
        }
    } else {
        bubbleSort(b, n);

        int kiri = 0, kanan = n - 1;

        while (kiri <= kanan) {
            int tengah = (kiri + kanan) / 2;
            int hasil = strcmp(b[tengah].nama, cari);

            if (hasil == 0) {
                cout << "\nBarang ditemukan!\n";
                cout << "Nama  : " << b[tengah].nama << endl;
                cout << "Harga : " << b[tengah].harga << endl;
                cout << "Stok  : " << b[tengah].stok << endl;
                ketemu = true;
                break;
            } else if (hasil < 0) kiri = tengah + 1;
            else kanan = tengah - 1;
        }
    }

    if (!ketemu) cout << "Barang tidak ditemukan!\n";

    system("pause");
}

// ===== MAIN =====
int main() {
    int pilih;

    do {
        system("cls");
        cout << "=== COCOA HEAVEN ===\n";
        cout << "1. Login Admin\n2. Karyawan\n3. Keluar\nPilih: ";
        cin >> pilih;

        if (pilih == 1) {
            while (!loginAdmin());

            int a;
            do {
                system("cls");
                cout << "=== MENU ADMIN ===\n";
                cout << "1. Tambah Karyawan\n2. Lihat Karyawan\n3. Cari Karyawan\n4. Logout\nPilih: ";
                cin >> a;

                if (a == 1) tambahKaryawan();
                else if (a == 2) lihatKaryawan();
                else if (a == 3) cariKaryawan();

            } while (a != 4);
        }

        else if (pilih == 2) {
            int k;
            do {
                system("cls");
                cout << "=== MENU KARYAWAN ===\n";
                cout << "1. Tambah Barang\n2. Lihat Barang\n3. Edit Barang\n4. Cari Barang\n5. Logout\nPilih: ";
                cin >> k;

                if (k == 1) tambahBarang();
                else if (k == 2) lihatBarang();
                else if (k == 3) editBarang();
                else if (k == 4) cariBarang();

            } while (k != 5);
        }

    } while (pilih != 3);

    cout << "Program selesai\n";
}
