#ifndef TANGGAL_H
#define TANGGAL_H

#include <string>

using namespace std;

struct Tanggal
{
    int hari;
    int bulan;
    int tahun;
};

bool tahunKabisat(int tahun)
{
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

int jumlahHariDalamBulan(int bulan, int tahun)
{
    int hariPerBulan[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && tahunKabisat(tahun))
    {
        return 29;
    }
    return hariPerBulan[bulan - 1];
}

bool tanggalValid(Tanggal t)
{
    if (t.tahun < 1 || t.bulan < 1 || t.bulan > 12)
    {
        return false;
    }
    return t.hari >= 1 && t.hari <= jumlahHariDalamBulan(t.bulan, t.tahun);
}

bool tanggalSama(Tanggal a, Tanggal b)
{
    return a.hari == b.hari && a.bulan == b.bulan && a.tahun == b.tahun;
}

// true kalau a lebih awal dari b
bool tanggalLebihAwal(Tanggal a, Tanggal b)
{
    if (a.tahun != b.tahun)
        return a.tahun < b.tahun;
    if (a.bulan != b.bulan)
        return a.bulan < b.bulan;
    return a.hari < b.hari;
}

Tanggal tanggalBerikutnya(Tanggal t)
{
    t.hari++;
    if (t.hari > jumlahHariDalamBulan(t.bulan, t.tahun))
    {
        t.hari = 1;
        t.bulan++;
        if (t.bulan > 12)
        {
            t.bulan = 1;
            t.tahun++;
        }
    }
    return t;
}

string formatTanggal(Tanggal t)
{
    string d = (t.hari < 10 ? "0" : "") + to_string(t.hari);
    string b = (t.bulan < 10 ? "0" : "") + to_string(t.bulan);
    return d + "-" + b + "-" + to_string(t.tahun);
}

#endif
