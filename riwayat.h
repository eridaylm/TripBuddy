#ifndef RIWAYAT_H
#define RIWAYAT_H

#include "hari.h"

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
    NodeHari *hari;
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

    void push(JenisAksi jenis, NodeHari *hari, string nama, int posisi,
              string status = "Belum", int posisiBaru = 0)
    {
        top = new NodeAksi{jenis, hari, nama, status, posisi, posisiBaru, top};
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
        NodeHari *h = aksi->hari;

        if (aksi->jenis == TAMBAH)
        {
            h->hapusKe(aksi->posisi);
            cout << "[<] Batal tambah \"" << aksi->nama << "\"";
        }
        else if (aksi->jenis == HAPUS)
        {
            h->sisipDestinasi(aksi->nama, aksi->status, aksi->posisi);
            cout << "[<] Batal hapus \"" << aksi->nama << "\"";
        }
        else if (aksi->jenis == PINDAH)
        {
            h->pindahUrutan(aksi->posisiBaru, aksi->posisi);
            cout << "[<] Batal ubah urutan \"" << aksi->nama << "\"";
        }
        else
        {
            h->destinasiKe(aksi->posisi)->status = "Belum";
            h->susunAntrian();
            cout << "[<] Batal tandai selesai \"" << aksi->nama << "\"";
        }
        cout << " di HARI " << h->hariKe << ".\n";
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
