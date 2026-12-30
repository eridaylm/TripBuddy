#include <cstdio>
#include <cstdlib>
#include "itinerary.h"

// baca satu baris penuh, jadi nama boleh pakai spasi
string inputTeks(string pesan)
{
    string teks;
    while (true)
    {
        cout << pesan;
        if (!getline(cin, teks))
            exit(0); // input ditutup (Ctrl+Z / Ctrl+D)
        if (!teks.empty())
            return teks;
        cout << "[!] Tidak boleh kosong.\n";
    }
}

// format: hari-bulan-tahun, contoh 05-12-2026
Tanggal inputTanggal(string pesan)
{
    while (true)
    {
        string teks = inputTeks(pesan + " (dd-mm-yyyy): ");
        Tanggal t;
        char sisa;
        if (sscanf(teks.c_str(), "%d-%d-%d %c", &t.hari, &t.bulan, &t.tahun, &sisa) == 3 && tanggalValid(t))
            return t;
        cout << "[!] Tanggal tidak valid, contoh yang benar: 05-12-2026\n";
    }
}

int main()
{
    ListItinerary tripBuddy;

    while (true)
    {
        cout << "\n=============== TRIPBUDDY ===============\n";
        cout << "1. Atur rentang tanggal\n";
        cout << "2. Tambah kelompok\n";
        cout << "3. Tambah destinasi\n";
        cout << "4. Hapus destinasi\n";
        cout << "5. Tandai destinasi selesai\n";
        cout << "6. Tampilkan itinerary\n";
        cout << "0. Keluar\n";
        string pilihan = inputTeks("Pilih menu: ");

        if (pilihan == "0")
        {
            break;
        }
        else if (pilihan == "1")
        {
            Tanggal mulai = inputTanggal("Tanggal mulai");
            Tanggal selesai = inputTanggal("Tanggal selesai");
            tripBuddy.aturRentang(mulai, selesai);
        }
        else if (pilihan == "2")
        {
            Tanggal tgl = inputTanggal("Tanggal");
            string kelompok = inputTeks("Nama kelompok: ");
            string guide = inputTeks("Nama tour guide: ");
            tripBuddy.tambahKelompok(tgl, kelompok, guide);
        }
        else if (pilihan == "3")
        {
            Tanggal tgl = inputTanggal("Tanggal");
            string kelompok = inputTeks("Nama kelompok: ");
            string destinasi = inputTeks("Nama destinasi: ");
            tripBuddy.tambahDestinasi(tgl, kelompok, destinasi);
        }
        else if (pilihan == "4")
        {
            Tanggal tgl = inputTanggal("Tanggal");
            string kelompok = inputTeks("Nama kelompok: ");
            string destinasi = inputTeks("Nama destinasi: ");
            tripBuddy.hapusDestinasi(tgl, kelompok, destinasi);
        }
        else if (pilihan == "5")
        {
            Tanggal tgl = inputTanggal("Tanggal");
            string namaKelompok = inputTeks("Nama kelompok: ");
            string destinasi = inputTeks("Nama destinasi: ");

            NodeHari *hari = tripBuddy.cariHari(tgl);
            NodeKelompok *kelompok = (hari == nullptr) ? nullptr : hari->cariKelompok(namaKelompok);
            if (kelompok == nullptr)
            {
                cout << "[!] Tanggal atau kelompok tidak ditemukan.\n";
                continue;
            }
            bool ada = kelompok->cariDestinasi(destinasi) != nullptr;
            kelompok->tandaiSelesai(destinasi);
            if (ada)
                cout << "[+] \"" << destinasi << "\" ditandai selesai.\n";
        }
        else if (pilihan == "6")
        {
            tripBuddy.tampilkanSemuaItinerary();
        }
        else
        {
            cout << "[!] Menu tidak ada.\n";
        }
    }

    return 0;
}