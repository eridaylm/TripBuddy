#ifndef KELOMPOK_H
#define KELOMPOK_H

#include "destinasi.h"
#include "antrian.h"

// satu kelompok wisata dalam satu tanggal, punya tour guide sendiri,
// daftar destinasi sendiri (DLL), dan antrian kunjungan sendiri (Queue)
struct NodeKelompok
{
    string nama;
    string tourGuide;
    NodeDestinasi *head;
    NodeDestinasi *tail;
    Antrian antrian;
    NodeKelompok *next;

    NodeKelompok(string namaKelompok, string guide)
    {
        nama = namaKelompok;
        tourGuide = guide;
        head = nullptr;
        tail = nullptr;
        next = nullptr;
    }

    int jumlahDestinasi()
    {
        int n = 0;
        for (NodeDestinasi *temp = head; temp != nullptr; temp = temp->next)
            n++;
        return n;
    }

    // posisi mulai dari 1
    NodeDestinasi *destinasiKe(int posisi)
    {
        NodeDestinasi *temp = head;
        for (int i = 1; temp != nullptr && i < posisi; i++)
            temp = temp->next;
        return temp;
    }

    // posisi destinasi pertama dengan nama tsb, 0 kalau tidak ada
    int posisiDestinasi(string namaDestinasi)
    {
        int posisi = 1;
        for (NodeDestinasi *temp = head; temp != nullptr; temp = temp->next, posisi++)
        {
            if (temp->nama == namaDestinasi)
                return posisi;
        }
        return 0;
    }

    // lepas node dari DLL (node belum di-delete)
    void lepas(NodeDestinasi *target)
    {
        if (target->prev != nullptr)
            target->prev->next = target->next;
        else
            head = target->next;

        if (target->next != nullptr)
            target->next->prev = target->prev;
        else
            tail = target->prev;

        target->prev = target->next = nullptr;
    }

    // pasang node di posisi tertentu, lewat ujung = taruh di belakang
    void sisipkan(NodeDestinasi *baru, int posisi)
    {
        NodeDestinasi *setelah = destinasiKe(posisi); // node yang akan digeser
        if (head == nullptr)
        {
            head = tail = baru;
        }
        else if (setelah == nullptr) // di belakang
        {
            tail->next = baru;
            baru->prev = tail;
            tail = baru;
        }
        else // di depan atau di tengah
        {
            baru->next = setelah;
            baru->prev = setelah->prev;
            if (setelah->prev != nullptr)
                setelah->prev->next = baru;
            else
                head = baru;
            setelah->prev = baru;
        }
    }

    // isi ulang Queue dari DLL, hanya yang statusnya "Belum"
    void susunAntrian()
    {
        antrian.kosongkan();
        for (NodeDestinasi *temp = head; temp != nullptr; temp = temp->next)
        {
            if (temp->status == "Belum")
                antrian.enqueue(temp);
        }
    }

    void sisipDestinasi(string namaDestinasi, string status, int posisi)
    {
        NodeDestinasi *baru = new NodeDestinasi(namaDestinasi);
        baru->status = status;
        sisipkan(baru, posisi);
        susunAntrian();
    }

    void hapusKe(int posisi)
    {
        NodeDestinasi *target = destinasiKe(posisi);
        if (target == nullptr)
            return;
        lepas(target);
        delete target;
        susunAntrian();
    }

    void pindahUrutan(int dari, int ke)
    {
        NodeDestinasi *target = destinasiKe(dari);
        if (target == nullptr)
            return;
        lepas(target);
        sisipkan(target, ke);
        susunAntrian();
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
        antrian.kosongkan();
        while (head != nullptr)
        {
            NodeDestinasi *hapus = head;
            head = head->next;
            delete hapus;
        }
    }
};

#endif