#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "struct.h"

//BAGIAN 1: FUNGSI POINTER STRUCT

void inputMahasiswa(MHS *m) {
    printf("Masukkan Nama     : ");
    scanf(" %49[^\n]", m->nama);
    printf("Masukkan Prodi    : ");
    scanf(" %49[^\n]", m->prodi);
    printf("Masukkan Angkatan : ");
    scanf("%d", &m->angkatan);
}

void tampilMahasiswa(MHS *m) {
    printf("NIM: %s | Nama: %s | Prodi: %s | Angkatan: %d\n",
           m->nim, m->nama, m->prodi, m->angkatan);
}

void inputMatkul(MK *mk) {
    printf("Masukkan Nama MK  : ");
    scanf(" %49[^\n]", mk->nama_mk);
    printf("Masukkan SKS      : ");
    scanf("%d", &mk->sks);
}

void tampilMatkul(MK *mk) {
    printf("Kode: %s | Nama MK: %s | SKS: %d\n",
           mk->kode_mk, mk->nama_mk, mk->sks);
}

//BAGIAN 2: FUNGSI PENGECEK & PENAMPIL NAMA

int cekMahasiswa(char nimDicari[]) {
    FILE *fp = fopen("mahasiswa.dat", "rb");
    if (fp == NULL) return 0;

    MHS m;
    while (fread(&m, sizeof(MHS), 1, fp) == 1) {
        if (strcmp(m.nim, nimDicari) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int cekMatkul(char kodeDicari[]) {
    FILE *fp = fopen("matakuliah.dat", "rb");
    if (fp == NULL) return 0;

    MK mk;
    while (fread(&mk, sizeof(MK), 1, fp) == 1) {
        if (strcmp(mk.kode_mk, kodeDicari) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int cekKRS(char nimDicari[], char kodeDicari[]) {
    FILE *fp = fopen("krs.dat", "rb");
    if (fp == NULL) return 0;

    KRS k;
    while (fread(&k, sizeof(KRS), 1, fp) == 1) {
        if (strcmp(k.nim, nimDicari) == 0 && strcmp(k.kode_mk, kodeDicari) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void cetakNamaMahasiswa(char nimDicari[]) {
    FILE *fp = fopen("mahasiswa.dat", "rb");
    if (fp == NULL) {
        printf("?");
        return;
    }

    MHS m;
    while (fread(&m, sizeof(MHS), 1, fp) == 1) {
        if (strcmp(m.nim, nimDicari) == 0) {
            printf("%s", m.nama);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("?");
}

void cetakInfoMatkul(char kodeDicari[]) {
    FILE *fp = fopen("matakuliah.dat", "rb");
    if (fp == NULL) {
        printf("?");
        return;
    }

    MK mk;
    while (fread(&mk, sizeof(MK), 1, fp) == 1) {
        if (strcmp(mk.kode_mk, kodeDicari) == 0) {
            printf("%s - %d SKS", mk.nama_mk, mk.sks);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("?");
}

//BAGIAN 3: CRUD MAHASISWA (mahasiswa.dat)

void tambahMhs(void) {
    MHS baru;
    printf("\n--- Tambah Mahasiswa ---\n");
    printf("Masukkan NIM      : ");
    scanf("%19s", baru.nim);

    if (cekMahasiswa(baru.nim) == 1) {
        printf("Gagal! NIM sudah terdaftar.\n");
        return;
    }

    inputMahasiswa(&baru);

    FILE *fp = fopen("mahasiswa.dat", "ab");
    if (fp == NULL) {
        printf("Gagal membuka file!\n");
        return;
    }
    fwrite(&baru, sizeof(MHS), 1, fp);
    fclose(fp);
    printf("Data mahasiswa berhasil disimpan!\n");
}

void lihatMhs(void) {
    FILE *fp = fopen("mahasiswa.dat", "rb");
    if (fp == NULL) {
        printf("\nBelum ada data mahasiswa.\n");
        return;
    }

    MHS m;
    int ada = 0;
    printf("\n--- Daftar Mahasiswa ---\n");
    while (fread(&m, sizeof(MHS), 1, fp) == 1) {
        tampilMahasiswa(&m);
        ada = 1;
    }
    if (ferror(fp)) {
        printf("Terjadi galat saat membaca file.\n");
    } else if (ada == 0) {
        printf("(Data masih kosong)\n");
    }
    fclose(fp);
}

void ubahMhs(void) {
    char nimDicari[20];
    printf("\n--- Ubah Mahasiswa ---\n");
    printf("Masukkan NIM yang mau diubah: ");
    scanf("%19s", nimDicari);

    FILE *fp = fopen("mahasiswa.dat", "r+b");
    if (fp == NULL) {
        printf("Belum ada data mahasiswa.\n");
        return;
    }

    MHS m;
    int ketemu = 0;
    while (fread(&m, sizeof(MHS), 1, fp) == 1) {
        if (strcmp(m.nim, nimDicari) == 0) {
            printf("Data lama -> ");
            tampilMahasiswa(&m);
            inputMahasiswa(&m);
            fseek(fp, -(long)sizeof(MHS), SEEK_CUR);
            fwrite(&m, sizeof(MHS), 1, fp);
            ketemu = 1;
            break;
        }
    }
    fclose(fp);

    if (ketemu == 1) printf("Data mahasiswa berhasil diubah!\n");
    else printf("NIM %s tidak ditemukan.\n", nimDicari);
}

/* Hapus pakai malloc + free + ftell + rewind */
void hapusMhs(void) {
    char nimDicari[20];
    printf("\n--- Hapus Mahasiswa ---\n");
    printf("Masukkan NIM yang mau dihapus: ");
    scanf("%19s", nimDicari);

    FILE *fp = fopen("mahasiswa.dat", "rb");
    if (fp == NULL) {
        printf("Belum ada data mahasiswa.\n");
        return;
    }

    /* Hitung jumlah data yang ada di file */
    fseek(fp, 0, SEEK_END);
    long ukuranFile = ftell(fp);
    int total = (int)(ukuranFile / (long)sizeof(MHS));
    if (total <= 0) {
        printf("Data mahasiswa masih kosong.\n");
        fclose(fp);
        return;
    }
    rewind(fp);

    /* Alokasi array dinamis sebesar jumlah data */
    MHS *daftar = (MHS *) malloc(total * sizeof(MHS));
    if (daftar == NULL) {
        printf("Gagal mengalokasikan memori!\n");
        fclose(fp);
        return;
    }

    MHS m;
    int jumlah = 0;
    int ketemu = 0;
    while (fread(&m, sizeof(MHS), 1, fp) == 1) {
        if (strcmp(m.nim, nimDicari) == 0) {
            ketemu = 1;
        } else if (jumlah < total) {
            daftar[jumlah] = m;
            jumlah++;
        }
    }
    fclose(fp);

    if (ketemu == 1) {
        fp = fopen("mahasiswa.dat", "wb");
        if (fp == NULL) {
            printf("Gagal menulis ulang file!\n");
        } else {
            if (jumlah > 0) {
                fwrite(daftar, sizeof(MHS), jumlah, fp);
            }
            fclose(fp);
            printf("Data mahasiswa berhasil dihapus!\n");
        }
    } else {
        printf("NIM %s tidak ditemukan.\n", nimDicari);
    }

    free(daftar);
}


//BAGIAN 4: CRUD MATAKULIAH (matakuliah.dat)


void tambahMK(void) {
    MK baru;
    printf("\n--- Tambah Matakuliah ---\n");
    printf("Masukkan Kode MK  : ");
    scanf("%19s", baru.kode_mk);

    if (cekMatkul(baru.kode_mk) == 1) {
        printf("Gagal! Kode MK sudah terdaftar.\n");
        return;
    }

    inputMatkul(&baru);

    FILE *fp = fopen("matakuliah.dat", "ab");
    if (fp == NULL) {
        printf("Gagal membuka file!\n");
        return;
    }
    fwrite(&baru, sizeof(MK), 1, fp);
    fclose(fp);
    printf("Data matakuliah berhasil disimpan!\n");
}

void lihatMK(void) {
    FILE *fp = fopen("matakuliah.dat", "rb");
    if (fp == NULL) {
        printf("\nBelum ada data matakuliah.\n");
        return;
    }

    MK mk;
    int ada = 0;
    printf("\n--- Daftar Matakuliah ---\n");
    while (fread(&mk, sizeof(MK), 1, fp) == 1) {
        tampilMatkul(&mk);
        ada = 1;
    }
    if (ferror(fp)) {
        printf("Terjadi galat saat membaca file.\n");
    } else if (ada == 0) {
        printf("(Data masih kosong)\n");
    }
    fclose(fp);
}

void ubahMK(void) {
    char kodeDicari[20];
    printf("\n--- Ubah Matakuliah ---\n");
    printf("Masukkan Kode MK yang mau diubah: ");
    scanf("%19s", kodeDicari);

    FILE *fp = fopen("matakuliah.dat", "r+b");
    if (fp == NULL) {
        printf("Belum ada data matakuliah.\n");
        return;
    }

    MK mk;
    int ketemu = 0;
    while (fread(&mk, sizeof(MK), 1, fp) == 1) {
        if (strcmp(mk.kode_mk, kodeDicari) == 0) {
            printf("Data lama -> ");
            tampilMatkul(&mk);
            inputMatkul(&mk);
            fseek(fp, -(long)sizeof(MK), SEEK_CUR);
            fwrite(&mk, sizeof(MK), 1, fp);
            ketemu = 1;
            break;
        }
    }
    fclose(fp);

    if (ketemu == 1) printf("Data matakuliah berhasil diubah!\n");
    else printf("Kode MK %s tidak ditemukan.\n", kodeDicari);
}

void hapusMK(void) {
    char kodeDicari[20];
    printf("\n--- Hapus Matakuliah ---\n");
    printf("Masukkan Kode MK yang mau dihapus: ");
    scanf("%19s", kodeDicari);

    FILE *fp = fopen("matakuliah.dat", "rb");
    if (fp == NULL) {
        printf("Belum ada data matakuliah.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long ukuranFile = ftell(fp);
    int total = (int)(ukuranFile / (long)sizeof(MK));
    if (total <= 0) {
        printf("Data matakuliah masih kosong.\n");
        fclose(fp);
        return;
    }
    rewind(fp);

    MK *daftar = (MK *) malloc(total * sizeof(MK));
    if (daftar == NULL) {
        printf("Gagal mengalokasikan memori!\n");
        fclose(fp);
        return;
    }

    MK mk;
    int jumlah = 0;
    int ketemu = 0;
    while (fread(&mk, sizeof(MK), 1, fp) == 1) {
        if (strcmp(mk.kode_mk, kodeDicari) == 0) {
            ketemu = 1;
        } else if (jumlah < total) {
            daftar[jumlah] = mk;
            jumlah++;
        }
    }
    fclose(fp);

    if (ketemu == 1) {
        fp = fopen("matakuliah.dat", "wb");
        if (fp == NULL) {
            printf("Gagal menulis ulang file!\n");
        } else {
            if (jumlah > 0) {
                fwrite(daftar, sizeof(MK), jumlah, fp);
            }
            fclose(fp);
            printf("Data matakuliah berhasil dihapus!\n");
        }
    } else {
        printf("Kode MK %s tidak ditemukan.\n", kodeDicari);
    }

    free(daftar);
}

//BAGIAN 5: CRUD KRS (krs.dat)

void tambahKRS(void) {
    KRS baru;
    printf("\n--- Tambah KRS ---\n");
    printf("Masukkan NIM      : ");
    scanf("%19s", baru.nim);
    printf("Masukkan Kode MK  : ");
    scanf("%19s", baru.kode_mk);

    if (cekMahasiswa(baru.nim) == 0) {
        printf("Gagal! NIM tidak ditemukan.\n");
        return;
    }
    if (cekMatkul(baru.kode_mk) == 0) {
        printf("Gagal! Kode MK tidak ditemukan.\n");
        return;
    }
    if (cekKRS(baru.nim, baru.kode_mk) == 1) {
        printf("Gagal! KRS sudah ada.\n");
        return;
    }

    FILE *fp = fopen("krs.dat", "ab");
    if (fp == NULL) {
        printf("Gagal membuka file!\n");
        return;
    }
    fwrite(&baru, sizeof(KRS), 1, fp);
    fclose(fp);
    printf("Data KRS berhasil disimpan!\n");
}

void lihatKRS(void) {
    FILE *fp = fopen("krs.dat", "rb");
    if (fp == NULL) {
        printf("\nBelum ada data KRS.\n");
        return;
    }

    KRS k;
    int ada = 0;
    printf("\n--- Daftar KRS ---\n");
    while (fread(&k, sizeof(KRS), 1, fp) == 1) {
        printf("NIM: %s (", k.nim);
        cetakNamaMahasiswa(k.nim);
        printf(") | MK: %s (", k.kode_mk);
        cetakInfoMatkul(k.kode_mk);
        printf(")\n");
        ada = 1;
    }
    if (ferror(fp)) {
        printf("Terjadi galat saat membaca file.\n");
    } else if (ada == 0) {
        printf("(Data masih kosong)\n");
    }
    fclose(fp);
}

void ubahKRS(void) {
    char nimDicari[20], kodeLama[20], kodeBaru[20];
    printf("\n--- Ubah KRS (Ganti Matakuliah) ---\n");
    printf("Masukkan NIM          : ");
    scanf("%19s", nimDicari);
    printf("Masukkan Kode MK lama : ");
    scanf("%19s", kodeLama);

    if (cekKRS(nimDicari, kodeLama) == 0) {
        printf("Data KRS tidak ditemukan.\n");
        return;
    }

    printf("Masukkan Kode MK baru : ");
    scanf("%19s", kodeBaru);

    if (cekMatkul(kodeBaru) == 0) {
        printf("Gagal! Kode MK baru tidak ditemukan.\n");
        return;
    }
    if (cekKRS(nimDicari, kodeBaru) == 1) {
        printf("Gagal! Matakuliah itu sudah diambil.\n");
        return;
    }

    FILE *fp = fopen("krs.dat", "r+b");
    if (fp == NULL) return;

    KRS k;
    while (fread(&k, sizeof(KRS), 1, fp) == 1) {
        if (strcmp(k.nim, nimDicari) == 0 && strcmp(k.kode_mk, kodeLama) == 0) {
            strcpy(k.kode_mk, kodeBaru);
            fseek(fp, -(long)sizeof(KRS), SEEK_CUR);
            fwrite(&k, sizeof(KRS), 1, fp);
            break;
        }
    }
    fclose(fp);
    printf("Data KRS berhasil diubah!\n");
}

void hapusKRS(void) {
    char nimDicari[20], kodeDicari[20];
    printf("\n--- Hapus KRS ---\n");
    printf("Masukkan NIM      : ");
    scanf("%19s", nimDicari);
    printf("Masukkan Kode MK  : ");
    scanf("%19s", kodeDicari);

    FILE *fp = fopen("krs.dat", "rb");
    if (fp == NULL) {
        printf("Belum ada data KRS.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long ukuranFile = ftell(fp);
    int total = (int)(ukuranFile / (long)sizeof(KRS));
    if (total <= 0) {
        printf("Data KRS masih kosong.\n");
        fclose(fp);
        return;
    }
    rewind(fp);

    KRS *daftar = (KRS *) malloc(total * sizeof(KRS));
    if (daftar == NULL) {
        printf("Gagal mengalokasikan memori!\n");
        fclose(fp);
        return;
    }

    KRS k;
    int jumlah = 0;
    int ketemu = 0;
    while (fread(&k, sizeof(KRS), 1, fp) == 1) {
        if (strcmp(k.nim, nimDicari) == 0 && strcmp(k.kode_mk, kodeDicari) == 0) {
            ketemu = 1;
        } else if (jumlah < total) {
            daftar[jumlah] = k;
            jumlah++;
        }
    }
    fclose(fp);

    if (ketemu == 1) {
        fp = fopen("krs.dat", "wb");
        if (fp == NULL) {
            printf("Gagal menulis ulang file!\n");
        } else {
            if (jumlah > 0) {
                fwrite(daftar, sizeof(KRS), jumlah, fp);
            }
            fclose(fp);
            printf("Data KRS berhasil dihapus!\n");
        }
    } else {
        printf("Data KRS tidak ditemukan.\n");
    }

    free(daftar);
}

//BAGIAN 6: SUB-MENU & MENU UTAMA 

void subMenu(int jenis) {
    int pilihan;
    do {
        switch (jenis) {
            case 1: printf("\n=== MENU MAHASISWA ===\n"); break;
            case 2: printf("\n=== MENU MATAKULIAH ===\n"); break;
            case 3: printf("\n=== MENU KRS ===\n"); break;
        }
        printf("1. Tambah\n");
        printf("2. Lihat\n");
        printf("3. Ubah\n");
        printf("4. Hapus\n");
        printf("0. Kembali\n");
        printf("Pilih: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                if (jenis == 1) tambahMhs();
                else if (jenis == 2) tambahMK();
                else tambahKRS();
                break;
            case 2:
                if (jenis == 1) lihatMhs();
                else if (jenis == 2) lihatMK();
                else lihatKRS();
                break;
            case 3:
                if (jenis == 1) ubahMhs();
                else if (jenis == 2) ubahMK();
                else ubahKRS();
                break;
            case 4:
                if (jenis == 1) hapusMhs();
                else if (jenis == 2) hapusMK();
                else hapusKRS();
                break;
            case 0:
                break;
            default:
                printf("Pilihan tidak ada!\n");
                break;
        }
    } while (pilihan != 0);
}

int main(int argc, char *argv[]) {
    if (argc >= 2) {
        if (strcmp(argv[1], "mhs") == 0) lihatMhs();
        else if (strcmp(argv[1], "mk") == 0) lihatMK();
        else if (strcmp(argv[1], "krs") == 0) lihatKRS();
        else printf("Cara pakai: %s [mhs | mk | krs]\n", argv[0]);
        return 0;
    }

    int pilihan;
    do {
        printf("\n=== MENU UTAMA ===\n");
        printf("1. Mahasiswa\n");
        printf("2. Matakuliah\n");
        printf("3. KRS\n");
        printf("0. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
            case 2:
            case 3:
                subMenu(pilihan);
                break;
            case 0:
                printf("Keluar dari program. Terima kasih!\n");
                break;
            default:
                printf("Pilihan tidak ada!\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}