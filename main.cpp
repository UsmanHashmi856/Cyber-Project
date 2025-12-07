#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

/* ---------- Utility Functions ---------- */

// Safely get integer input without infinite loop
int safeInput() {
    int x;
    while (true) {
        if (cin >> x) return x;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Try again: ";
    }
}

// Safely get full line input
string safeLine() {
    string s;
    cin.ignore();
    getline(cin, s);
    return s;
}

// Save output to a single text file
void saveToFile(const string &content) {
    ofstream fout("History.txt", ios::app);
    if (fout.is_open()) {
        fout << content << "\n";
        fout.close();
    }
}

// View all saved history
void viewHistory() {
    ifstream fin("History.txt");
    string line;
    cout << "\n===== Saved History =====\n";
    while (getline(fin, line)) {
        cout << line << "\n";
    }
    fin.close();
}

/* ---------- Caesar Cipher ---------- */

string caesarEncrypt(string text, int key) {
    for (char &c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            c = (c - base + key) % 26 + base;
        }
    }
    return text;
}

string caesarDecrypt(string text, int key) {
    return caesarEncrypt(text, 26 - key);
}

/* ---------- Vigenere Cipher ---------- */

string vigenereEncrypt(string text, string key) {
    size_t j = 0;
    for (size_t i = 0; i < text.size(); i++) {
        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            int shift = tolower(key[j % key.size()]) - 'a';
            text[i] = (text[i] - base + shift) % 26 + base;
            j++;
        }
    }
    return text;
}

string vigenereDecrypt(string text, string key) {
    size_t j = 0;
    for (size_t i = 0; i < text.size(); i++) {
        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            int shift = tolower(key[j % key.size()]) - 'a';
            text[i] = (text[i] - base - shift + 26) % 26 + base;
            j++;
        }
    }
    return text;
}

/* ---------- RSA Cipher (Single Character) ---------- */

long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        result = (result * base) % mod;
        exp--;
    }
    return result;
}

// Fixed RSA keys
const int RSA_P = 61;
const int RSA_Q = 53;
const int RSA_N = RSA_P * RSA_Q;
const int RSA_E = 17;
const int RSA_D = 2753;

long long rsaEncrypt(char ch) {
    return modExp((int)ch, RSA_E, RSA_N);
}

char rsaDecrypt(long long cipher) {
    return (char)modExp(cipher, RSA_D, RSA_N);
}

/* ---------- Hash Function ---------- */

unsigned long simpleHash(string text) {
    unsigned long hash = 0;
    for (char c : text) {
        hash = (hash * 131) + c;
    }
    return hash;
}

/* ---------- Digital Signature ---------- */

long long signMessage(string msg) {
    unsigned long h = simpleHash(msg);
    return modExp(h, RSA_D, RSA_N);
}

bool verifySignature(string msg, long long sig) {
    unsigned long h = simpleHash(msg);
    long long check = modExp(sig, RSA_E, RSA_N);
    return check == (h % RSA_N);
}

/* ---------- Simple HMAC ---------- */

unsigned long simpleHMAC(string key, string message) {
    return simpleHash(key + message); // concatenate key and message, then hash
}

/* ---------- Menu Functions ---------- */

void caesarMenu() {
    cout << "1. Encrypt\n2. Decrypt\nChoice: ";
    int c = safeInput();
    cin.ignore();
    if (c == 1) {
        cout << "Enter text: ";
        string text = safeLine();
        cout << "Enter key: ";
        int key = safeInput();
        string enc = caesarEncrypt(text, key);
        cout << "Encrypted: " << enc << "\n";
        saveToFile("Caesar Encrypt: " + enc);
    } else if (c == 2) {
        cout << "Enter text: ";
        string text = safeLine();
        cout << "Enter key: ";
        int key = safeInput();
        string dec = caesarDecrypt(text, key);
        cout << "Decrypted: " << dec << "\n";
        saveToFile("Caesar Decrypt: " + dec);
    } else cout << "Invalid choice.\n";
}

