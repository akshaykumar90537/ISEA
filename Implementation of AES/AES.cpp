

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <cstring>
#include <iomanip>
#include <sstream>

static const uint8_t SBOX[256] = {
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
    0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
    0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
    0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
    0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
    0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
    0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
    0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
    0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
    0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
    0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
    0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
    0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
    0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
    0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
    0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};


static const uint8_t INV_SBOX[256] = {
    0x52,0x09,0x6a,0xd5,0x30,0x36,0xa5,0x38,0xbf,0x40,0xa3,0x9e,0x81,0xf3,0xd7,0xfb,
    0x7c,0xe3,0x39,0x82,0x9b,0x2f,0xff,0x87,0x34,0x8e,0x43,0x44,0xc4,0xde,0xe9,0xcb,
    0x54,0x7b,0x94,0x32,0xa6,0xc2,0x23,0x3d,0xee,0x4c,0x95,0x0b,0x42,0xfa,0xc3,0x4e,
    0x08,0x2e,0xa1,0x66,0x28,0xd9,0x24,0xb2,0x76,0x5b,0xa2,0x49,0x6d,0x8b,0xd1,0x25,
    0x72,0xf8,0xf6,0x64,0x86,0x68,0x98,0x16,0xd4,0xa4,0x5c,0xcc,0x5d,0x65,0xb6,0x92,
    0x6c,0x70,0x48,0x50,0xfd,0xed,0xb9,0xda,0x5e,0x15,0x46,0x57,0xa7,0x8d,0x9d,0x84,
    0x90,0xd8,0xab,0x00,0x8c,0xbc,0xd3,0x0a,0xf7,0xe4,0x58,0x05,0xb8,0xb3,0x45,0x06,
    0xd0,0x2c,0x1e,0x8f,0xca,0x3f,0x0f,0x02,0xc1,0xaf,0xbd,0x03,0x01,0x13,0x8a,0x6b,
    0x3a,0x91,0x11,0x41,0x4f,0x67,0xdc,0xea,0x97,0xf2,0xcf,0xce,0xf0,0xb4,0xe6,0x73,
    0x96,0xac,0x74,0x22,0xe7,0xad,0x35,0x85,0xe2,0xf9,0x37,0xe8,0x1c,0x75,0xdf,0x6e,
    0x47,0xf1,0x1a,0x71,0x1d,0x29,0xc5,0x89,0x6f,0xb7,0x62,0x0e,0xaa,0x18,0xbe,0x1b,
    0xfc,0x56,0x3e,0x4b,0xc6,0xd2,0x79,0x20,0x9a,0xdb,0xc0,0xfe,0x78,0xcd,0x5a,0xf4,
    0x1f,0xdd,0xa8,0x33,0x88,0x07,0xc7,0x31,0xb1,0x12,0x10,0x59,0x27,0x80,0xec,0x5f,
    0x60,0x51,0x7f,0xa9,0x19,0xb5,0x4a,0x0d,0x2d,0xe5,0x7a,0x9f,0x93,0xc9,0x9c,0xef,
    0xa0,0xe0,0x3b,0x4d,0xae,0x2a,0xf5,0xb0,0xc8,0xeb,0xbb,0x3c,0x83,0x53,0x99,0x61,
    0x17,0x2b,0x04,0x7e,0xba,0x77,0xd6,0x26,0xe1,0x69,0x14,0x63,0x55,0x21,0x0c,0x7d
};

// Round Constant (Rcon) for key schedule
static const uint8_t RCON[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
};

//  GF(2^8) Multiplication Helpers


// Multiply by 2 in GF(2^8)
static inline uint8_t xtime(uint8_t x) {
    return (x & 0x80) ? ((x << 1) ^ 0x1b) : (x << 1);
}

// Multiply two bytes in GF(2^8)
static inline uint8_t gmul(uint8_t a, uint8_t b) {
    uint8_t result = 0;
    uint8_t hi_bit;
    for (int i = 0; i < 8; i++) {
        if (b & 1) result ^= a;
        hi_bit = a & 0x80;
        a <<= 1;
        if (hi_bit) a ^= 0x1b;
        b >>= 1;
    }
    return result;
}

