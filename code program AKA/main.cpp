
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
#include <chrono>
#include <iomanip>

using namespace std;

// ==========================================
// 1. MEMBACA FILE CSV
// ==========================================

bool readCSVRecord(istream& file, vector<string>& fields) {

    fields.clear();

    string field;
    bool insideQuotes = false;
    bool started = false;
    char c;

    while (file.get(c)) {

        started = true;

        if (c == '"') {

            if (insideQuotes && file.peek() == '"') {
                file.get(c);
                field += '"';
            }
            else {
                insideQuotes = !insideQuotes;
            }
        }

        else if (c == ',' && !insideQuotes) {

            fields.push_back(field);
            field.clear();
        }

        else if ((c == '\n' || c == '\r') && !insideQuotes) {

            if (c == '\r' && file.peek() == '\n') {
                file.get(c);
            }

            fields.push_back(field);
            return true;
        }

        else {
            field += c;
        }
    }

    if (!started) {
        return false;
    }

    fields.push_back(field);
    return true;
}

// ==========================================
// 2. NORMALISASI HURUF
// ==========================================

string toLowerCase(string text) {

    for (char& c : text) {

        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    return text;
}

// ==========================================
// 3. ALGORITMA NAIVE STRING MATCHING
//    ITERATIF
// ==========================================

bool naiveStringMatchingIterative(
    const string& text,
    const string& pattern
) {

    int n = text.length();
    int m = pattern.length();

    if (m == 0 || m > n) {
        return false;
    }

    for (int i = 0; i <= n - m; i++) {

        int j = 0;

        while (
            j < m &&
            tolower(static_cast<unsigned char>(text[i + j])) ==
            tolower(static_cast<unsigned char>(pattern[j]))
        ) {

            j++;
        }

        if (j == m) {

            return true;
        }
    }

    return false;
}


// ==========================================
// ALGORITMA NAIVE STRING MATCHING REKURSIF
// ==========================================

// Memeriksa karakter pola secara rekursif
bool matchRecursive(
    const string& text,
    const string& pattern,
    int start,
    int j
) {

    // Base case: seluruh karakter cocok
    if (j == (int)pattern.length()) {
        return true;
    }

    // Karakter tidak cocok
    if (
        tolower(static_cast<unsigned char>(text[start + j])) !=
        tolower(static_cast<unsigned char>(pattern[j]))
    ) {
        return false;
    }

    // Memeriksa karakter selanjutnya
    return matchRecursive(text, pattern, start, j + 1);
}


// Memeriksa setiap posisi pencarian secara rekursif
bool searchRecursive(
    const string& text,
    const string& pattern,
    int start
) {

    int n = text.length();
    int m = pattern.length();

    // Base case: posisi pencarian habis
    if (start > n - m) {
        return false;
    }

    // Memeriksa pola pada posisi sekarang
    if (matchRecursive(text, pattern, start, 0)) {
        return true;
    }

    // Melanjutkan ke posisi berikutnya
    return searchRecursive(text, pattern, start + 1);
}


// Fungsi utama rekursif
bool naiveStringMatchingRecursive(
    const string& text,
    const string& pattern
) {

    if (pattern.empty() || pattern.length() > text.length()) {
        return false;
    }

    return searchRecursive(text, pattern, 0);
}


// ==========================================
// 4. MENGHITUNG FREKUENSI BRAND
// ==========================================

int countBrandIterative(
    const vector<string>& titles,
    const string& brand
) {

    int frequency = 0;

    for (const string& title : titles) {

        if (naiveStringMatchingIterative(title, brand)) {

            frequency++;
        }
    }

    return frequency;
}


int countBrandRecursive(
    const vector<string>& titles,
    const string& brand
) {

    int frequency = 0;

    for (const string& title : titles) {

        if (naiveStringMatchingRecursive(title, brand)) {
            frequency++;
        }
    }

    return frequency;
}


// ==========================================
// 7. PENGUJIAN BERBAGAI UKURAN DATASET
// ==========================================

void runBenchmark(
    const vector<string>& titles,
    const string& brand
) {

    vector<int> sizes = {
        100, 500, 1000, 5000,
        10000, 50000, 100000,
        500000, 1000000
    };

    ofstream output("hasil_benchmark.csv");

    if (!output.is_open()) {
        cout << "Gagal membuat file benchmark!\n";
        return;
    }

    // Header file CSV
    output << "Jumlah_Data,"
           << "Frekuensi_Iteratif,"
           << "Frekuensi_Rekursif,"
           << "Waktu_Iteratif_ms,"
           << "Waktu_Rekursif_ms\n";

    const int repetitions = 3;

    cout << "\n===============================================\n";
    cout << "             HASIL BENCHMARK\n";
    cout << "===============================================\n";

    cout << left
         << setw(12) << "Data"
         << setw(15) << "Iteratif"
         << setw(15) << "Rekursif"
         << setw(15) << "Iteratif ms"
         << setw(15) << "Rekursif ms"
         << endl;

    for (int size : sizes) {

        if (size > (int)titles.size()) {
            continue;
        }

        // Mengambil sejumlah judul produk
        vector<string> sample(
            titles.begin(),
            titles.begin() + size
        );

        double totalIterative = 0;
        double totalRecursive = 0;

        int countIterative = 0;
        int countRecursive = 0;

        // Pengulangan pengujian
        for (int r = 0; r < repetitions; r++) {

            auto start1 = chrono::steady_clock::now();

            countIterative =
                countBrandIterative(sample, brand);

            auto finish1 = chrono::steady_clock::now();

            totalIterative +=
                chrono::duration<double, milli>(
                    finish1 - start1
                ).count();

            auto start2 = chrono::steady_clock::now();

            countRecursive =
                countBrandRecursive(sample, brand);

            auto finish2 = chrono::steady_clock::now();

            totalRecursive +=
                chrono::duration<double, milli>(
                    finish2 - start2
                ).count();
        }

        double avgIterative =
            totalIterative / repetitions;

        double avgRecursive =
            totalRecursive / repetitions;

        // Validasi hasil
        if (countIterative != countRecursive) {

            cout << "Hasil kedua algoritma berbeda!\n";

            output.close();
            return;
        }

        // Menampilkan hasil
        cout << fixed << setprecision(4)
             << left
             << setw(12) << size
             << setw(15) << countIterative
             << setw(15) << countRecursive
             << setw(15) << avgIterative
             << setw(15) << avgRecursive
             << endl;

        // Menyimpan hasil ke CSV
        output << size << ","
               << countIterative << ","
               << countRecursive << ","
               << avgIterative << ","
               << avgRecursive << "\n";
    }

    output.close();

    cout << "\nBenchmark selesai!\n";
    cout << "File tersimpan: hasil_benchmark.csv\n";
}



// ==========================================
// 5. PROGRAM UTAMA
// ==========================================

int main() {

    string filename = "dataset/amazon_products.csv";

    ifstream file(filename);

    if (!file.is_open()) {

        cout << "Dataset gagal dibuka!" << endl;
        return 1;
    }

    vector<string> header;

    if (!readCSVRecord(file, header)) {

        cout << "Header dataset tidak ditemukan!" << endl;
        return 1;
    }

    // Mencari posisi kolom title
    int titleIndex = -1;

    for (int i = 0; i < (int)header.size(); i++) {

        string name = toLowerCase(header[i]);

        if (name == "title") {
            titleIndex = i;
            break;
        }
    }

    if (titleIndex == -1) {

        cout << "Kolom title tidak ditemukan!" << endl;
        return 1;
    }

    // Membaca seluruh judul produk
    vector<string> titles;
    vector<string> row;

    while (readCSVRecord(file, row)) {

        if (titleIndex < (int)row.size()) {

            if (!row[titleIndex].empty()) {

                titles.push_back(row[titleIndex]);
            }
        }
    }

    file.close();

    cout << "====================================\n";
    cout << "    AMAZON BRAND FREQUENCY ANALYZER\n";
    cout << "====================================\n";

    cout << "\nJumlah judul produk: "
         << titles.size() << endl;

    // Input brand
    string brand;

    cout << "\nMasukkan nama brand: ";
    getline(cin, brand);

    if (brand.empty()) {

        cout << "Nama brand tidak boleh kosong!\n";
        return 1;
    }

   
// ==========================================
// PENGUJIAN ALGORITMA ITERATIF
// ==========================================

auto startIterative = chrono::steady_clock::now();

int resultIterative =
    countBrandIterative(titles, brand);

auto finishIterative = chrono::steady_clock::now();

double timeIterative =
    chrono::duration<double, milli>(
        finishIterative - startIterative
    ).count();


// ==========================================
// PENGUJIAN ALGORITMA REKURSIF
// ==========================================

auto startRecursive = chrono::steady_clock::now();

int resultRecursive =
    countBrandRecursive(titles, brand);

auto finishRecursive = chrono::steady_clock::now();

double timeRecursive =
    chrono::duration<double, milli>(
        finishRecursive - startRecursive
    ).count();


// ==========================================
// MENAMPILKAN HASIL PERBANDINGAN
// ==========================================

cout << "\n========== HASIL PERBANDINGAN ==========\n";

cout << "Brand dicari       : " << brand << endl;

cout << "Jumlah produk      : " << titles.size() << endl;

cout << "\nALGORITMA ITERATIF\n";
cout << "Frekuensi          : " << resultIterative << endl;
cout << "Running time       : " << timeIterative << " ms\n";

cout << "\nALGORITMA REKURSIF\n";
cout << "Frekuensi          : " << resultRecursive << endl;
cout << "Running time       : " << timeRecursive << " ms\n";

cout << "\n========================================\n";

if (resultIterative == resultRecursive) {
    cout << "VALIDASI: Kedua algoritma menghasilkan hasil yang sama.\n";
}
else {
    cout << "PERINGATAN: Hasil kedua algoritma berbeda!\n";
}

cout << "\nMenjalankan pengujian berbagai ukuran dataset...\n";

runBenchmark(titles, brand);

return 0;
}