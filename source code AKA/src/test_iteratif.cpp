
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Memeriksa apakah karakter merupakan bagian kata
bool isWordCharacter(char c) {
    unsigned char ch = static_cast<unsigned char>(c);
    return isalnum(ch) || c == '_';
}

// Algoritma Naive String Matching Iteratif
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

        // Memeriksa batas awal kata
        if (i > 0 && isWordCharacter(text[i - 1])) {
            continue;
        }

        int j = 0;

        // Membandingkan karakter satu per satu
        while (
            j < m &&
            tolower(static_cast<unsigned char>(text[i + j])) ==
            tolower(static_cast<unsigned char>(pattern[j]))
        ) {
            j++;
        }

        // Jika seluruh karakter cocok
        if (j == m) {

            int end = i + m;

            // Memeriksa batas akhir kata
            if (end == n || !isWordCharacter(text[end])) {
                return true;
            }
        }
    }

    return false;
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

        if (naiveStringMatchingIterative(product, brand)) {

            cout << "- " << product << endl;
            frequency++;
        }
    }

    cout << "\nFrekuensi brand: " << frequency << endl;

    return 0;
}