//  AES Class

class AES {
public:
    // Key sizes in bytes
    enum KeySize { AES_128 = 16, AES_192 = 24, AES_256 = 32 };

    // Padding modes
    enum Padding { PKCS7, ZERO };

    // Constructor: keySize must be 16, 24, or 32 bytes
    AES(const std::vector<uint8_t>& key) {
        setKey(key);
    }

    // Set encryption key
    void setKey(const std::vector<uint8_t>& key) {
        size_t keyLen = key.size();
        if (keyLen == 16) { Nk = 4; Nr = 10; }
        else if (keyLen == 24) { Nk = 6; Nr = 12; }
        else if (keyLen == 32) { Nk = 8; Nr = 14; }
        else throw std::invalid_argument("Invalid key size. Must be 16, 24, or 32 bytes.");

        keySchedule(key);
    }

    //  ECB Mode 

    // Encrypt a single 16-byte block (ECB)
    std::vector<uint8_t> encryptBlock(const std::vector<uint8_t>& plaintext) {
        if (plaintext.size() != 16)
            throw std::invalid_argument("Block size must be 16 bytes.");
        uint8_t state[4][4];
        bytesToState(plaintext.data(), state);
        cipherBlock(state);
        return stateToBytes(state);
    }

    // Decrypt a single 16-byte block (ECB)
    std::vector<uint8_t> decryptBlock(const std::vector<uint8_t>& ciphertext) {
        if (ciphertext.size() != 16)
            throw std::invalid_argument("Block size must be 16 bytes.");
        uint8_t state[4][4];
        bytesToState(ciphertext.data(), state);
        invCipherBlock(state);
        return stateToBytes(state);
    }

    // Encrypt data in ECB mode with PKCS7 padding
    std::vector<uint8_t> encryptECB(const std::vector<uint8_t>& data) {
        std::vector<uint8_t> padded = pkcs7Pad(data);
        std::vector<uint8_t> output;
        output.reserve(padded.size());
        for (size_t i = 0; i < padded.size(); i += 16) {
            std::vector<uint8_t> block(padded.begin() + i, padded.begin() + i + 16);
            auto enc = encryptBlock(block);
            output.insert(output.end(), enc.begin(), enc.end());
        }
        return output;
    }

    // Decrypt data in ECB mode, removes PKCS7 padding
    std::vector<uint8_t> decryptECB(const std::vector<uint8_t>& data) {
        if (data.size() % 16 != 0)
            throw std::invalid_argument("Ciphertext size must be a multiple of 16 bytes.");
        std::vector<uint8_t> output;
        output.reserve(data.size());
        for (size_t i = 0; i < data.size(); i += 16) {
            std::vector<uint8_t> block(data.begin() + i, data.begin() + i + 16);
            auto dec = decryptBlock(block);
            output.insert(output.end(), dec.begin(), dec.end());
        }
        return pkcs7Unpad(output);
    }

    //  CBC Mode 

    // Encrypt data in CBC mode with PKCS7 padding
    std::vector<uint8_t> encryptCBC(const std::vector<uint8_t>& data,
                                    const std::vector<uint8_t>& iv) {
        if (iv.size() != 16)
            throw std::invalid_argument("IV must be 16 bytes.");
        std::vector<uint8_t> padded = pkcs7Pad(data);
        std::vector<uint8_t> output;
        output.reserve(padded.size());
        std::vector<uint8_t> prev = iv;
        for (size_t i = 0; i < padded.size(); i += 16) {
            std::vector<uint8_t> block(padded.begin() + i, padded.begin() + i + 16);
            // XOR with previous cipherblock (or IV for first block)
            for (int j = 0; j < 16; j++) block[j] ^= prev[j];
            auto enc = encryptBlock(block);
            output.insert(output.end(), enc.begin(), enc.end());
            prev = enc;
        }
        return output;
    }

