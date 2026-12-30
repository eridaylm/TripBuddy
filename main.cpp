#include <cstdio>
#include <cstdlib>
#include "itinerary.h"

const string GARIS = "==========================================\n";

// ---------- INPUT ----------

// baca satu baris penuh; baris kosong (Enter) artinya batal
string inputTeks(string pesan)
{
    string teks;
    cout << pesan;
    if (!getline(cin, teks))
        exit(0); // input ditutup (Ctrl+Z / Ctrl+D)
    return teks;
}

// angka 1..maks, mengembalikan 0 kalau batal
int inputNomor(string pesan, int maks)
{
    while (true)
    {
        string teks = inputTeks(pesan + " (1-" + to_string(maks) + ", Enter = batal): ");
        if (teks.empty())
            return 0;
        int angka;
        char sisa;
        if (sscanf(teks.c_str(), "%d %c", &angka, &sisa) == 1 && angka >= 1 && angka <= maks)
            return angka;
        cout << "[!] Masukkan angka 1 sampai " << maks << ".\n";
    }
}

// format: hari-bulan-tahun, false kalau batal
bool inputTanggal(string pesan, Tanggal &t)
{
    while (true)
    {
        string teks = inputTeks(pesan + " (contoh 05-12-2026): ");
        if (teks.empty())
            return false;
        char sisa;
        if (sscanf(teks.c_str(), "%d-%d-%d %c", &t.hari, &t.bulan, &t.tahun, &sisa) == 3 && tanggalValid(t))
            return true;
        cout << "[!] Tanggal tidak valid.\n";
    }
}

// ---------- DESTINASI ----------

void tambahDestinasi(ListItinerary &tripBuddy)
{
    while (true) // bisa isi beberapa destinasi sekaligus
    {
        string destinasi = inputTeks("Nama destinasi (Enter = selesai): ");
        if (destinasi.empty())
            break;
        tripBuddy.tambahDestinasi(destinasi);
    }
}

// ---------- PINDAH HARI ----------

void menuPindahHari(ListItinerary &tripBuddy)
{
    cout << " 1. Hari sebelumnya\n";
    cout << " 2. Hari berikutnya\n";
    cout << " 3. Ke tanggal tertentu\n";
    cout << " 0. Kembali\n";
    string pilihan = inputTeks("Pilih: ");

    if (pilihan == "1")
        tripBuddy.hariSebelumnya();
    else if (pilihan == "2")
        tripBuddy.hariBerikutnya();
    else if (pilihan == "3")
    {
        Tanggal t;
        if (inputTanggal("Tanggal, Enter = batal", t))
            tripBuddy.keTanggal(t);
    }
    else if (pilihan != "0")
        cout << "[!] Pilih angka 0 sampai 3.\n";
}

int main()
{
    ListItinerary tripBuddy;

    // LANGKAH 1: tanggal wajib diisi sebelum masuk menu
    cout << GARIS << "          SELAMAT DATANG DI TRIPBUDDY\n" << GARIS;
    cout << "Mulai dengan mengisi tanggal perjalanan.\n";
    while (!tripBuddy.rentangDiatur)
    {
        Tanggal mulai, selesai;
        if (inputTanggal("Tanggal mulai", mulai) && inputTanggal("Tanggal selesai", selesai))
            tripBuddy.aturRentang(mulai, selesai);
    }

    // LANGKAH 2: satu menu untuk hari yang sedang dibuka
    while (true)
    {
        NodeHari *hari = tripBuddy.hariAktif;
        cout << "\n" << GARIS;
        cout << " HARI " << hari->hariKe << " dari " << tripBuddy.tailHari->hariKe
             << "  |  " << formatTanggal(hari->tanggal) << "\n";
        cout << GARIS;
        hari->tampilkan();
        cout << "------------------------------------------\n";
        cout << " 1. Tambah destinasi\n";
        cout << " 2. Hapus destinasi\n";
        cout << " 3. Ubah urutan\n";
        cout << " 4. Lihat destinasi berikutnya\n";
        cout << " 5. Tandai selesai\n";
        cout << " 6. Undo\n";
        cout << " 7. Pindah hari\n";
        cout << " 8. Tampilkan semua itinerary\n";
        cout << " 0. Keluar\n";
        string pilihan = inputTeks("Pilih: ");
        cout << "\n";

        if (pilihan == "0")
        {
            string yakin = inputTeks("Data akan hilang. Yakin keluar? (y/n): ");
            if (yakin == "y" || yakin == "Y")
                break;
        }
        else if (pilihan == "1")
        {
            tambahDestinasi(tripBuddy);
        }
        else if (pilihan == "2")
        {
            int jumlah = hari->jumlahDestinasi();
            if (jumlah == 0)
            {
                cout << "[!] Belum ada destinasi.\n";
                continue;
            }
            int nomor = inputNomor("Hapus nomor", jumlah);
            if (nomor != 0)
                tripBuddy.hapusDestinasi(nomor);
        }
        else if (pilihan == "3")
        {
            int jumlah = hari->jumlahDestinasi();
            if (jumlah < 2)
            {
                cout << "[!] Butuh minimal 2 destinasi.\n";
                continue;
            }
            int dari = inputNomor("Pindahkan destinasi nomor", jumlah);
            if (dari == 0)
                continue;
            int ke = inputNomor("Ke urutan", jumlah);
            if (ke != 0)
                tripBuddy.ubahUrutan(dari, ke);
        }
        else if (pilihan == "4")
        {
            tripBuddy.lihatBerikutnya();
        }
        else if (pilihan == "5")
        {
            tripBuddy.tandaiSelesai();
        }
        else if (pilihan == "6")
        {
            tripBuddy.undo();
        }
        else if (pilihan == "7")
        {
            menuPindahHari(tripBuddy);
        }
        else if (pilihan == "8")
        {
            tripBuddy.tampilkanSemuaItinerary();
            inputTeks("Tekan Enter untuk kembali...");
        }
        else
        {
            cout << "[!] Pilih angka 0 sampai 8.\n";
        }
    }

    return 0;
}
