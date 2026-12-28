#include "MLL.h"

void createList(List &L) {
    L.first = NULL;
}

adrParent createParent(Anime x) {
    adrParent P = new elmParent;
    P->info = x;
    P->next = NULL;
    P->firstChild = NULL;
    return P;
}

void insertParent(List &L, adrParent P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteParent(List &L, string judul) {
    if (L.first == NULL) {
        cout << "List anime kosong." << endl;
        return;
    }
    adrParent P = L.first;
    adrParent prev = NULL;
    while (P != NULL && P->info.judul != judul) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        cout << "Anime \"" << judul << "\" tidak ditemukan." << endl;
        return;
    }
    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    adrChild C = P->firstChild;
    while (C != NULL) {
        adrChild temp = C;
        C = C->next;
        delete temp;
    }
    delete P;
    cout << "Anime \"" << judul << "\" beserta seluruh episodenya berhasil dihapus." << endl;
}

adrParent findParent(List L, string judul) {
    adrParent P = L.first;
    while (P != NULL && P->info.judul != judul) {
        P = P->next;
    }
    return P;
}

adrParent findParentById(List L, int id) {
    adrParent P = L.first;
    while (P != NULL && P->info.idAnime != id) {
        P = P->next;
    }
    return P;
}

void printParent(List L) {
    if (L.first == NULL) {
        cout << "List anime kosong." << endl;
        return;
    }
    adrParent P = L.first;
    int i = 1;
    while (P != NULL) {
        cout << i << ". [ID " << P->info.idAnime << "] " << P->info.judul
             << " | Genre: " << P->info.genre
             << " | Jumlah episode: " << countChild(P) << endl;
        P = P->next;
        i++;
    }
}

void editAnime(adrParent P, string judulBaru, string genreBaru) {
    P->info.judul = judulBaru;
    P->info.genre = genreBaru;
}


adrChild createChild(Episode x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = NULL;
    return C;
}

void insertChild(adrParent P, adrChild C) {
    if (P->firstChild == NULL) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

void deleteChild(adrParent P, int nomor) {
    if (P->firstChild == NULL) {
        cout << "Anime \"" << P->info.judul << "\" belum memiliki episode." << endl;
        return;
    }
    adrChild C = P->firstChild;
    adrChild prev = NULL;
    while (C != NULL && C->info.nomor != nomor) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) {
        cout << "Episode " << nomor << " tidak ditemukan." << endl;
        return;
    }
    if (prev == NULL) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    cout << "Episode " << nomor << " berhasil dihapus dari \"" << P->info.judul << "\"." << endl;
}

adrChild findChild(adrParent P, int nomor) {
    adrChild C = P->firstChild;
    while (C != NULL && C->info.nomor != nomor) {
        C = C->next;
    }
    return C;
}

void printEpisode(adrChild C) {
    cout << "Ep " << C->info.nomor << ": " << C->info.judulEpisode
         << " | Rating: " << C->info.rating
         << " | Durasi: " << formatDurasi(C->info.durasi) << endl;
}

void printChild(adrParent P) {
    if (P->firstChild == NULL) {
        cout << "   (belum ada episode)" << endl;
        return;
    }
    adrChild C = P->firstChild;
    while (C != NULL) {
        cout << "   - ";
        printEpisode(C);
        C = C->next;
    }
}

void editEpisode(adrChild C, string judulBaru, float ratingBaru, int durasiBaru) {
    C->info.judulEpisode = judulBaru;
    C->info.rating = ratingBaru;
    C->info.durasi = durasiBaru;
}


void printAll(List L) {
    if (L.first == NULL) {
        cout << "Data kosong." << endl;
        return;
    }
    adrParent P = L.first;
    while (P != NULL) {
        cout << "[ID " << P->info.idAnime << "] " << P->info.judul
             << " [" << P->info.genre << "]" << endl;
        printChild(P);
        P = P->next;
    }
}

int countChild(adrParent P) {
    int n = 0;
    adrChild C = P->firstChild;
    while (C != NULL) {
        n++;
        C = C->next;
    }
    return n;
}

float avgRating(adrParent P) {
    int n = 0;
    float total = 0;
    adrChild C = P->firstChild;
    while (C != NULL) {
        total += C->info.rating;
        n++;
        C = C->next;
    }
    if (n == 0) {
        return 0;
    }
    return total / n;
}