    // Decrypt data in CBC mode, removes PKCS7 padding
    std::vector<uint8_t> decryptCBC(const std::vector<uint8_t>& data,
                                    const std::vector<uint8_t>& iv) {
        if (iv.size() != 16)
            throw std::invalid_argument("IV must be 16 bytes.");
        if (data.size() % 16 != 0)
            throw std::invalid_argument("Ciphertext size must be a multiple of 16 bytes.");
        std::vector<uint8_t> output;
        output.reserve(data.size());
        std::vector<uint8_t> prev = iv;
        for (size_t i = 0; i < data.size(); i += 16) {
            std::vector<uint8_t> block(data.begin() + i, data.begin() + i + 16);
            auto dec = decryptBlock(block);
            // XOR with previous cipherblock (or IV for first block)
            for (int j = 0; j < 16; j++) dec[j] ^= prev[j];
            output.insert(output.end(), dec.begin(), dec.end());
            prev = block;
        }
        return pkcs7Unpad(output);
    }

    //  Utility

    // Convert byte vector to hex string
    static std::string toHex(const std::vector<uint8_t>& data) {
        std::ostringstream oss;
        for (uint8_t b : data)
            oss << std::hex << std::setw(2) << std::setfill('0') << (int)b;
        return oss.str();
    }

    // Convert hex string to byte vector
    static std::vector<uint8_t> fromHex(const std::string& hex) {
        if (hex.size() % 2 != 0)
            throw std::invalid_argument("Hex string must have even length.");
        std::vector<uint8_t> bytes;
        bytes.reserve(hex.size() / 2);
        for (size_t i = 0; i < hex.size(); i += 2) {
            uint8_t byte = (uint8_t)std::stoi(hex.substr(i, 2), nullptr, 16);
            bytes.push_back(byte);
        }
        return bytes;
    }

    // Convert string to byte vector
    static std::vector<uint8_t> fromString(const std::string& s) {
        return std::vector<uint8_t>(s.begin(), s.end());
    }

    // Convert byte vector to string
    static std::string toString(const std::vector<uint8_t>& v) {
        return std::string(v.begin(), v.end());
    }

private:
    int Nk; // Key length in 32-bit words (4, 6, or 8)
    int Nr; // Number of rounds (10, 12, or 14)

    // Expanded key schedule: (Nr+1) * 16 bytes = (Nr+1) round keys
    std::vector<uint8_t> roundKeys;

    //  Key Schedule 

    void keySchedule(const std::vector<uint8_t>& key) {
        int totalWords = 4 * (Nr + 1);
        std::vector<uint32_t> w(totalWords);

        // Copy original key into first Nk words
        for (int i = 0; i < Nk; i++) {
            w[i] = ((uint32_t)key[4*i]   << 24) |
                   ((uint32_t)key[4*i+1] << 16) |
                   ((uint32_t)key[4*i+2] <<  8) |
                   ((uint32_t)key[4*i+3]);
        }

        // Expand
        for (int i = Nk; i < totalWords; i++) {
            uint32_t temp = w[i - 1];
            if (i % Nk == 0) {
                temp = subWord(rotWord(temp)) ^ ((uint32_t)RCON[i / Nk] << 24);
            } else if (Nk > 6 && i % Nk == 4) {
                temp = subWord(temp);
            }
            w[i] = w[i - Nk] ^ temp;
        }

        // Flatten to bytes
        roundKeys.resize(4 * totalWords);
        for (int i = 0; i < totalWords; i++) {
            roundKeys[4*i]   = (w[i] >> 24) & 0xff;
            roundKeys[4*i+1] = (w[i] >> 16) & 0xff;
            roundKeys[4*i+2] = (w[i] >>  8) & 0xff;
            roundKeys[4*i+3] = (w[i]      ) & 0xff;
        }
    }

    uint32_t rotWord(uint32_t w) {
        return (w << 8) | (w >> 24);
    }

