//
//  MLL.h
//  TUBES
//
#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Anime {
    int idAnime;            //  id berupa angka
    string judul;
    string genre;
};

struct Episode {
    int nomor;
    string judulEpisode;
    float rating;
    int durasi;             // durasi
};

typedef struct elmChild *adrChild;
typedef struct elmParent *adrParent;

struct elmChild {
    Episode info;
    adrChild next;
};

struct elmParent {
    Anime info;
    adrParent next;
    adrChild firstChild;
};

struct List {
    adrParent first;
};

// ---------- operasi list (parent) ----------
void createList(List &L);
adrParent createParent(Anime x);
void insertParent(List &L, adrParent P);
void deleteParent(List &L, string judul);
adrParent findParent(List L, string judul);
adrParent findParentById(List L, int id);
void printParent(List L);
void editAnime(adrParent P, string judulBaru, string genreBaru);

// operasi list (child)
adrChild createChild(Episode x);
void insertChild(adrParent P, adrChild C);
void deleteChild(adrParent P, int nomor);
adrChild findChild(adrParent P, int nomor);
void printEpisode(adrChild C);
void printChild(adrParent P);
void editEpisode(adrChild C, string judulBaru, float ratingBaru, int durasiBaru);

// tampil dan hitung
void printAll(List L);
int countChild(adrParent P);
float avgRating(adrParent P);
string formatDurasi(int detik);

//  subprogram baru
void animeTerbanyak(List L);
void rankingRating(List L);
void episodeTerpanjang(List L);

//  input dari main
string inputString(string pesan);
int inputInt(string pesan);
float inputFloat(string pesan);
int inputRentang(string pesan, int minimal, int maksimal);
float inputRating(string pesan);
int inputDurasi();

// dipindah dari main.cpp
void tambahAnime(List &L, int id, string judul, string genre);
void tambahEpisode(adrParent P, int nomor, string judul, float rating, int durasi);

void isiDataAwal(List &L);
void menu();
void menuTambahAnime(List &L);
void menuCariAnime(List L);
void menuHapusAnime(List &L);
void menuTambahEpisode(List L);
void menuCariEpisode(List L);
void menuHapusEpisode(List L);
void menuTampilEpisode(List L);
void menuJumlahDanRata(List L);
void menuEditAnime(List &L);
void menuEditEpisode(List L);
void jalankanProgram(List &L);

#endif