string formatDurasi(int detik) {
    int menit = detik / 60;
    int sisa = detik % 60;
    return to_string(menit) + " menit " + to_string(sisa) + " detik";
}


void animeTerbanyak(List L) {
    if (L.first == NULL) {
        cout << "List anime kosong." << endl;
        return;
    }
    int maks = 0;
    adrParent P = L.first;
    while (P != NULL) {
        if (countChild(P) > maks) {
            maks = countChild(P);
        }
        P = P->next;
    }
    if (maks == 0) {
        cout << "Belum ada episode pada anime mana pun." << endl;
        return;
    }
    cout << "Anime dengan episode terbanyak (" << maks << " episode):" << endl;
    P = L.first;
    while (P != NULL) {
        if (countChild(P) == maks) {
            cout << "- [ID " << P->info.idAnime << "] " << P->info.judul << endl;
        }
        P = P->next;
    }
}

void rankingRating(List L) {
    int n = 0;
    adrParent P = L.first;
    while (P != NULL) {
        if (countChild(P) > 0) {
            n++;
        }
        P = P->next;
    }
    if (n == 0) {
        cout << "Belum ada episode, rating belum bisa dihitung." << endl;
        return;
    }

    adrParent *arr = new adrParent[n];
    int k = 0;
    P = L.first;
    while (P != NULL) {
        if (countChild(P) > 0) {
            arr[k] = P;
            k++;
        }
        P = P->next;
    }

    for (int i = 0; i < n - 1; i++) {
        int maks = i;
        for (int j = i + 1; j < n; j++) {
            if (avgRating(arr[j]) > avgRating(arr[maks])) {
                maks = j;
            }
        }
        adrParent tmp = arr[i];
        arr[i] = arr[maks];
        arr[maks] = tmp;
    }

    cout << "Ranking rata-rata rating (tertinggi ke terendah):" << endl;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". [ID " << arr[i]->info.idAnime << "] " << arr[i]->info.judul
             << " | Rata-rata: " << avgRating(arr[i])
             << " | Episode: " << countChild(arr[i]) << endl;
    }
    delete[] arr;
}

void episodeTerpanjang(List L) {
    adrParent bestP = NULL;
    adrChild bestC = NULL;
    adrParent P = L.first;
    while (P != NULL) {
        adrChild C = P->firstChild;
        while (C != NULL) {
            if (bestC == NULL || C->info.durasi > bestC->info.durasi) {
                bestC = C;
                bestP = P;
            }
            C = C->next;
        }
        P = P->next;
    }
    if (bestC == NULL) {
        cout << "Belum ada episode." << endl;
        return;
    }
    cout << "Episode terpanjang:" << endl;
    cout << "Anime : [ID " << bestP->info.idAnime << "] " << bestP->info.judul << endl;
    cout << "Episode: " << bestC->info.nomor << " - " << bestC->info.judulEpisode << endl;
    cout << "Durasi : " << formatDurasi(bestC->info.durasi) << endl;
}


string inputString(string pesan) {
    string s;
    cout << pesan;
    getline(cin, s);
    return s;
}

int inputInt(string pesan) {
    string s;
    cout << pesan;
    getline(cin, s);
    try {
        return stoi(s);
    } catch (...) {
        return -1;
    }
}

float inputFloat(string pesan) {
    string s;
    cout << pesan;
    getline(cin, s);
    try {
        return stof(s);
    } catch (...) {
        return -1;
    }
}

int inputRentang(string pesan, int minimal, int maksimal) {
    int x = inputInt(pesan);
    while (x < minimal || x > maksimal) {
        cout << "Input tidak valid. Masukkan angka bulat " << minimal
             << " sampai " << maksimal << "." << endl;
        x = inputInt(pesan);
    }
    return x;
}

float inputRating(string pesan) {
    float r = inputFloat(pesan);
    while (r < 0 || r > 10) {
        cout << "Input tidak valid. Rating harus angka 0 sampai 10." << endl;
        r = inputFloat(pesan);
    }
    return r;
}

int inputDurasi() {
    int total = 0;
    while (total <= 0) {
        int menit = inputRentang("Durasi - menit: ", 0, 999);
        int detik = inputRentang("Durasi - detik (0-59): ", 0, 59);
        total = menit * 60 + detik;
        if (total <= 0) {
            cout << "Durasi harus lebih dari 0 detik." << endl;
        }
    }
    return total;
}