    uint32_t subWord(uint32_t w) {
        return ((uint32_t)SBOX[(w >> 24) & 0xff] << 24) |
               ((uint32_t)SBOX[(w >> 16) & 0xff] << 16) |
               ((uint32_t)SBOX[(w >>  8) & 0xff] <<  8) |
               ((uint32_t)SBOX[(w      ) & 0xff]);
    }

    //  State Helpers 

    // Load bytes into state matrix (column-major)
    void bytesToState(const uint8_t* in, uint8_t state[4][4]) {
        for (int c = 0; c < 4; c++)
            for (int r = 0; r < 4; r++)
                state[r][c] = in[4*c + r];
    }

    // Flatten state matrix back to bytes
    std::vector<uint8_t> stateToBytes(uint8_t state[4][4]) {
        std::vector<uint8_t> out(16);
        for (int c = 0; c < 4; c++)
            for (int r = 0; r < 4; r++)
                out[4*c + r] = state[r][c];
        return out;
    }

    //  Round Key 

    void addRoundKey(uint8_t state[4][4], int round) {
        const uint8_t* rk = &roundKeys[round * 16];
        for (int c = 0; c < 4; c++)
            for (int r = 0; r < 4; r++)
                state[r][c] ^= rk[4*c + r];
    }

    //  AES Transformations (Encryption) 

    void subBytes(uint8_t state[4][4]) {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                state[r][c] = SBOX[state[r][c]];
    }

    void shiftRows(uint8_t state[4][4]) {
        uint8_t tmp;
        // Row 1: shift left by 1
        tmp = state[1][0];
        state[1][0] = state[1][1]; state[1][1] = state[1][2];
        state[1][2] = state[1][3]; state[1][3] = tmp;
        // Row 2: shift left by 2
        tmp = state[2][0]; state[2][0] = state[2][2]; state[2][2] = tmp;
        tmp = state[2][1]; state[2][1] = state[2][3]; state[2][3] = tmp;
        // Row 3: shift left by 3 (= right by 1)
        tmp = state[3][3];
        state[3][3] = state[3][2]; state[3][2] = state[3][1];
        state[3][1] = state[3][0]; state[3][0] = tmp;
    }

    void mixColumns(uint8_t state[4][4]) {
        for (int c = 0; c < 4; c++) {
            uint8_t s0 = state[0][c], s1 = state[1][c],
                    s2 = state[2][c], s3 = state[3][c];
            state[0][c] = gmul(0x02, s0) ^ gmul(0x03, s1) ^ s2 ^ s3;
            state[1][c] = s0 ^ gmul(0x02, s1) ^ gmul(0x03, s2) ^ s3;
            state[2][c] = s0 ^ s1 ^ gmul(0x02, s2) ^ gmul(0x03, s3);
            state[3][c] = gmul(0x03, s0) ^ s1 ^ s2 ^ gmul(0x02, s3);
        }
    }

    //  AES Transformations (Decryption) 

    void invSubBytes(uint8_t state[4][4]) {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                state[r][c] = INV_SBOX[state[r][c]];
    }

    void invShiftRows(uint8_t state[4][4]) {
        uint8_t tmp;
        // Row 1: shift right by 1
        tmp = state[1][3];
        state[1][3] = state[1][2]; state[1][2] = state[1][1];
        state[1][1] = state[1][0]; state[1][0] = tmp;
        // Row 2: shift right by 2
        tmp = state[2][0]; state[2][0] = state[2][2]; state[2][2] = tmp;
        tmp = state[2][1]; state[2][1] = state[2][3]; state[2][3] = tmp;
        // Row 3: shift right by 3 (= left by 1)
        tmp = state[3][0];
        state[3][0] = state[3][1]; state[3][1] = state[3][2];
        state[3][2] = state[3][3]; state[3][3] = tmp;
    }

