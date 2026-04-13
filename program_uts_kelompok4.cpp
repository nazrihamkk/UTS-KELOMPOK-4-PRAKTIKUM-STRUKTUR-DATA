#include <iostream>
#include <vector>            // library dynamic array
#include <cctype>            // untuk isdigit validasi angka
using namespace std;

struct Penerbangan {         // struct (data/atribut penerbangan)
    string kode, maskapai, asal, tujuan;   // atribut
    int tgl, bln, thn, jam;                // atribut
};

struct Maskapai {            // struct (data/atribut maskapai)
    string nama;             // atribut
    bool tersedia;           // atribut (status tersedia/tidak)
};

class Sistem {
private:
    vector<Penerbangan> data;    // atribut: menyimpan data penerbangan
    vector<Maskapai> maskapai = { // atribut: daftar maskapai
        {"Garuda", false}, {"Lion", false},
        {"Citilink", false}, {"AirAsia", false}
    };
    int tglNow = 14, blnNow = 4, thnNow = 2026; // atribut: tanggal acuan sistem

    int inputJam() {             // method: input & validasi jam
        int j;                   // variabel untuk menyimpan input jam
        while (true) {           // loop sampai input valid
            cout << "Jam (0-23): ";
            cin >> j;            // input jam
            if (j >= 0 && j <= 23) return j; // jika valid, kembalikan nilai
            cout << "Jam tidak valid!\n";    // pesan error jika tidak valid
        }
    }

    bool validTanggal(int t, int b, int th) { // method: validasi tanggal

        if (t < 1 || t > 31 || b < 1 || b > 12) { // cek batas tanggal & bulan
            cout << "Tanggal tidak valid!\n";
            return false;
        }
        if (th < 1000) { // validasi tahun tidak wajar
            cout << "Tanggal tidak valid!\n";
            return false;
        }
        if (th < thnNow ||  // cek tanggal sudah lewat
           (th == thnNow && (b < blnNow || (b == blnNow && t < tglNow)))) {
            cout << "Tanggal sudah lewat!\n";
            return false;
        }
        if (th > thnNow + 1 || // cek terlalu jauh (lebih dari 1 tahun)
           (th == thnNow + 1 && b > blnNow)) {
            cout << "Tanggal terlalu jauh!\n";
            return false;
        }
        return true; // tanggal valid
    }

    // VALIDASI: hanya huruf (tidak boleh angka)
    bool hanyaHuruf(string s) { // method: validasi hanya huruf
        for (char c : s) {      // loop setiap karakter dalam string
            if (isdigit((unsigned char)c)) return false; // jika ada angka → tidak valid
        }
        return true; // valid jika tidak ada angka
    }

public:
    void setMaskapai() {        // method: set status maskapai
        cout << "\n=== STATUS MASKAPAI ===\n";
        for (int i = 0; i < maskapai.size(); i++) // loop tampil semua maskapai
            cout << i+1 << ". " << maskapai[i].nama << endl;

        int p;                  // variabel pilihan maskapai
        cout << "Pilih: "; cin >> p;
        if (p < 1 || p > maskapai.size()) return; // validasi pilihan

        int s;                  // variabel status
        cout << "1. Tersedia\n2. Tidak Tersedia\nPilih: ";
        cin >> s;               // input status

        if (s == 1) maskapai[p-1].tersedia = true;   // ubah status jadi tersedia
        else if (s == 2) maskapai[p-1].tersedia = false; // ubah status jadi tidak tersedia
        else return;            // keluar jika input tidak valid

        cout << maskapai[p-1].nama << " sekarang: "
             << (maskapai[p-1].tersedia ? "Tersedia\n" : "Tidak Tersedia\n"); // tampil status
    }

    void tambah() {             // method: tambah data penerbangan
        Penerbangan p;          // variabel objek (atribut struct)
        cout << "Kode: "; cin >> p.kode;    // input atribut kode

        for (auto &d : data)             // loop cek kode duplikat
            if (d.kode == p.kode) {     // bandingkan kode
                cout << "Kode sudah ada!\n";     // jika sama
                return;     // keluar dari method
            }

        cout << "\nPilih Maskapai:\n";
        for (int i = 0; i < maskapai.size(); i++)       // loop tampil maskapai
            cout << i+1 << ". " << maskapai[i].nama << endl;

        int pilih;          // variabel pilihan user
        cout << "Pilih: "; cin >> pilih;
        if (pilih < 1 || pilih > maskapai.size()) return; // validasi input

        if (!maskapai[pilih-1].tersedia) { // cek ketersediaan maskapai
            cout << "Maskapai tidak tersedia!\n";
            return;
        }

        p.maskapai = maskapai[pilih-1].nama; // set atribut maskapai

        // VALIDASI: asal ≠ tujuan & tidak boleh angka
        while (true) { // loop sampai input valid
            cout << "Asal: "; cin >> p.asal;      // input asal
            cout << "Tujuan: "; cin >> p.tujuan;  // input tujuan

            if (p.asal == p.tujuan) { // cek apakah sama
                cout << "Asal dan tujuan tidak boleh sama!\n";
            }
            else if (!hanyaHuruf(p.asal) || !hanyaHuruf(p.tujuan)) { // cek angka
                cout << "Asal dan tujuan tidak boleh mengandung angka!\n";
            }
            else {
                break; // keluar jika valid
            }
        }

        while (true) { // loop validasi tanggal
            cout << "Tanggal (tgl bln thn): ";
            cin >> p.tgl >> p.bln >> p.thn;  // input tanggal

            if (validTanggal(p.tgl, p.bln, p.thn)) break; // cek valid
            cout << "Input ulang.\n"; // jika tidak valid
        }

        p.jam = inputJam();     // input jam

        data.push_back(p);      // simpan data ke vector
        cout << "Data penerbangan berhasil ditambahkan!\n";
    }