void tambahAnime(List &L, int id, string judul, string genre) {
    Anime a;
    a.idAnime = id;
    a.judul = judul;
    a.genre = genre;
    insertParent(L, createParent(a));
}

void tambahEpisode(adrParent P, int nomor, string judul, float rating, int durasi) {
    Episode e;
    e.nomor = nomor;
    e.judulEpisode = judul;
    e.rating = rating;
    e.durasi = durasi;
    insertChild(P, createChild(e));
}

void isiDataAwal(List &L) {
    tambahAnime(L, 1, "Attack on Titan", "Action");
    tambahAnime(L, 2, "Naruto", "Shounen");
    tambahAnime(L, 3, "Death Note", "Thriller");
    tambahAnime(L, 4, "Demon Slayer", "Action");

    adrParent P = findParentById(L, 1);
    tambahEpisode(P, 1, "To You, in 2000 Years", 9.0, 24 * 60 + 3);
    tambahEpisode(P, 2, "That Day", 9.2, 24 * 60 + 10);
    tambahEpisode(P, 3, "A Dim Light Amid Despair", 8.8, 23 * 60 + 41);

    P = findParentById(L, 2);
    tambahEpisode(P, 1, "Enter: Naruto Uzumaki!", 8.0, 23 * 60 + 20);
    tambahEpisode(P, 2, "My Name Is Konohamaru!", 7.5, 22 * 60 + 5);
    tambahEpisode(P, 3, "Sasuke and Sakura: Friends or Foes?", 7.8, 21 * 60 + 50);

    P = findParentById(L, 3);
    tambahEpisode(P, 1, "Rebirth", 9.5, 23 * 60 + 40);
    tambahEpisode(P, 2, "Confrontation", 9.0, 24 * 60 + 20);
    tambahEpisode(P, 3, "Dealings", 8.5, 23 * 60 + 55);
    tambahEpisode(P, 4, "Pursuit", 9.1, 25 * 60 + 10);
}

void menu() {
    cout << endl;
    cout << "===== ANIME EPISODE TRACKER =====" << endl;
    cout << "1. Tambah anime" << endl;
    cout << "2. Cari anime" << endl;
    cout << "3. Hapus anime" << endl;
    cout << "4. Tampilkan semua anime" << endl;
    cout << "5. Tambah episode" << endl;
    cout << "6. Cari episode" << endl;
    cout << "7. Hapus episode" << endl;
    cout << "8. Tampilkan episode suatu anime" << endl;
    cout << "9. Tampilkan seluruh data" << endl;
    cout << "10. Jumlah episode dan rata-rata rating" << endl;
    cout << "11. Edit anime" << endl;
    cout << "12. Edit episode" << endl;
    cout << "13. Anime dengan episode terbanyak" << endl;
    cout << "14. Ranking rata-rata rating anime" << endl;
    cout << "15. Episode terpanjang" << endl;
    cout << "0. Keluar" << endl;
}

void menuTambahAnime(List &L) {
    string judul = inputString("Judul anime: ");
    if (findParent(L, judul) != NULL) {
        cout << "Anime sudah ada." << endl;
        return;
    }
    int id = inputRentang("ID anime (angka, 1 dst): ", 1, 999999);
    if (findParentById(L, id) != NULL) {
        cout << "ID anime sudah dipakai." << endl;
        return;
    }
    string genre = inputString("Genre: ");
    tambahAnime(L, id, judul, genre);
    cout << "Anime berhasil ditambahkan." << endl;
}

