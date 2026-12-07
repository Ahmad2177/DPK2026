#ifndef STRUCT_H
#define STRUCT_H

struct Matakuliah {
    char kode_mk[20];
    char nama_mk[50];
    int sks;
};

struct Mahasiswa {
    char nim[20];
    char nama[50];
    char prodi[50];
    int angkatan;
};

struct Kartu_rencana_studi {
    char nim[20];
    char kode_mk[20];
};

typedef struct Matakuliah MK;
typedef struct Mahasiswa MHS;
typedef struct Kartu_rencana_studi KRS;

void inputMahasiswa(MHS *m);
void tampilMahasiswa(MHS *m);
void inputMatkul(MK *mk);
void tampilMatkul(MK *mk);

int cekMahasiswa(char nimDicari[]);
int cekMatkul(char kodeDicari[]);
int cekKRS(char nimDicari[], char kodeDicari[]);
void cetakNamaMahasiswa(char nimDicari[]);
void cetakInfoMatkul(char kodeDicari[]);

void tambahMhs(void);
void lihatMhs(void);
void ubahMhs(void);
void hapusMhs(void);

void tambahMK(void);
void lihatMK(void);
void ubahMK(void);
void hapusMK(void);

void tambahKRS(void);
void lihatKRS(void);
void ubahKRS(void);
void hapusKRS(void);

void subMenu(int jenis);

#endif