    void cari() {               // method: mencari data penerbangan
        string k;               // variabel kode
        cout << "Kode: "; cin >> k; // input kode

        for (auto &d : data)    // loop pencarian
            if (d.kode == k) {
                cout << "\nMaskapai: " << d.maskapai << endl;
                cout << "Rute    : " << d.asal << " - " << d.tujuan << endl;
                cout << "Tanggal : " << d.tgl << "/" << d.bln << "/" << d.thn << endl;
                cout << "Jam     : " << d.jam << endl;
                return;         // keluar jika ditemukan
            }

        cout << "Data penerbangan tidak ditemukan!\n";
    }

    void update() {             // method: update data penerbangan
        string k;               // variabel kode
        cout << "Kode: "; cin >> k; // input kode

        for (auto &d : data) {  // loop semua data
            if (d.kode == k) { // jika ditemukan

                Penerbangan lama = d; // simpan data lama

                cout << "\nPilih Maskapai:\n";
                for (int i = 0; i < maskapai.size(); i++)
                    cout << i+1 << ". " << maskapai[i].nama << endl;

                int pilih;      // pilihan user
                cout << "Pilih: "; cin >> pilih;
                if (pilih < 1 || pilih > maskapai.size()) return;

                if (!maskapai[pilih-1].tersedia) {
                    cout << "Maskapai tidak tersedia!\n";
                    return;
                }

                d.maskapai = maskapai[pilih-1].nama; // update maskapai

                // VAalidasi asal dan tujuan tidak boleh angka
                while (true) {
                    cout << "Asal: "; cin >> d.asal;
                    cout << "Tujuan: "; cin >> d.tujuan;

                    if (d.asal == d.tujuan) {
                        cout << "Asal dan tujuan tidak boleh sama!\n";
                    }
                    else if (!hanyaHuruf(d.asal) || !hanyaHuruf(d.tujuan)) {
                        cout << "Asal dan tujuan tidak boleh mengandung angka!\n";
                    }
                    else {
                        break;
                    }
                }

                while (true) {
                    cout << "Tanggal: ";
                    cin >> d.tgl >> d.bln >> d.thn;

                    if (validTanggal(d.tgl, d.bln, d.thn)) break;
                    cout << "Input ulang.\n";
                }

                d.jam = inputJam(); // update jam

                if (d.kode == lama.kode &&
                    d.maskapai == lama.maskapai &&
                    d.asal == lama.asal &&
                    d.tujuan == lama.tujuan &&
                    d.tgl == lama.tgl &&
                    d.bln == lama.bln &&
                    d.thn == lama.thn &&
                    d.jam == lama.jam) {

                    cout << "Tidak ada perubahan. Data tidak dapat diupdate.\n";
                    return;
                }

                cout << "Data penerbangan berhasil diupdate!\n";
                return;
            }
        }

        cout << "Data penerbangan tidak ditemukan!\n";
    }

    void hapus() {              // method: hapus data penerbangan
        string k;               // variabel kode
        cout << "Kode: "; cin >> k; // input kode

        for (int i = 0; i < data.size(); i++) // loop data
            if (data[i].kode == k) {
                data.erase(data.begin() + i); // hapus data
                cout << "Data penerbangan dihapus!\n";
                return;
            }

        cout << "Data penerbangan tidak ditemukan!\n";
    }

    void tampil() {             // method: tampilkan semua data
        if (data.empty()) {     // cek kosong
            cout << "Tidak ada data penerbangan!\n";
            return;
        }

        for (auto &d : data)    // loop semua data
            cout << "Kode: " << d.kode << " | "
            << d.maskapai << " | "
            << d.asal << "-" << d.tujuan << " | "
            << d.tgl << "/" << d.bln << "/" << d.thn << endl;
    }
};

int main() {
    Sistem s;                  // objek dari class Sistem
    int p;                     // variabel pilihan menu

    do {
        cout << "\n=== MENU ===\n";
        cout << "1. Set Status Maskapai\n";
        cout << "2. Tambah Penerbangan\n";
        cout << "3. Cari Penerbangan\n";
        cout << "4. Update Penerbangan\n";
        cout << "5. Hapus Penerbangan\n";
        cout << "6. Tampilkan Penerbangan\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> p;              // input pilihan menu

        switch (p) {           // seleksi menu
            case 1: s.setMaskapai(); break; // panggil method
            case 2: s.tambah(); break;
            case 3: s.cari(); break;
            case 4: s.update(); break;
            case 5: s.hapus(); break;
            case 6: s.tampil(); break;
            case 0: break;
            default:
                cout << "Menu tidak tersedia! Pilih menu yang ada.\n";
        }

    } while (p != 0);          // loop sampai keluar
}