void vigenereMenu() {
    cout << "1. Encrypt\n2. Decrypt\nChoice: ";
    int c = safeInput();
    cin.ignore();
    if (c == 1) {
        cout << "Enter text: ";
        string text = safeLine();
        cout << "Enter key word: ";
        string key = safeLine();
        string enc = vigenereEncrypt(text, key);
        cout << "Encrypted: " << enc << "\n";
        saveToFile("Vigenere Encrypt: " + enc);
    } else if (c == 2) {
        cout << "Enter text: ";
        string text = safeLine();
        cout << "Enter key word: ";
        string key = safeLine();
        string dec = vigenereDecrypt(text, key);
        cout << "Decrypted: " << dec << "\n";
        saveToFile("Vigenere Decrypt: " + dec);
    } else cout << "Invalid choice.\n";
}

void rsaMenu() {
    cout << "1. Encrypt (single character)\n2. Decrypt (single character)\nChoice: ";
    int c = safeInput();
    cin.ignore();
    if (c == 1) {
        cout << "Enter character: ";
        char ch;
        cin >> ch;
        long long enc = rsaEncrypt(ch);
        cout << "Encrypted number: " << enc << "\n";
        saveToFile("RSA Encrypt: " + to_string(enc));
    } else if (c == 2) {
        cout << "Enter encrypted number: ";
        long long num;
        cin >> num;
        char dec = rsaDecrypt(num);
        cout << "Decrypted character: " << dec << "\n";
        saveToFile(string("RSA Decrypt: ") + dec);
    } else cout << "Invalid choice.\n";
}

void digitalSignatureMenu() {
    cout << "1. Generate Signature\n2. Verify Signature\nChoice: ";
    int c = safeInput();
    cin.ignore();
    if (c == 1) {
        cout << "Enter message: ";
        string msg = safeLine();
        long long sig = signMessage(msg);
        cout << "Digital Signature: " << sig << "\n";
        saveToFile("Digital Signature Generated: " + to_string(sig));
    } else if (c == 2) {
        cout << "Enter message: ";
        string msg = safeLine();
        cout << "Enter signature: ";
        long long sig;
        cin >> sig;
        bool valid = verifySignature(msg, sig);
        cout << (valid ? "Signature Valid\n" : "Signature Invalid\n");
        saveToFile(string("Digital Signature Verified: ") + (valid ? "Valid" : "Invalid"));
    } else cout << "Invalid choice.\n";
}

void hmacMenu() {
    cout << "1. Generate HMAC\n2. Verify HMAC\nChoice: ";
    int c = safeInput();
    cin.ignore();
    if (c == 1) {
        cout << "Enter message: ";
        string msg = safeLine();
        cout << "Enter secret key: ";
        string key = safeLine();
        unsigned long mac = simpleHMAC(key, msg);
        cout << "HMAC: " << mac << "\n";
        saveToFile("HMAC Generated: " + to_string(mac));
    } else if (c == 2) {
        cout << "Enter message: ";
        string msg = safeLine();
        cout << "Enter secret key: ";
        string key = safeLine();
        cout << "Enter HMAC to verify: ";
        unsigned long mac;
        cin >> mac;
        unsigned long check = simpleHMAC(key, msg);
        bool valid = (mac == check);
        cout << (valid ? "HMAC Valid\n" : "HMAC Invalid\n");
        saveToFile(string("HMAC Verified: ") + (valid ? "Valid" : "Invalid"));
    } else cout << "Invalid choice.\n";
}

/* ---------- Main Program ---------- */

int main() {
    while (true) {
        cout << "\n===== Encryption Software Menu =====\n";
        cout << "1. Caesar Cipher\n2. Vigenere Cipher\n3. RSA (Single Character)\n";
        cout << "4. Digital Signature\n5. HMAC\n6. View History\n0. Exit\nChoice: ";
        int choice = safeInput();
        cin.ignore();

        switch (choice) {
            case 0: return 0;
            case 1: caesarMenu(); break;
            case 2: vigenereMenu(); break;
            case 3: rsaMenu(); break;
            case 4: digitalSignatureMenu(); break;
            case 5: hmacMenu(); break;
            case 6: viewHistory(); break;
            default: cout << "Invalid choice.\n"; break;
        }
    }
    return 0;
}
