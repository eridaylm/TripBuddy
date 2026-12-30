#ifndef ANTRIAN_H
#define ANTRIAN_H

#include "destinasi.h"

// node antrian: menunjuk ke destinasi yang ada di DLL (tidak menyalin data)
struct NodeAntrian
{
    NodeDestinasi *data;
    NodeAntrian *next;
};

// QUEUE (FIFO): destinasi yang belum dikunjungi, sesuai urutan kunjungan
struct Antrian
{
    NodeAntrian *front;
    NodeAntrian *rear;

    Antrian()
    {
        front = nullptr;
        rear = nullptr;
    }

    bool kosong()
    {
        return front == nullptr;
    }

    void enqueue(NodeDestinasi *destinasi)
    {
        NodeAntrian *baru = new NodeAntrian{destinasi, nullptr};
        if (kosong())
        {
            front = rear = baru;
        }
        else
        {
            rear->next = baru;
            rear = baru;
        }
    }

    // ambil destinasi paling depan, nullptr kalau antrian kosong
    NodeDestinasi *dequeue()
    {
        if (kosong())
            return nullptr;

        NodeAntrian *hapus = front;
        NodeDestinasi *destinasi = hapus->data;
        front = front->next;
        if (front == nullptr)
            rear = nullptr;
        delete hapus;
        return destinasi;
    }

    void kosongkan()
    {
        while (!kosong())
            dequeue();
    }

    ~Antrian()
    {
        kosongkan();
    }
};

#endif
