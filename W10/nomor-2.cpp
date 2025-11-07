#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// Mendefinisikan ukuran kelas
const int CLASS_SIZE = 3; // Menggunakan 3 untuk demo agar tidak terlalu banyak input, bisa diubah ke 20

// Definisi struct studentType
struct studentType {
    string studentFName;
    string studentLName;
    int testScore;
    char grade;
};

// Fungsi untuk membaca data siswa ke dalam array
void readStudentsData(studentType students[], int size) {
    cout << "Memasukkan Data Siswa\n";
    for (int i = 0; i < size; ++i) {
        cout << "\nSiswa #" << (i + 1) << ":\n";
        cout << "  Nama Depan: ";
        cin >> students[i].studentFName;
        cout << "  Nama Belakang: ";
        cin >> students[i].studentLName;

        // Loop untuk input nilai tes dengan validasi robust
        while (true) {
            cout << "  Nilai Tes (0-100): ";
            cin >> students[i].testScore;

            // Memeriksa apakah input gagal (misal: dimasukkan karakter non-angka)
            if (cin.fail()) {
                cout << "Input tidak valid. Harap masukkan angka.\n";
                cin.clear(); // Hapus status error pada cin
                // Buang input yang salah dari buffer
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            // Memeriksa apakah nilai berada dalam rentang yang valid
            else if (students[i].testScore < 0 || students[i].testScore > 100) {
                cout << "Nilai tes harus antara 0 dan 100. Masukkan kembali.\n";
            }
            else {
                // Input valid, keluar dari loop
                break;
            }
        }
    }
}

// Fungsi untuk menetapkan nilai huruf yang relevan kepada setiap siswa
void assignGrades(studentType students[], int size) {
    for (int i = 0; i < size; ++i) {
        if (students[i].testScore >= 90) {
            students[i].grade = 'A';
        } else if (students[i].testScore >= 80) {
            students[i].grade = 'B';
        } else if (students[i].testScore >= 70) {
            students[i].grade = 'C';
        } else if (students[i].testScore >= 60) {
            students[i].grade = 'D';
        } else {
            students[i].grade = 'F';
        }
    }
}

// Fungsi untuk menemukan nilai tes tertinggi
int findHighestScore(const studentType students[], int size) {
    if (size == 0) {
        return -1; // Atau lemparkan exception jika array kosong
    }

    int highest = students[0].testScore;
    for (int i = 1; i < size; ++i) {
        if (students[i].testScore > highest) {
            highest = students[i].testScore;
        }
    }
    return highest;
}

// Fungsi untuk mencetak nama-nama siswa yang memiliki nilai tes tertinggi
void printStudentsWithHighestScore(const studentType students[], int size, int highestScore) {
    cout << "\n--- Siswa dengan Nilai Tes Tertinggi (" << highestScore << ") ---\n";
    for (int i = 0; i < size; ++i) {
        if (students[i].testScore == highestScore) {
            cout << students[i].studentFName << " " << students[i].studentLName << endl;
        }
    }
}

// Fungsi main
int main() {
    studentType classList[CLASS_SIZE]; // Array untuk menyimpan data siswa

    readStudentsData(classList, CLASS_SIZE);
    assignGrades(classList, CLASS_SIZE);
    int highestScore = findHighestScore(classList, CLASS_SIZE);
    printStudentsWithHighestScore(classList, CLASS_SIZE, highestScore);

    // Tampilkan semua data siswa dengan format yang diminta (Last Name, First Name)
    cout << "\nDaftar Lengkap Siswa\n";
    cout << left << setw(20) << "Nama"
              << setw(10) << "Nilai Tes"
              << setw(5) << "Nilai" << endl;
    cout << setfill('-') << setw(35) << "" << setfill(' ') << endl;

    for (int i = 0; i < CLASS_SIZE; ++i) {
        cout << left << setw(20) << (classList[i].studentFName + " " + classList[i].studentLName)
                  << setw(10) << classList[i].testScore
                  << setw(5) << classList[i].grade << endl;
    }
    return 0;
}