void menuCariAnime(List L) {
    adrParent P = findParent(L, inputString("Judul anime: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
    } else {
        cout << "[ID " << P->info.idAnime << "] " << P->info.judul
             << " | Genre: " << P->info.genre
             << " | Jumlah episode: " << countChild(P) << endl;
    }
}

void menuHapusAnime(List &L) {
    deleteParent(L, inputString("Judul anime yang dihapus: "));
}

void menuTambahEpisode(List L) {
    adrParent P = findParent(L, inputString("Judul anime: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
        return;
    }
    int nomor = inputRentang("Nomor episode: ", 1, 9999);
    if (findChild(P, nomor) != NULL) {
        cout << "Episode dengan nomor tersebut sudah ada." << endl;
        return;
    }
    string judulEp = inputString("Judul episode: ");
    float rating = inputRating("Rating (0-10): ");
    int durasi = inputDurasi();
    tambahEpisode(P, nomor, judulEp, rating, durasi);
    cout << "Episode berhasil ditambahkan." << endl;
}

void menuCariEpisode(List L) {
    adrParent P = findParent(L, inputString("Judul anime: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
        return;
    }
    adrChild C = findChild(P, inputInt("Nomor episode: "));
    if (C == NULL) {
        cout << "Episode tidak ditemukan." << endl;
    } else {
        printEpisode(C);
    }
}

void menuHapusEpisode(List L) {
    adrParent P = findParent(L, inputString("Judul anime: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
    } else {
        deleteChild(P, inputInt("Nomor episode yang dihapus: "));
    }
}

void menuTampilEpisode(List L) {
    adrParent P = findParent(L, inputString("Judul anime: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
    } else {
        cout << P->info.judul << ":" << endl;
        printChild(P);
    }
}

void menuJumlahDanRata(List L) {
    adrParent P = findParent(L, inputString("Judul anime: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
    } else {
        cout << "Jumlah episode: " << countChild(P) << endl;
        cout << "Rata-rata rating: " << avgRating(P) << endl;
    }
}

void menuEditAnime(List &L) {
    adrParent P = findParent(L, inputString("Judul anime yang diubah: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
        return;
    }
    string judulBaru = inputString("Judul baru (kosongkan jika tidak diubah): ");
    if (judulBaru == "") {
        judulBaru = P->info.judul;
    } else if (judulBaru != P->info.judul && findParent(L, judulBaru) != NULL) {
        cout << "Judul sudah dipakai anime lain." << endl;
        return;
    }
    string genreBaru = inputString("Genre baru (kosongkan jika tidak diubah): ");
    if (genreBaru == "") {
        genreBaru = P->info.genre;
    }
    editAnime(P, judulBaru, genreBaru);
    cout << "Data anime berhasil diubah." << endl;
}

void menuEditEpisode(List L) {
    adrParent P = findParent(L, inputString("Judul anime: "));
    if (P == NULL) {
        cout << "Anime tidak ditemukan." << endl;
        return;
    }
    adrChild C = findChild(P, inputInt("Nomor episode yang diubah: "));
    if (C == NULL) {
        cout << "Episode tidak ditemukan." << endl;
        return;
    }
    string judulBaru = inputString("Judul episode baru (kosongkan jika tidak diubah): ");
    if (judulBaru == "") {
        judulBaru = C->info.judulEpisode;
    }
    float ratingBaru = C->info.rating;
    if (inputString("Ubah rating? (y/n): ") == "y") {
        ratingBaru = inputRating("Rating baru (0-10): ");
    }
    int durasiBaru = C->info.durasi;
    if (inputString("Ubah durasi? (y/n): ") == "y") {
        durasiBaru = inputDurasi();
    }
    editEpisode(C, judulBaru, ratingBaru, durasiBaru);
    cout << "Data episode berhasil diubah." << endl;
}

void jalankanProgram(List &L) {
    int pilihan = -1;
    while (pilihan != 0) {
        menu();
        pilihan = inputInt("Pilihan: ");
        cout << endl;

        if (pilihan == 1) {
            menuTambahAnime(L);
        } else if (pilihan == 2) {
            menuCariAnime(L);
        } else if (pilihan == 3) {
            menuHapusAnime(L);
        } else if (pilihan == 4) {
            printParent(L);
        } else if (pilihan == 5) {
            menuTambahEpisode(L);
        } else if (pilihan == 6) {
            menuCariEpisode(L);
        } else if (pilihan == 7) {
            menuHapusEpisode(L);
        } else if (pilihan == 8) {
            menuTampilEpisode(L);
        } else if (pilihan == 9) {
            printAll(L);
        } else if (pilihan == 10) {
            menuJumlahDanRata(L);
        } else if (pilihan == 11) {
            menuEditAnime(L);
        } else if (pilihan == 12) {
            menuEditEpisode(L);
        } else if (pilihan == 13) {
            animeTerbanyak(L);
        } else if (pilihan == 14) {
            rankingRating(L);
        } else if (pilihan == 15) {
            episodeTerpanjang(L);
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}
