#ifndef KELOMPOK_H
#define KELOMPOK_H

#include "destinasi.h"

// satu kelompok wisata dalam satu tanggal, punya tour guide sendiri
// dan daftar destinasi sendiri (DLL)
struct NodeKelompok
{
    string nama;
    string tourGuide;
    NodeDestinasi *head;
    NodeDestinasi *tail;
    NodeKelompok *next;

    NodeKelompok(string namaKelompok, string guide)
    {
        nama = namaKelompok;
        tourGuide = guide;
        head = nullptr;
        tail = nullptr;
        next = nullptr;
    }

    void tambahDestinasi(string namaDestinasi)
    {
        NodeDestinasi *baru = new NodeDestinasi(namaDestinasi);

        if (head == nullptr)
        {
            head = tail = baru;
        }
        else
        {
            tail->next = baru;
            baru->prev = tail;
            tail = baru;
        }
        cout << "[+] \"" << namaDestinasi << "\" ditambahkan ke Kelompok " << nama << ".\n";
    }

    NodeDestinasi *cariDestinasi(string namaDestinasi)
    {
        NodeDestinasi *temp = head;
        while (temp != nullptr && temp->nama != namaDestinasi)
        {
            temp = temp->next;
        }
        return temp;
    }

    void hapusDestinasi(string namaDestinasi)
    {
        NodeDestinasi *target = cariDestinasi(namaDestinasi);
        if (target == nullptr)
        {
            cout << "[!] \"" << namaDestinasi << "\" tidak ada di Kelompok " << nama << ".\n";
            return;
        }

        if (target->prev != nullptr)
            target->prev->next = target->next;
        else
            head = target->next;

        if (target->next != nullptr)
            target->next->prev = target->prev;
        else
            tail = target->prev;

        delete target;
        cout << "[-] \"" << namaDestinasi << "\" dihapus dari Kelompok " << nama << ".\n";
    }

    void tandaiSelesai(string namaDestinasi)
    {
        NodeDestinasi *target = cariDestinasi(namaDestinasi);
        if (target == nullptr)
        {
            cout << "[!] \"" << namaDestinasi << "\" tidak ada di Kelompok " << nama << ".\n";
            return;
        }
        target->status = "Selesai";
    }

    void tampilkan()
    {
        cout << "   Kelompok " << nama << " (Tour guide: " << tourGuide << ")\n";
        if (head == nullptr)
        {
            cout << "      (Belum ada destinasi)\n";
            return;
        }

        int urutan = 1;
        for (NodeDestinasi *temp = head; temp != nullptr; temp = temp->next)
        {
            cout << "      " << urutan++ << ". " << temp->nama
                 << " [" << temp->status << "]\n";
        }
    }

    ~NodeKelompok()
    {
        while (head != nullptr)
        {
            NodeDestinasi *hapus = head;
            head = head->next;
            delete hapus;
        }
    }
};

#endif
