#ifndef RIWAYAT_H
#define RIWAYAT_H

#include "kelompok.h"

enum JenisAksi
{
    TAMBAH,
    HAPUS,
    PINDAH,
    SELESAI
};

// satu catatan perubahan, cukup untuk dibalikkan
struct NodeAksi
{
    JenisAksi jenis;
    NodeKelompok *kelompok;
    string nama;   // nama destinasi
    string status; // status sebelum dihapus
    int posisi;    // posisi asal
    int posisiBaru; // khusus PINDAH
    NodeAksi *next;
};

// STACK (LIFO): perubahan terakhir ada di paling atas
struct Riwayat
{
    NodeAksi *top;

    Riwayat()
    {
        top = nullptr;
    }

    bool kosong()
    {
        return top == nullptr;
    }

    void push(JenisAksi jenis, NodeKelompok *kelompok, string nama, int posisi,
              string status = "Belum", int posisiBaru = 0)
    {
        top = new NodeAksi{jenis, kelompok, nama, status, posisi, posisiBaru, top};
    }

    void undo()
    {
        if (kosong())
        {
            cout << "[!] Belum ada perubahan yang bisa dibatalkan.\n";
            return;
        }

        NodeAksi *aksi = top; // pop
        top = top->next;
        NodeKelompok *k = aksi->kelompok;

        if (aksi->jenis == TAMBAH)
        {
            k->hapusKe(aksi->posisi);
            cout << "[<] Batal tambah \"" << aksi->nama << "\"";
        }
        else if (aksi->jenis == HAPUS)
        {
            k->sisipDestinasi(aksi->nama, aksi->status, aksi->posisi);
            cout << "[<] Batal hapus \"" << aksi->nama << "\"";
        }
        else if (aksi->jenis == PINDAH)
        {
            k->pindahUrutan(aksi->posisiBaru, aksi->posisi);
            cout << "[<] Batal ubah urutan \"" << aksi->nama << "\"";
        }
        else
        {
            k->destinasiKe(aksi->posisi)->status = "Belum";
            k->susunAntrian();
            cout << "[<] Batal tandai selesai \"" << aksi->nama << "\"";
        }
        cout << " di Kelompok " << k->nama << ".\n";
        delete aksi;
    }

    ~Riwayat()
    {
        while (top != nullptr)
        {
            NodeAksi *hapus = top;
            top = top->next;
            delete hapus;
        }
    }
};

#endif