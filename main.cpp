#include "itinerary.h"

int main()
{
    ListItinerary tripBuddy;

    // belum ada rentang tanggal, harus ditolak
    cout << "=== COBA TAMBAH DESTINASI SEBELUM ATUR TANGGAL ===\n";
    tripBuddy.tambahDestinasi({5, 12, 2026}, "A", "Candi Borobudur");

    cout << "\n=== ATUR RENTANG TANGGAL ===\n";
    tripBuddy.aturRentang({5, 12, 2026}, {7, 12, 2026});

    cout << "\n=== KELOMPOK & TOUR GUIDE ===\n";
    tripBuddy.tambahKelompok({5, 12, 2026}, "A", "Pak Budi");
    tripBuddy.tambahKelompok({5, 12, 2026}, "B", "Bu Sari");
    tripBuddy.tambahKelompok({6, 12, 2026}, "A", "Pak Budi");

    cout << "\n=== MENAMBAHKAN DESTINASI ===\n";
    tripBuddy.tambahDestinasi({5, 12, 2026}, "A", "Candi Borobudur");
    tripBuddy.tambahDestinasi({5, 12, 2026}, "A", "Museum Ullen Sentalu");
    tripBuddy.tambahDestinasi({5, 12, 2026}, "B", "Keraton Yogyakarta");
    tripBuddy.tambahDestinasi({5, 12, 2026}, "B", "Taman Sari");
    tripBuddy.tambahDestinasi({6, 12, 2026}, "A", "Pantai Parangtritis");
    tripBuddy.tambahDestinasi({9, 12, 2026}, "A", "Jalan Malioboro"); // di luar rentang

    tripBuddy.tampilkanSemuaItinerary();

    cout << "\n=== MENGHAPUS DESTINASI ===\n";
    tripBuddy.hapusDestinasi({5, 12, 2026}, "A", "Museum Ullen Sentalu");

    tripBuddy.tampilkanSemuaItinerary();

    return 0;
}
