#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>

using namespace std;

int n; // jumlah kota
vector<vector<int>> jarak;

// Fungsi untuk menampilkan rute
void tampilkanRute(const vector<int>& rute) {
    for (int i = 0; i < rute.size(); i++) {
        cout << "Kota " << rute[i] + 1;
        if (i < rute.size() - 1) cout << " -> ";
    }
    cout << " -> Kota " << rute[0] + 1; // kembali ke kota asal
}

// Fungsi menghitung total jarak suatu rute
int hitungJarak(const vector<int>& rute) {
    int total = 0;
    for (int i = 0; i < rute.size() - 1; i++) {
        int dari = rute[i];
        int ke   = rute[i + 1];
        if (jarak[dari][ke] == -1) return INT_MAX; // tidak ada jalur
        total += jarak[dari][ke];
    }
    // Kembali ke kota awal
    int dari = rute.back();
    int ke   = rute[0];
    if (jarak[dari][ke] == -1) return INT_MAX;
    total += jarak[dari][ke];
    return total;
}

int main() {
    cout << "_________________________________________________" << endl;
    cout << "                                                 " << endl;
    cout << " TUGAS AKHIR PRA-UTS ALGORITMA TSP - BRUTE FORCE " << endl;
    cout << "        Rayyan Faris Muhammad (24533911)         " << endl;
    cout << "_________________________________________________" << endl;
    cout << endl;

    // Input jumlah kota
    cout << "Masukkan jumlah kota: ";
    cin >> n;

    if (n < 2) {
        cout << "Jumlah kota minimal 2!" << endl;
        return 1;
    }

    // Input nama kota (opsional, pakai nomor saja)
    cout << endl;
    cout << "Masukkan matriks jarak antar kota." << endl;
    cout << "Gunakan -1 jika tidak ada jalur langsung." << endl;
    cout << endl;

    jarak.assign(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                jarak[i][j] = 0;
                continue;
            }
            cout << "Jarak Kota " << i + 1 << " -> Kota " << j + 1 << ": ";
            cin >> jarak[i][j];
        }
    }

    // Brute Force: coba semua permutasi
    // Kota 0 sebagai titik awal (fixed), permutasikan sisanya
    vector<int> kota;
    for (int i = 1; i < n; i++) kota.push_back(i);

    int jarakMin      = INT_MAX;
    vector<int> ruteOptimal;
    int totalPermutasi = 0; 
    cout <<  endl;

    cout << "==== Proses Brute Force ====" << endl;
    cout << left << setw(5) << "No."
         << setw(50) << "Rute"
         << setw(15) << "Total Jarak" << endl;
    cout << string(70, '_') << endl;
    cout << endl;

    do {
        totalPermutasi++;

        // Rute lengkap: mulai dari kota 0 + permutasi sisa kota
        vector<int> ruteLengkap;
        ruteLengkap.push_back(0);
        for (int k : kota) ruteLengkap.push_back(k);

        int total = hitungJarak(ruteLengkap);

        // Tampilkan rute ini
        cout << left << setw(5) << totalPermutasi;

        // Buat string rute
        string strRute = "";
        strRute += "Kota 1";
        for (int k : kota) strRute += " -> Kota " + to_string(k + 1);
        strRute += " -> Kota 1";

        cout << setw(50) << strRute;

        if (total == INT_MAX)
            cout << setw(15) << "Tidak Valid" << endl;
        else {
            cout << setw(15) << total << endl;
            if (total < jarakMin) {
                jarakMin    = total;
                ruteOptimal = ruteLengkap;
            }
        }

    } while (next_permutation(kota.begin(), kota.end()));

    cout << string(70, '_') << endl;
    cout << endl;

    // Hasil akhir
    cout << "_______________________________________" << endl;
    cout << "                                       " << endl;
    cout << "           HASIL OPTIMAL               " << endl;
    cout << "_______________________________________" << endl;

    if (jarakMin == INT_MAX) {
        cout << "Tidak ditemukan rute yang valid!" << endl;
    } else {
        cout << "Rute Terpendek : ";
        tampilkanRute(ruteOptimal);
        cout << endl;
        cout << "Total Jarak    : " << jarakMin << endl;
        cout << "Total Permutasi: " << totalPermutasi << endl;
    }

    cout << "_______________________________________" << endl;

    return 0;
}
