#ifndef ITINERARY_H
#define ITINERARY_H

#include "hari.h"

struct ListItinerary
{
    NodeHari *headHari;
    NodeHari *tailHari;
    Tanggal mulai;
    Tanggal selesai;
    bool rentangDiatur;

    ListItinerary()
    {
        headHari = nullptr;
        tailHari = nullptr;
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

    void tambahKelompok(Tanggal tgl, string namaKelompok, string tourGuide)
    {
        if (!rentangDiatur)
        {
            cout << "[!] Atur rentang tanggal dulu sebelum menambah kelompok.\n";
            return;
        }
        NodeHari *hari = cariHari(tgl);
        if (hari == nullptr)
        {
            cout << "[!] Tanggal " << formatTanggal(tgl) << " di luar rentang perjalanan.\n";
            return;
        }
        hari->tambahKelompok(namaKelompok, tourGuide);
    }

    void tambahDestinasi(Tanggal tgl, string namaKelompok, string namaDestinasi)
    {
        if (!rentangDiatur)
        {
            cout << "[!] Atur rentang tanggal dulu sebelum menambah destinasi.\n";
            return;
        }
        NodeHari *hari = cariHari(tgl);
        if (hari == nullptr)
        {
            cout << "[!] Tanggal " << formatTanggal(tgl) << " di luar rentang perjalanan.\n";
            return;
        }
        NodeKelompok *kelompok = hari->cariKelompok(namaKelompok);
        if (kelompok == nullptr)
        {
            cout << "[!] Kelompok " << namaKelompok << " belum ada di tanggal " << formatTanggal(tgl) << ".\n";
            return;
        }
        kelompok->tambahDestinasi(namaDestinasi);
    }

    void hapusDestinasi(Tanggal tgl, string namaKelompok, string namaDestinasi)
    {
        NodeHari *hari = cariHari(tgl);
        NodeKelompok *kelompok = (hari == nullptr) ? nullptr : hari->cariKelompok(namaKelompok);
        if (kelompok == nullptr)
        {
            cout << "[!] Tanggal atau kelompok tidak ditemukan.\n";
            return;
        }
        kelompok->hapusDestinasi(namaDestinasi);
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