    void invMixColumns(uint8_t state[4][4]) {
        for (int c = 0; c < 4; c++) {
            uint8_t s0 = state[0][c], s1 = state[1][c],
                    s2 = state[2][c], s3 = state[3][c];
            state[0][c] = gmul(0x0e,s0)^gmul(0x0b,s1)^gmul(0x0d,s2)^gmul(0x09,s3);
            state[1][c] = gmul(0x09,s0)^gmul(0x0e,s1)^gmul(0x0b,s2)^gmul(0x0d,s3);
            state[2][c] = gmul(0x0d,s0)^gmul(0x09,s1)^gmul(0x0e,s2)^gmul(0x0b,s3);
            state[3][c] = gmul(0x0b,s0)^gmul(0x0d,s1)^gmul(0x09,s2)^gmul(0x0e,s3);
        }
    }

    //  Full Cipher (Encryption) 

    void cipherBlock(uint8_t state[4][4]) {
        addRoundKey(state, 0);
        for (int round = 1; round < Nr; round++) {
            subBytes(state);
            shiftRows(state);
            mixColumns(state);
            addRoundKey(state, round);
        }
        // Final round (no MixColumns)
        subBytes(state);
        shiftRows(state);
        addRoundKey(state, Nr);
    }

    //  Full Inverse Cipher (Decryption) 

    void invCipherBlock(uint8_t state[4][4]) {
        addRoundKey(state, Nr);
        for (int round = Nr - 1; round >= 1; round--) {
            invShiftRows(state);
            invSubBytes(state);
            addRoundKey(state, round);
            invMixColumns(state);
        }
        // Final round
        invShiftRows(state);
        invSubBytes(state);
        addRoundKey(state, 0);
    }

    //  Padding 

    std::vector<uint8_t> pkcs7Pad(const std::vector<uint8_t>& data) {
        size_t padLen = 16 - (data.size() % 16);
        std::vector<uint8_t> padded = data;
        padded.insert(padded.end(), padLen, (uint8_t)padLen);
        return padded;
    }

    std::vector<uint8_t> pkcs7Unpad(const std::vector<uint8_t>& data) {
        if (data.empty()) throw std::invalid_argument("Empty data to unpad.");
        uint8_t padLen = data.back();
        if (padLen == 0 || padLen > 16)
            throw std::invalid_argument("Invalid PKCS7 padding.");
        for (size_t i = data.size() - padLen; i < data.size(); i++)
            if (data[i] != padLen)
                throw std::invalid_argument("Invalid PKCS7 padding bytes.");
        return std::vector<uint8_t>(data.begin(), data.end() - padLen);
    }
};

//  Demo / Test

void printSection(const std::string& title) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(60, '=') << "\n";
}

