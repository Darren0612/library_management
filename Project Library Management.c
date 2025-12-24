/*
 * ======================================================================================
 * JUDUL PROJECT : Sistem Manajemen Perpustakaan Sederhana (Versi Pointer + Denda)
 * ======================================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ======================================================
   1. STRUCT DITAMBAHKAN FIELD: dueDays & daysBorrowed
   ====================================================== */
typedef struct {
    int id;
    char title[100];
    char author[100];
    int stock;
    int borrowed;

    // Tambahan fitur denda
    int dueDays;        // Batas waktu peminjaman
    int daysBorrowed;   // Lama waktu peminjaman terakhir
} Book;

/* ======================= */
#define MAX_BOOKS 100
Book library[MAX_BOOKS];
int bookCount = 0;
/* ======================= */

// Prototype
void clearBuffer();
void addBook();
void addBookPointer(Book *b);
void displayBooks();
void searchBook();
void sortBooks();
void borrowBook();
void returnBook();

/* ================================
   PROGRAM UTAMA
================================ */
int main() {
    int choice;

    do {
        printf("\n=== SISTEM PERPUSTAKAAN (Pointer + Denda) ===\n");
        printf("1. Tambah Buku\n");
        printf("2. Tampilkan Semua Buku\n");
        printf("3. Cari Buku (Judul)\n");
        printf("4. Urutkan Buku (A-Z)\n");
        printf("5. Pinjam Buku\n");
        printf("6. Kembalikan Buku\n");
        printf("7. Keluar\n");
        printf("Pilihan: ");

        if (scanf("%d", &choice) != 1) {
            printf("Input tidak valid!\n");
            clearBuffer();
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: sortBooks(); break;
            case 5: borrowBook(); break;
            case 6: returnBook(); break;
            case 7: printf("Program selesai.\n"); break;
            default: printf("Pilihan salah!\n");
        }

    } while (choice != 7);

    return 0;
}

/* ===============================
   Fungsi Membersihkan Buffer
================================ */
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* =================================================
   MENAMBAH BUKU — Memanggil fungsi pointer
================================================ */
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Kapasitas penuh!\n");
        return;
    }

    Book newBook;
    addBookPointer(&newBook);   // <-- pemakaian pointer nyata

    library[bookCount] = newBook;
    bookCount++;

    printf(">> Buku berhasil ditambahkan dengan ID: %d\n", newBook.id);
}

/* =================================================
   Fungsi input menggunakan POINTER
================================================ */
void addBookPointer(Book *b) {
    b->id = bookCount + 1;
    b->borrowed = 0;
    b->daysBorrowed = 0;

    printf("Masukkan Judul: ");
    scanf("%[^\n]", b->title);
    clearBuffer();

    printf("Masukkan Penulis: ");
    scanf("%[^\n]", b->author);
    clearBuffer();

    printf("Masukkan Stok: ");
    scanf("%d", &b->stock);
    clearBuffer();

    printf("Masukkan Batas Hari Peminjaman (misal 7): ");
    scanf("%d", &b->dueDays);
    clearBuffer();
}

/* =================================================
   TAMPILKAN BUKU
================================================ */
void displayBooks() {
    if (bookCount == 0) {
        printf(">> Data kosong.\n");
        return;
    }

    printf("\n%-4s %-30s %-20s %-8s %-10s %-10s\n",
           "ID", "Judul", "Penulis", "Stok", "Dipinjam", "JatuhTempo");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < bookCount; i++) {
        printf("%-4d %-30s %-20s %-8d %-10d %-10d\n",
               library[i].id, library[i].title, library[i].author,
               library[i].stock, library[i].borrowed, library[i].dueDays);
    }
}

/* =================================================
   SEARCH (Linear Search)
================================================ */
void searchBook() {
    if (bookCount == 0) {
        printf(">> Data kosong.\n");
        return;
    }

    char keyword[100];
    int found = 0;

    printf("Masukkan kata kunci: ");
    scanf("%[^\n]", keyword);
    clearBuffer();

    for (int i = 0; i < bookCount; i++) {
        if (strstr(library[i].title, keyword)) {
            printf("- Ditemukan: ID %d | %s | %s\n",
                   library[i].id, library[i].title, library[i].author);
            found = 1;
        }
    }

    if (!found) printf(">> Tidak ditemukan.\n");
}

/* =================================================
   SORT (Bubble Sort)
================================================ */
void sortBooks() {
    Book temp;

    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if (strcmp(library[j].title, library[j+1].title) > 0) {
                temp = library[j];
                library[j] = library[j+1];
                library[j+1] = temp;
            }
        }
    }

    printf(">> Buku telah diurutkan.\n");
}

/* =================================================
   PINJAM BUKU (Dengan Pointer)
================================================ */
void borrowBook() {
    if (bookCount == 0) return;

    int id;
    printf("Masukkan ID buku: ");
    scanf("%d", &id);
    clearBuffer();

    for (int i = 0; i < bookCount; i++) {
        Book *ptr = &library[i];     // <-- pointer ke struct

        if (ptr->id == id) {
            if (ptr->stock > 0) {
                ptr->stock--;
                ptr->borrowed++;

                printf("Berapa hari Anda ingin meminjam? ");
                scanf("%d", &ptr->daysBorrowed);
                clearBuffer();

                printf(">> Buku '%s' berhasil dipinjam.\n", ptr->title);
            } else {
                printf(">> Stok habis.\n");
            }
            return;
        }
    }

    printf(">> ID tidak ditemukan.\n");
}

/* =================================================
   KEMBALIKAN BUKU + HITUNG DENDA
================================================ */
void returnBook() {
    if (bookCount == 0) return;

    int id;
    printf("Masukkan ID buku yang dikembalikan: ");
    scanf("%d", &id);
    clearBuffer();

    for (int i = 0; i < bookCount; i++) {
        Book *ptr = &library[i];

        if (ptr->id == id) {
            if (ptr->borrowed == 0) {
                printf(">> Buku ini tidak sedang dipinjam.\n");
                return;
            }

            int actualDays;
            printf("Berapa hari buku dipinjam? ");
            scanf("%d", &actualDays);
            clearBuffer();

            int late = actualDays - ptr->dueDays;
            if (late > 0) {
                int fine = late * 50000;
                printf(">> TERLAMBAT %d hari! Denda: Rp %d\n", late, fine);
            } else {
                printf(">> Tidak ada denda.\n");
            }

            ptr->stock++;
            ptr->borrowed--;

            printf(">> Buku '%s' berhasil dikembalikan.\n", ptr->title);
            return;
        }
    }

    printf(">> ID tidak ditemukan.\n");
}