#ifndef HARI_H
#define HARI_H

#include "tanggal.h"
#include "kelompok.h"

// satu tanggal dalam rentang perjalanan, bisa punya banyak kelompok
struct NodeHari
{
    Tanggal tanggal;
    int hariKe;
    NodeKelompok *headKelompok;
    NodeHari *next;

    NodeHari(Tanggal tgl, int urutan)
    {
        tanggal = tgl;
        hariKe = urutan;
        headKelompok = nullptr;
        next = nullptr;
    }

    NodeKelompok *cariKelompok(string nama)
    {
        NodeKelompok *temp = headKelompok;
        while (temp != nullptr && temp->nama != nama)
        {
            temp = temp->next;
        }
        return temp;
    }

    void tambahKelompok(string nama, string tourGuide)
    {
        if (cariKelompok(nama) != nullptr)
        {
            cout << "[!] Kelompok " << nama << " sudah ada di tanggal " << formatTanggal(tanggal) << ".\n";
            return;
        }

        NodeKelompok *baru = new NodeKelompok(nama, tourGuide);
        if (headKelompok == nullptr)
        {
            headKelompok = baru;
        }
        else
        {
            NodeKelompok *temp = headKelompok;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = baru;
        }
        cout << "[+] Kelompok " << nama << " (guide: " << tourGuide << ") dibuat pada "
             << formatTanggal(tanggal) << ".\n";
    }

    void tampilkan()
    {
        cout << ">> HARI " << hariKe << " - " << formatTanggal(tanggal) << "\n";
        if (headKelompok == nullptr)
        {
            cout << "   (Belum ada kelompok)\n";
            return;
        }
        for (NodeKelompok *temp = headKelompok; temp != nullptr; temp = temp->next)
        {
            temp->tampilkan();
        }
    }

    ~NodeHari()
    {
        while (headKelompok != nullptr)
        {
            NodeKelompok *hapus = headKelompok;
            headKelompok = headKelompok->next;
            delete hapus;
        }
    }
};

#endif
