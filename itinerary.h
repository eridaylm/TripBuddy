#ifndef ITINERARY_H
#define ITINERARY_H

#include "hari.h"
#include "riwayat.h"

struct ListItinerary
{
    NodeHari *headHari; // SLL hari
    NodeHari *tailHari;
    NodeHari *hariAktif; // hari yang sedang dibuka
    Riwayat riwayat;     // Stack untuk undo
    Tanggal mulai;
    Tanggal selesai;
    bool rentangDiatur;

    ListItinerary()
    {
        headHari = nullptr;
        tailHari = nullptr;
        hariAktif = nullptr;
        rentangDiatur = false;
    }

    // semua hari dibuat sekaligus dari rentang tanggal
    bool aturRentang(Tanggal tglMulai, Tanggal tglSelesai)
    {
        if (rentangDiatur)
        {
            cout << "[!] Rentang tanggal sudah diatur.\n";
            return false;
        }
        if (!tanggalValid(tglMulai) || !tanggalValid(tglSelesai))
        {
            cout << "[!] Tanggal tidak valid.\n";
            return false;
        }
        if (tanggalLebihAwal(tglSelesai, tglMulai))
        {
            cout << "[!] Tanggal selesai tidak boleh sebelum tanggal mulai.\n";
            return false;
        }

        Tanggal sekarang = tglMulai;
        int urutan = 1;
        while (true)
        {
            NodeHari *baru = new NodeHari(sekarang, urutan++);
            if (headHari == nullptr)
                headHari = baru;
            else
                tailHari->next = baru;
            tailHari = baru;

            if (tanggalSama(sekarang, tglSelesai))
                break;
            sekarang = tanggalBerikutnya(sekarang);
        }

        mulai = tglMulai;
        selesai = tglSelesai;
        rentangDiatur = true;
        hariAktif = headHari;
        cout << "[+] Perjalanan " << formatTanggal(mulai) << " s/d " << formatTanggal(selesai)
             << " (" << tailHari->hariKe << " hari) berhasil dibuat.\n";
        return true;
    }

    NodeHari *cariHari(Tanggal tgl)
    {
        NodeHari *temp = headHari;
        while (temp != nullptr && !tanggalSama(temp->tanggal, tgl))
        {
            temp = temp->next;
        }
        return temp;
    }

    // ---------- PINDAH HARI ----------

    void hariSebelumnya()
    {
        if (hariAktif == headHari)
        {
            cout << "[!] Ini sudah hari pertama.\n";
            return;
        }
        // SLL tidak punya prev, jadi ditelusuri dari head
        NodeHari *temp = headHari;
        while (temp->next != hariAktif)
            temp = temp->next;
        hariAktif = temp;
    }

    void hariBerikutnya()
    {
        if (hariAktif->next == nullptr)
        {
            cout << "[!] Ini sudah hari terakhir.\n";
            return;
        }
        hariAktif = hariAktif->next;
    }

    void keTanggal(Tanggal tgl)
    {
        NodeHari *hari = cariHari(tgl);
        if (hari == nullptr)
        {
            cout << "[!] Tanggal " << formatTanggal(tgl) << " di luar rentang perjalanan.\n";
            return;
        }
        hariAktif = hari;
    }

    // ---------- DESTINASI (pada hari aktif) ----------

    void tambahDestinasi(string namaDestinasi)
    {
        int posisi = hariAktif->jumlahDestinasi() + 1;
        hariAktif->sisipDestinasi(namaDestinasi, "Belum", posisi);
        riwayat.push(TAMBAH, hariAktif, namaDestinasi, posisi);
        cout << "[+] \"" << namaDestinasi << "\" ditambahkan ke HARI " << hariAktif->hariKe << ".\n";
    }

    void hapusDestinasi(int posisi)
    {
        NodeDestinasi *target = hariAktif->destinasiKe(posisi);
        if (target == nullptr)
            return;
        string nama = target->nama;
        string status = target->status;
        hariAktif->hapusKe(posisi);
        riwayat.push(HAPUS, hariAktif, nama, posisi, status);
        cout << "[-] \"" << nama << "\" dihapus (bisa dikembalikan lewat Undo).\n";
    }

    void ubahUrutan(int dari, int ke)
    {
        int jumlah = hariAktif->jumlahDestinasi();
        if (dari < 1 || dari > jumlah || ke < 1 || ke > jumlah)
        {
            cout << "[!] Nomor urutan harus 1 sampai " << jumlah << ".\n";
            return;
        }
        if (dari == ke)
        {
            cout << "[!] Posisinya sama, tidak ada yang diubah.\n";
            return;
        }
        string nama = hariAktif->destinasiKe(dari)->nama;
        hariAktif->pindahUrutan(dari, ke);
        riwayat.push(PINDAH, hariAktif, nama, dari, "Belum", ke);
        cout << "[~] \"" << nama << "\" dipindah ke urutan " << ke << ".\n";
    }

    void lihatBerikutnya()
    {
        if (hariAktif->antrian.kosong())
        {
            cout << "Tidak ada destinasi yang menunggu dikunjungi.\n";
            return;
        }
        cout << "Destinasi berikutnya: " << hariAktif->antrian.front->data->nama << "\n";
    }

    // yang ditandai selalu destinasi paling depan di antrian (FIFO)
    void tandaiSelesai()
    {
        NodeDestinasi *target = hariAktif->antrian.dequeue();
        if (target == nullptr)
        {
            cout << "[!] Tidak ada destinasi yang menunggu dikunjungi.\n";
            return;
        }
        target->status = "Selesai";

        int posisi = 1;
        for (NodeDestinasi *temp = hariAktif->head; temp != target; temp = temp->next)
            posisi++;
        riwayat.push(SELESAI, hariAktif, target->nama, posisi);
        cout << "[v] \"" << target->nama << "\" selesai dikunjungi.\n";
    }

    void undo()
    {
        riwayat.undo();
    }

    void tampilkanSemuaItinerary()
    {
        cout << "\n==========================================\n";
        cout << "        DAFTAR ITINERARY TRIPBUDDY        \n";
        cout << "==========================================\n";

        if (!rentangDiatur)
        {
            cout << "Rentang tanggal belum diatur.\n";
            cout << "==========================================\n";
            return;
        }

        cout << "Periode: " << formatTanggal(mulai) << " s/d " << formatTanggal(selesai) << "\n";
        cout << "------------------------------------------\n";
        for (NodeHari *temp = headHari; temp != nullptr; temp = temp->next)
        {
            temp->tampilkan();
            cout << "------------------------------------------\n";
        }
    }

    ~ListItinerary()
    {
        while (headHari != nullptr)
        {
            NodeHari *hapus = headHari;
            headHari = headHari->next;
            delete hapus;
        }
    }
};

#endif
