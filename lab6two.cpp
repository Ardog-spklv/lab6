#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>
#include <cstring>

using namespace std;
using namespace chrono;

// ======================== S-BOX (таблица подстановки) ========================
const unsigned char s_box[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

const unsigned char inv_s_box[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb,
    0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb,
    0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25,
    0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92,
    0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06,
    0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b,
    0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e,
    0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b,
    0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f,
    0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef,
    0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d
};

// Rcon для расширения ключа
const unsigned char rcon[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
};

// ======================== Вспомогательные функции ========================
void printHex(const string& name, const unsigned char* data, int len) {
    cout << name << " (hex): ";
    for (int i = 0; i < len; i++) {
        cout << hex << setw(2) << setfill('0') << (int)data[i];
        if (i % 4 == 3 && i != len - 1) cout << " ";
    }
    cout << dec << endl;
}

void printState(const string& roundName, int round, const unsigned char* state) {
    cout << "  " << roundName << " Round " << round << " State:\n";
    for (int i = 0; i < 4; i++) {
        cout << "    ";
        for (int j = 0; j < 4; j++) {
            cout << hex << setw(2) << setfill('0') << (int)state[j * 4 + i] << " ";
        }
        cout << dec << endl;
    }
}

void printRoundKey(const string& roundName, int round, const unsigned char* roundKey) {
    cout << "  " << roundName << " Round Key " << round << ":\n";
    for (int i = 0; i < 4; i++) {
        cout << "    ";
        for (int j = 0; j < 4; j++) {
            cout << hex << setw(2) << setfill('0') << (int)roundKey[j * 4 + i] << " ";
        }
        cout << dec << endl;
    }
}

// PKCS7 Padding
vector<unsigned char> addPadding(const vector<unsigned char>& data, int blockSize = 16) {
    int paddingLen = blockSize - (data.size() % blockSize);
    vector<unsigned char> padded = data;
    for (int i = 0; i < paddingLen; i++) {
        padded.push_back((unsigned char)paddingLen);
    }
    return padded;
}

vector<unsigned char> removePadding(const vector<unsigned char>& data) {
    if (data.empty()) return data;
    int paddingLen = data.back();
    if (paddingLen > 16 || paddingLen < 1) return data;
    vector<unsigned char> result(data.begin(), data.end() - paddingLen);
    return result;
}

// Преобразование строки UTF-8 в vector<unsigned char>
vector<unsigned char> stringToBytes(const string& text) {
    return vector<unsigned char>(text.begin(), text.end());
}

string bytesToString(const vector<unsigned char>& bytes) {
    return string(bytes.begin(), bytes.end());
}

// ======================== AES Core Functions ========================
void subBytes(unsigned char* state) {
    for (int i = 0; i < 16; i++) {
        state[i] = s_box[state[i]];
    }
}

void invSubBytes(unsigned char* state) {
    for (int i = 0; i < 16; i++) {
        state[i] = inv_s_box[state[i]];
    }
}

void shiftRows(unsigned char* state) {
    unsigned char tmp[16];
    // Строка 0: без сдвига
    tmp[0] = state[0]; tmp[1] = state[1]; tmp[2] = state[2]; tmp[3] = state[3];
    // Строка 1: сдвиг влево на 1
    tmp[4] = state[5]; tmp[5] = state[6]; tmp[6] = state[7]; tmp[7] = state[4];
    // Строка 2: сдвиг влево на 2
    tmp[8] = state[10]; tmp[9] = state[11]; tmp[10] = state[8]; tmp[11] = state[9];
    // Строка 3: сдвиг влево на 3
    tmp[12] = state[15]; tmp[13] = state[12]; tmp[14] = state[13]; tmp[15] = state[14];
    
    memcpy(state, tmp, 16);
}

void invShiftRows(unsigned char* state) {
    unsigned char tmp[16];
    tmp[0] = state[0]; tmp[1] = state[1]; tmp[2] = state[2]; tmp[3] = state[3];
    tmp[4] = state[7]; tmp[5] = state[4]; tmp[6] = state[5]; tmp[7] = state[6];
    tmp[8] = state[10]; tmp[9] = state[11]; tmp[10] = state[8]; tmp[11] = state[9];
    tmp[12] = state[13]; tmp[13] = state[14]; tmp[14] = state[15]; tmp[15] = state[12];
    
    memcpy(state, tmp, 16);
}

unsigned char galoisMult(unsigned char a, unsigned char b) {
    unsigned char p = 0;
    for (int i = 0; i < 8; i++) {
        if (b & 1) p ^= a;
        bool hiBit = a & 0x80;
        a <<= 1;
        if (hiBit) a ^= 0x1b;
        b >>= 1;
    }
    return p;
}

void mixColumns(unsigned char* state) {
    unsigned char tmp[16];
    for (int c = 0; c < 4; c++) {
        int idx = c * 4;
        tmp[idx] = galoisMult(state[idx], 2) ^ galoisMult(state[idx + 1], 3) ^ state[idx + 2] ^ state[idx + 3];
        tmp[idx + 1] = state[idx] ^ galoisMult(state[idx + 1], 2) ^ galoisMult(state[idx + 2], 3) ^ state[idx + 3];
        tmp[idx + 2] = state[idx] ^ state[idx + 1] ^ galoisMult(state[idx + 2], 2) ^ galoisMult(state[idx + 3], 3);
        tmp[idx + 3] = galoisMult(state[idx], 3) ^ state[idx + 1] ^ state[idx + 2] ^ galoisMult(state[idx + 3], 2);
    }
    memcpy(state, tmp, 16);
}

void invMixColumns(unsigned char* state) {
    unsigned char tmp[16];
    for (int c = 0; c < 4; c++) {
        int idx = c * 4;
        tmp[idx] = galoisMult(state[idx], 0x0e) ^ galoisMult(state[idx + 1], 0x0b) ^ 
                   galoisMult(state[idx + 2], 0x0d) ^ galoisMult(state[idx + 3], 0x09);
        tmp[idx + 1] = galoisMult(state[idx], 0x09) ^ galoisMult(state[idx + 1], 0x0e) ^ 
                       galoisMult(state[idx + 2], 0x0b) ^ galoisMult(state[idx + 3], 0x0d);
        tmp[idx + 2] = galoisMult(state[idx], 0x0d) ^ galoisMult(state[idx + 1], 0x09) ^ 
                       galoisMult(state[idx + 2], 0x0e) ^ galoisMult(state[idx + 3], 0x0b);
        tmp[idx + 3] = galoisMult(state[idx], 0x0b) ^ galoisMult(state[idx + 1], 0x0d) ^ 
                       galoisMult(state[idx + 2], 0x09) ^ galoisMult(state[idx + 3], 0x0e);
    }
    memcpy(state, tmp, 16);
}

void addRoundKey(unsigned char* state, const unsigned char* roundKey) {
    for (int i = 0; i < 16; i++) {
        state[i] ^= roundKey[i];
    }
}

// ======================== Расширение ключа ========================
void keyExpansion(const unsigned char* key, unsigned char* expandedKeys, int rounds) {
    // Копируем исходный ключ
    for (int i = 0; i < 16; i++) {
        expandedKeys[i] = key[i];
    }
    
    int bytesGenerated = 16;
    int rconIndex = 1;
    
    while (bytesGenerated < (rounds + 1) * 16) {
        unsigned char temp[4];
        for (int i = 0; i < 4; i++) {
            temp[i] = expandedKeys[bytesGenerated - 4 + i];
        }
        
        if (bytesGenerated % 16 == 0) {
            // RotWord
            unsigned char rotWord[4] = { temp[1], temp[2], temp[3], temp[0] };
            // SubWord
            for (int i = 0; i < 4; i++) {
                rotWord[i] = s_box[rotWord[i]];
            }
            // Rcon
            rotWord[0] ^= rcon[rconIndex++];
            
            for (int i = 0; i < 4; i++) {
                temp[i] = rotWord[i];
            }
        }
        
        for (int i = 0; i < 4; i++) {
            expandedKeys[bytesGenerated] = expandedKeys[bytesGenerated - 16] ^ temp[i];
            bytesGenerated++;
        }
    }
}

// ======================== AES-128 шифрование одного блока ========================
void aesEncryptBlock(const unsigned char* input, unsigned char* output, 
                      const unsigned char* expandedKeys, int rounds) {
    unsigned char state[16];
    memcpy(state, input, 16);
    
    cout << "\n    === Шифрование блока ===\n";
    printState("Initial", 0, state);
    
    // Initial AddRoundKey
    addRoundKey(state, expandedKeys);
    printState("After AddRoundKey", 0, state);
    
    for (int round = 1; round < rounds; round++) {
        cout << "\n    --- Round " << round << " ---\n";
        subBytes(state);
        printState("After SubBytes", round, state);
        
        shiftRows(state);
        printState("After ShiftRows", round, state);
        
        mixColumns(state);
        printState("After MixColumns", round, state);
        
        addRoundKey(state, expandedKeys + round * 16);
        printState("After AddRoundKey", round, state);
    }
    
    // Last round (без MixColumns)
    cout << "\n    --- Final Round ---\n";
    subBytes(state);
    printState("After SubBytes", rounds, state);
    
    shiftRows(state);
    printState("After ShiftRows", rounds, state);
    
    addRoundKey(state, expandedKeys + rounds * 16);
    printState("After AddRoundKey", rounds, state);
    
    memcpy(output, state, 16);
}

// ======================== AES-128 дешифрование одного блока ========================
void aesDecryptBlock(const unsigned char* input, unsigned char* output,
                      const unsigned char* expandedKeys, int rounds) {
    unsigned char state[16];
    memcpy(state, input, 16);
    
    cout << "\n    === Дешифрование блока ===\n";
    printState("Initial", rounds, state);
    
    addRoundKey(state, expandedKeys + rounds * 16);
    printState("After AddRoundKey", rounds, state);
    
    for (int round = rounds - 1; round >= 1; round--) {
        cout << "\n    --- Round " << round << " ---\n";
        invShiftRows(state);
        printState("After InvShiftRows", round, state);
        
        invSubBytes(state);
        printState("After InvSubBytes", round, state);
        
        addRoundKey(state, expandedKeys + round * 16);
        printState("After AddRoundKey", round, state);
        
        invMixColumns(state);
        printState("After InvMixColumns", round, state);
    }
    
    // Last round
    cout << "\n    --- Final Round ---\n";
    invShiftRows(state);
    printState("After InvShiftRows", 0, state);
    
    invSubBytes(state);
    printState("After InvSubBytes", 0, state);
    
    addRoundKey(state, expandedKeys);
    printState("After AddRoundKey", 0, state);
    
    memcpy(output, state, 16);
}

// ======================== CFB Режим ========================
vector<unsigned char> cfbEncrypt(const vector<unsigned char>& plaintext,
                                   const unsigned char* key,
                                   const unsigned char* iv,
                                   int rounds) {
    unsigned char expandedKeys[(10 + 1) * 16];
    keyExpansion(key, expandedKeys, rounds);
    
    cout << "\n=== СГЕНЕРИРОВАННЫЕ РАУНДОВЫЕ КЛЮЧИ ===\n";
    for (int i = 0; i <= rounds; i++) {
        printRoundKey("Round", i, expandedKeys + i * 16);
    }
    
    cout << "\n=== ВЕКТОР ИНИЦИАЛИЗАЦИИ (IV) ===\n";
    printHex("IV", iv, 16);
    
    vector<unsigned char> ciphertext;
    unsigned char feedback[16];
    memcpy(feedback, iv, 16);
    
    int blockCount = plaintext.size() / 16;
    
    for (int block = 0; block < blockCount; block++) {
        cout << "\n=== Обработка блока " << block + 1 << " ===\n";
        printHex("Текущий feedback", feedback, 16);
        
        unsigned char encryptedFeedback[16];
        aesEncryptBlock(feedback, encryptedFeedback, expandedKeys, rounds);
        
        unsigned char blockData[16];
        memcpy(blockData, plaintext.data() + block * 16, 16);
        
        cout << "  Исходные данные блока: ";
        printHex("", blockData, 16);
        
        unsigned char cipherBlock[16];
        for (int i = 0; i < 16; i++) {
            cipherBlock[i] = blockData[i] ^ encryptedFeedback[i];
        }
        
        ciphertext.insert(ciphertext.end(), cipherBlock, cipherBlock + 16);
        
        // Обновляем feedback для следующего блока (CFB)
        memcpy(feedback, cipherBlock, 16);
        
        cout << "  Зашифрованный блок: ";
        printHex("", cipherBlock, 16);
        cout << "  Новый feedback: ";
        printHex("", feedback, 16);
    }
    
    return ciphertext;
}

vector<unsigned char> cfbDecrypt(const vector<unsigned char>& ciphertext,
                                   const unsigned char* key,
                                   const unsigned char* iv,
                                   int rounds) {
    unsigned char expandedKeys[(10 + 1) * 16];
    keyExpansion(key, expandedKeys, rounds);
    
    cout << "\n=== СГЕНЕРИРОВАННЫЕ РАУНДОВЫЕ КЛЮЧИ ===\n";
    for (int i = 0; i <= rounds; i++) {
        printRoundKey("Round", i, expandedKeys + i * 16);
    }
    
    cout << "\n=== ВЕКТОР ИНИЦИАЛИЗАЦИИ (IV) ===\n";
    printHex("IV", iv, 16);
    
    vector<unsigned char> plaintext;
    unsigned char feedback[16];
    memcpy(feedback, iv, 16);
    
    int blockCount = ciphertext.size() / 16;
    
    for (int block = 0; block < blockCount; block++) {
        cout << "\n=== Обработка блока " << block + 1 << " ===\n";
        printHex("Текущий feedback", feedback, 16);
        
        unsigned char encryptedFeedback[16];
        aesEncryptBlock(feedback, encryptedFeedback, expandedKeys, rounds);
        
        unsigned char cipherBlock[16];
        memcpy(cipherBlock, ciphertext.data() + block * 16, 16);
        
        cout << "  Зашифрованные данные блока: ";
        printHex("", cipherBlock, 16);
        
        unsigned char plainBlock[16];
        for (int i = 0; i < 16; i++) {
            plainBlock[i] = cipherBlock[i] ^ encryptedFeedback[i];
        }
        
        plaintext.insert(plaintext.end(), plainBlock, plainBlock + 16);
        
        // Обновляем feedback для следующего блока (CFB)
        memcpy(feedback, cipherBlock, 16);
        
        cout << "  Расшифрованный блок: ";
        printHex("", plainBlock, 16);
        cout << "  Новый feedback: ";
        printHex("", feedback, 16);
    }
    
    return plaintext;
}

// ======================== Генерация случайного ключа и IV ========================
void generateRandomKeyIV(unsigned char* key, unsigned char* iv) {
    mt19937 rng(steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist(0, 255);
    
    for (int i = 0; i < 16; i++) {
        key[i] = dist(rng);
        iv[i] = dist(rng);
    }
}

void saveKeyToFile(const unsigned char* key, const unsigned char* iv, const string& filename) {
    ofstream file(filename, ios::binary);
    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(key), 16);
        file.write(reinterpret_cast<const char*>(iv), 16);
        file.close();
        cout << "\nКлюч и IV сохранены в файл: " << filename << endl;
    } else {
        cout << "\nОшибка: не удалось сохранить ключ в файл!" << endl;
    }
}