int main() {
    std::cout << "  AES Encryption/Decryption Demo\n";
    std::cout << "  Supports: AES-128, AES-192, AES-256\n";
    std::cout << "  Modes   : ECB, CBC\n";
    

    //AES-128 ECB 
    printSection("AES-128 ECB Mode");
    {
        std::string keyStr    = "0123456789abcdef"; // 16 bytes
        std::string plainStr  = "Hello, AES World! This is a test message.";

        auto key       = AES::fromString(keyStr);
        auto plaintext = AES::fromString(plainStr);

        AES aes(key);
        auto ciphertext = aes.encryptECB(plaintext);
        auto decrypted  = aes.decryptECB(ciphertext);

        std::cout << "Key       : " << keyStr << "\n";
        std::cout << "Plaintext : " << plainStr << "\n";
        std::cout << "Ciphertext: " << AES::toHex(ciphertext) << "\n";
        std::cout << "Decrypted : " << AES::toString(decrypted) << "\n";
        std::cout << "Match     : " << (plaintext == decrypted ? "YES ✓" : "NO ✗") << "\n";
    }

    //AES-192 CBC
    printSection("AES-192 CBC Mode");
    {
        // 24-byte key
        std::vector<uint8_t> key = {
            0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,
            0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f,
            0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17
        };
        // 16-byte IV
        std::vector<uint8_t> iv = {
            0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,
            0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff
        };

        std::string msg = "Secure message using AES-192 CBC!";
        auto plaintext  = AES::fromString(msg);

        AES aes(key);
        auto ciphertext = aes.encryptCBC(plaintext, iv);
        auto decrypted  = aes.decryptCBC(ciphertext, iv);

        std::cout << "Key (hex) : " << AES::toHex(key) << "\n";
        std::cout << "IV  (hex) : " << AES::toHex(iv) << "\n";
        std::cout << "Plaintext : " << msg << "\n";
        std::cout << "Ciphertext: " << AES::toHex(ciphertext) << "\n";
        std::cout << "Decrypted : " << AES::toString(decrypted) << "\n";
        std::cout << "Match     : " << (plaintext == decrypted ? "YES ✓" : "NO ✗") << "\n";
    }

    // ---- AES-256 CBC ----
    printSection("AES-256 CBC Mode");
    {
        // 32-byte key
        std::vector<uint8_t> key = {
            0x60,0x3d,0xeb,0x10,0x15,0xca,0x71,0xbe,
            0x2b,0x73,0xae,0xf0,0x85,0x7d,0x77,0x81,
            0x1f,0x35,0x2c,0x07,0x3b,0x61,0x08,0xd7,
            0x2d,0x98,0x10,0xa3,0x09,0x14,0xdf,0xf4
        };
        std::vector<uint8_t> iv = {
            0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,
            0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f
        };

        // NIST test vector plaintext
        std::vector<uint8_t> plaintext = {
            0x6b,0xc1,0xbe,0xe2,0x2e,0x40,0x9f,0x96,
            0xe9,0x3d,0x7e,0x11,0x73,0x93,0x17,0x2a
        };

        AES aes(key);
        auto ciphertext = aes.encryptCBC(plaintext, iv);
        auto decrypted  = aes.decryptCBC(ciphertext, iv);

        std::cout << "Key (hex) : " << AES::toHex(key) << "\n";
        std::cout << "IV  (hex) : " << AES::toHex(iv) << "\n";
        std::cout << "Plaintext : " << AES::toHex(plaintext) << "\n";
        std::cout << "Ciphertext: " << AES::toHex(ciphertext) << "\n";
        std::cout << "Decrypted : " << AES::toHex(decrypted) << "\n";
        std::cout << "Match     : " << (plaintext == decrypted ? "YES ✓" : "NO ✗") << "\n";
    }

    // ---- Single Block Test (AES-128, NIST FIPS 197 Appendix B) ----
    printSection("NIST FIPS 197 - Known Answer Test (AES-128 Single Block)");
    {
        std::vector<uint8_t> key = {
            0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,
            0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c
        };
        std::vector<uint8_t> pt = {
            0x32,0x43,0xf6,0xa8,0x88,0x5a,0x30,0x8d,
            0x31,0x31,0x98,0xa2,0xe0,0x37,0x07,0x34
        };
        std::vector<uint8_t> expected_ct = {
            0x39,0x25,0x84,0x1d,0x02,0xdc,0x09,0xfb,
            0xdc,0x11,0x85,0x97,0x19,0x6a,0x0b,0x32
        };

        AES aes(key);
        auto ct = aes.encryptBlock(pt);
        auto dec = aes.decryptBlock(ct);

        std::cout << "Key      : " << AES::toHex(key) << "\n";
        std::cout << "Plain    : " << AES::toHex(pt) << "\n";
        std::cout << "Expected : " << AES::toHex(expected_ct) << "\n";
        std::cout << "Got      : " << AES::toHex(ct) << "\n";
        std::cout << "NIST OK  : " << (ct == expected_ct ? "YES ✓" : "NO ✗") << "\n";
        std::cout << "Decrypt  : " << (dec == pt ? "YES ✓" : "NO ✗") << "\n";
    }

    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "  All tests complete.\n";
    std::cout << std::string(60, '=') << "\n\n";

    return 0;
}