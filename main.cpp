#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <locale>
#include <limits>

using namespace std;

// ==========================================
// 1. MEMBACA FILE CSV
// ==========================================

// Membaca satu record CSV, termasuk field yang memakai tanda kutip
// dan koma di dalam tanda kutip.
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
            } else {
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

string trim(string text) {
    size_t first = text.find_first_not_of(" \t\n\r");

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\n\r");
    return text.substr(first, last - first + 1);
}

// ==========================================
// 3. NAIVE STRING MATCHING ITERATIF
// ==========================================

bool naiveStringMatchingIterative(
    const string& text,
    const string& pattern
) {
    const size_t n = text.length();
    const size_t m = pattern.length();

    if (m == 0 || m > n) {
        return false;
    }

    for (size_t i = 0; i <= n - m; i++) {
        size_t j = 0;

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
// 4. NAIVE STRING MATCHING REKURSIF
// ==========================================

// Memeriksa karakter pola pada satu posisi secara rekursif.
bool matchRecursive(
    const string& text,
    const string& pattern,
    size_t start,
    size_t j
) {
    // Base case: seluruh karakter pola cocok.
    if (j == pattern.length()) {
        return true;
    }

    // Pengaman indeks.
    if (start + j >= text.length()) {
        return false;
    }

    // Jika karakter tidak cocok, hentikan pemeriksaan posisi ini.
    if (
        tolower(static_cast<unsigned char>(text[start + j])) !=
        tolower(static_cast<unsigned char>(pattern[j]))
    ) {
        return false;
    }

    // Periksa karakter pola berikutnya.
    return matchRecursive(text, pattern, start, j + 1);
}

// Memeriksa posisi pencarian berikutnya secara rekursif.
bool searchRecursive(
    const string& text,
    const string& pattern,
    size_t start
) {
    const size_t n = text.length();
    const size_t m = pattern.length();

    // Base case: tidak ada posisi yang tersisa.
    if (start > n - m) {
        return false;
    }

    // Periksa pola pada posisi saat ini.
    if (matchRecursive(text, pattern, start, 0)) {
        return true;
    }

    // Lanjutkan ke posisi berikutnya.
    return searchRecursive(text, pattern, start + 1);
}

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
// 5. MENGHITUNG FREKUENSI BRAND
// ==========================================

// Definisi frekuensi:
// satu judul produk dihitung satu kali jika mengandung
// setidaknya satu kemunculan substring brand.

size_t countBrandIterative(
    const vector<string>& titles,
    const string& brand
) {
    size_t frequency = 0;

    for (const string& title : titles) {
        if (naiveStringMatchingIterative(title, brand)) {
            frequency++;
        }
    }

    return frequency;
}

size_t countBrandRecursive(
    const vector<string>& titles,
    const string& brand
) {
    size_t frequency = 0;

    for (const string& title : titles) {
        if (naiveStringMatchingRecursive(title, brand)) {
            frequency++;
        }
    }

    return frequency;
}

// ==========================================
// 6. UTILITAS PENGUKURAN WAKTU
// ==========================================

double measureIterative(
    const vector<string>& titles,
    const string& brand,
    size_t& result
) {
    auto start = chrono::steady_clock::now();

    result = countBrandIterative(titles, brand);

    auto finish = chrono::steady_clock::now();

    return chrono::duration<double, milli>(finish - start).count();
}

double measureRecursive(
    const vector<string>& titles,
    const string& brand,
    size_t& result
) {
    auto start = chrono::steady_clock::now();

    result = countBrandRecursive(titles, brand);

    auto finish = chrono::steady_clock::now();

    return chrono::duration<double, milli>(finish - start).count();
}

// ==========================================
// 7. BENCHMARK BERBAGAI UKURAN DATASET
// ==========================================

void runBenchmark(
    const vector<string>& titles,
    const string& brand
) {
    const vector<size_t> sizes = {
        100, 500, 1000, 5000,
        10000, 50000, 100000,
        500000, 1000000
    };

    const int repetitions = 7;

    ofstream output("hasil_benchmark.csv");

    if (!output.is_open()) {
        cout << "\nGagal membuat file hasil_benchmark.csv!\n";
        return;
    }

    // Memastikan pemisah desimal pada CSV menggunakan titik.
    output.imbue(locale::classic());

    output << "Jumlah_Data,"
           << "Frekuensi_Iteratif,"
           << "Frekuensi_Rekursif,"
           << "Waktu_Iteratif_ms,"
           << "Waktu_Rekursif_ms\n";

    cout << "\n===============================================================\n";
    cout << "                 HASIL BENCHMARK FINAL\n";
    cout << "===============================================================\n";
    cout << "Pengulangan setiap ukuran data: " << repetitions << " kali\n\n";

    cout << left
         << setw(14) << "Jumlah Data"
         << setw(16) << "Iteratif"
         << setw(16) << "Rekursif"
         << setw(18) << "Iteratif (ms)"
         << setw(18) << "Rekursif (ms)"
         << '\n';

    cout << string(82, '-') << '\n';

    for (size_t dataSize : sizes) {
        if (dataSize > titles.size()) {
            continue;
        }

        // Menggunakan bagian awal dataset yang sama untuk kedua algoritma.
        vector<string> sample(
            titles.begin(),
            titles.begin() + dataSize
        );

        // Warm-up: hasilnya tidak dimasukkan ke pengukuran.
        countBrandIterative(sample, brand);
        countBrandRecursive(sample, brand);

        vector<double> iterativeTimes;
        vector<double> recursiveTimes;

        iterativeTimes.reserve(repetitions);
        recursiveTimes.reserve(repetitions);

        size_t countIterative = 0;
        size_t countRecursive = 0;

        for (int r = 0; r < repetitions; r++) {
            double timeIterative = 0.0;
            double timeRecursive = 0.0;

            // Urutan pengujian dibuat bergantian untuk mengurangi
            // bias akibat algoritma yang selalu dijalankan pertama.
            if (r % 2 == 0) {
                timeIterative = measureIterative(
                    sample, brand, countIterative
                );

                timeRecursive = measureRecursive(
                    sample, brand, countRecursive
                );
            }
            else {
                timeRecursive = measureRecursive(
                    sample, brand, countRecursive
                );

                timeIterative = measureIterative(
                    sample, brand, countIterative
                );
            }

            iterativeTimes.push_back(timeIterative);
            recursiveTimes.push_back(timeRecursive);
        }

        // Validasi frekuensi kedua algoritma.
        if (countIterative != countRecursive) {
            cout << "\nVALIDASI GAGAL pada ukuran "
                 << dataSize << " data.\n";

            output.close();
            return;
        }

        double totalIterative = 0.0;
        double totalRecursive = 0.0;

        for (double value : iterativeTimes) {
            totalIterative += value;
        }

        for (double value : recursiveTimes) {
            totalRecursive += value;
        }

        double averageIterative = totalIterative / repetitions;
        double averageRecursive = totalRecursive / repetitions;

        cout << fixed << setprecision(6)
             << left
             << setw(14) << dataSize
             << setw(16) << countIterative
             << setw(16) << countRecursive
             << setw(18) << averageIterative
             << setw(18) << averageRecursive
             << '\n';

        // Format kolom CSV dipertahankan agar mudah dibuka di Excel.
        output << dataSize << ","
               << countIterative << ","
               << countRecursive << ","
               << setprecision(10) << averageIterative << ","
               << setprecision(10) << averageRecursive << "\n";
    }

    output.close();

    cout << string(82, '-') << '\n';
    cout << "VALIDASI: Frekuensi kedua algoritma sama pada seluruh pengujian.\n";
    cout << "Benchmark selesai.\n";
    cout << "File hasil tersimpan: hasil_benchmark.csv\n";
}

// ==========================================
// 8. PROGRAM UTAMA
// ==========================================

int main() {
    const string filename = "dataset/amazon_products.csv";

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Dataset gagal dibuka!\n";
        cout << "Pastikan file berada di folder dataset.\n";
        return 1;
    }

    vector<string> header;

    if (!readCSVRecord(file, header)) {
        cout << "Header dataset tidak ditemukan!\n";
        return 1;
    }

    // Mencari posisi kolom title.
    int titleIndex = -1;

    for (size_t i = 0; i < header.size(); i++) {
        string name = toLowerCase(trim(header[i]));

        // Menghapus BOM UTF-8 jika terdapat pada awal header.
        if (i == 0 && name.size() >= 3 &&
            static_cast<unsigned char>(name[0]) == 0xEF &&
            static_cast<unsigned char>(name[1]) == 0xBB &&
            static_cast<unsigned char>(name[2]) == 0xBF) {
            name = name.substr(3);
        }

        if (name == "title") {
            titleIndex = static_cast<int>(i);
            break;
        }
    }

    if (titleIndex == -1) {
        cout << "Kolom title tidak ditemukan!\n";
        return 1;
    }

    // Membaca seluruh judul produk.
    vector<string> titles;
    vector<string> row;

    while (readCSVRecord(file, row)) {
        if (titleIndex < static_cast<int>(row.size())) {
            if (!row[titleIndex].empty()) {
                titles.push_back(row[titleIndex]);
            }
        }
    }

    file.close();

    cout << "============================================\n";
    cout << "       AMAZON BRAND FREQUENCY ANALYZER\n";
    cout << "============================================\n";

    cout << "\nJumlah judul produk: " << titles.size() << '\n';

    string brand;

    cout << "\nMasukkan nama brand: ";
    getline(cin, brand);

    brand = trim(brand);

    if (brand.empty()) {
        cout << "Nama brand tidak boleh kosong!\n";
        return 1;
    }

    // Pengujian awal pada seluruh dataset.
    size_t resultIterative = 0;
    size_t resultRecursive = 0;

    double timeIterative = measureIterative(
        titles, brand, resultIterative
    );

    double timeRecursive = measureRecursive(
        titles, brand, resultRecursive
    );

    cout << "\n========== HASIL PERBANDINGAN ==========\n";
    cout << "Brand dicari       : " << brand << '\n';
    cout << "Jumlah judul       : " << titles.size() << '\n';

    cout << "\nALGORITMA ITERATIF\n";
    cout << "Frekuensi          : " << resultIterative << '\n';
    cout << fixed << setprecision(6);
    cout << "Running time       : " << timeIterative << " ms\n";

    cout << "\nALGORITMA REKURSIF\n";
    cout << "Frekuensi          : " << resultRecursive << '\n';
    cout << "Running time       : " << timeRecursive << " ms\n";

    cout << "\n========================================\n";

    if (resultIterative == resultRecursive) {
        cout << "VALIDASI: Kedua algoritma menghasilkan frekuensi yang sama.\n";
    }
    else {
        cout << "PERINGATAN: Hasil kedua algoritma berbeda!\n";
        return 1;
    }

    cout << "\nMenjalankan pengujian berbagai ukuran dataset...\n";

    runBenchmark(titles, brand);

    return 0;
}