void loadKeyFromFile(unsigned char* key, unsigned char* iv, const string& filename) {
    ifstream file(filename, ios::binary);
    if (file.is_open()) {
        file.read(reinterpret_cast<char*>(key), 16);
        file.read(reinterpret_cast<char*>(iv), 16);
        file.close();
        cout << "\nКлюч и IV загружены из файла: " << filename << endl;
    } else {
        cout << "\nОшибка: не удалось загрузить ключ из файла!" << endl;
    }
}

// ======================== MAIN ========================
int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "========================================\n";
    cout << "AES-128 CFB (Cipher Feedback) Режим\n";
    cout << "Вариант 2 - Шифрование/Дешифрование\n";
    cout << "========================================\n\n";
    
    const int rounds = 10;
    unsigned char key[16];
    unsigned char iv[16];
    
    // Выбор: использовать существующий ключ или сгенерировать новый
    cout << "Выберите действие:\n";
    cout << "1 - Сгенерировать новый случайный ключ и IV\n";
    cout << "2 - Загрузить ключ и IV из файла (key.bin)\n";
    cout << "Ваш выбор: ";
    
    int choice;
    cin >> choice;
    cin.ignore();
    
    if (choice == 1) {
        generateRandomKeyIV(key, iv);
        cout << "\n=== СГЕНЕРИРОВАННЫЙ СЛУЧАЙНЫЙ КЛЮЧ ===\n";
        printHex("Ключ", key, 16);
        saveKeyToFile(key, iv, "key.bin");
    } else {
        loadKeyFromFile(key, iv, "key.bin");
        cout << "\n=== ЗАГРУЖЕННЫЙ КЛЮЧ ===\n";
        printHex("Ключ", key, 16);
        printHex("IV", iv, 16);
    }
    
    // Ввод текста
    cout << "\nВведите текст для шифрования (поддерживается русский и английский):\n";
    string plaintext;
    getline(cin, plaintext);
    
    cout << "\nИсходный текст: " << plaintext << endl;
    
    // Преобразование в байты и добавление padding
    vector<unsigned char> plainBytes = stringToBytes(plaintext);
    vector<unsigned char> paddedPlain = addPadding(plainBytes, 16);
    
    cout << "\n=== PKCS7 PADDING ===\n";
    cout << "Исходная длина: " << plainBytes.size() << " байт\n";
    cout << "Длина после padding: " << paddedPlain.size() << " байт\n";
    printHex("Padding добавлен", paddedPlain.data(), paddedPlain.size());
    
    // Шифрование
    cout << "\n========================================\n";
    cout << "НАЧАЛО ШИФРОВАНИЯ\n";
    cout << "========================================\n";
    
    vector<unsigned char> ciphertext = cfbEncrypt(paddedPlain, key, iv, rounds);
    
    cout << "\n========================================\n";
    cout << "РЕЗУЛЬТАТ ШИФРОВАНИЯ\n";
    cout << "========================================\n";
    printHex("Зашифрованные данные (hex)", ciphertext.data(), ciphertext.size());
    
    // Дешифрование
    cout << "\n========================================\n";
    cout << "НАЧАЛО ДЕШИФРОВАНИЯ\n";
    cout << "========================================\n";
    
    vector<unsigned char> decryptedPadded = cfbDecrypt(ciphertext, key, iv, rounds);
    vector<unsigned char> decryptedBytes = removePadding(decryptedPadded);
    string decryptedText = bytesToString(decryptedBytes);
    
    cout << "\n========================================\n";
    cout << "РЕЗУЛЬТАТ ДЕШИФРОВАНИЯ\n";
    cout << "========================================\n";
    cout << "Расшифрованный текст: " << decryptedText << endl;
    printHex("Расшифрованные данные (hex)", decryptedBytes.data(), decryptedBytes.size());
    
    // Проверка
    cout << "\n========================================\n";
    if (plaintext == decryptedText) {
        cout << "✓ УСПЕХ! Текст успешно зашифрован и расшифрован.\n";
    } else {
        cout << "✗ ОШИБКА! Расшифрованный текст не совпадает с исходным.\n";
    }
    cout << "========================================\n";
    
    return 0;
}
