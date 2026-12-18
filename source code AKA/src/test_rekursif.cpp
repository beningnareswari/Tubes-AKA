
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

bool isWordCharacter(char c) {
    unsigned char ch = static_cast<unsigned char>(c);
    return isalnum(ch) || c == '_';
}

// Memeriksa kecocokan karakter secara rekursif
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

// Memeriksa posisi pencarian secara rekursif
bool searchRecursive(
    const string& text,
    const string& pattern,
    int start
) {

    int n = text.length();
    int m = pattern.length();

    // Base case: posisi pencarian sudah habis
    if (start > n - m) {
        return false;
    }

    bool validStart =
        (start == 0 || !isWordCharacter(text[start - 1]));

    if (validStart) {

        if (matchRecursive(text, pattern, start, 0)) {

            int end = start + m;

            if (end == n || !isWordCharacter(text[end])) {
                return true;
            }
        }
    }

    // Melanjutkan pencarian ke posisi berikutnya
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

int main() {

    vector<string> products = {
        "Nike Air Max Running Shoes",
        "Adidas Ultraboost",
        "Nike Revolution 6",
        "Puma Running Shoes",
        "Nike Sportswear T-Shirt",
        "Nikel Coating Material"
    };

    string brand;

    cout << "Masukkan brand yang dicari: ";
    getline(cin, brand);

    int frequency = 0;

    cout << "\nHASIL PENCARIAN\n";

    for (const string& product : products) {

        if (naiveStringMatchingRecursive(product, brand)) {

            cout << "- " << product << endl;
            frequency++;
        }
    }

    cout << "\nFrekuensi brand: " << frequency << endl;

    return 0;
}
