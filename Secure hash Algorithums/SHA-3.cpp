#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstring>
#include <vector>

using namespace std;

class SHA3_256 {
private:
    static constexpr int RATE = 136; // 1088 bits
    uint64_t state[25] = {0};

    static inline uint64_t ROTL64(uint64_t x, int n) {
        return (x << n) | (x >> (64 - n));
    }

    static const uint64_t roundConstants[24];

    static const int rotationOffsets[25];

    void keccakF() {
        for (int round = 0; round < 24; round++) {

            // Theta
            uint64_t C[5], D[5];

            for (int x = 0; x < 5; x++) {
                C[x] = state[x] ^ state[x + 5] ^
                       state[x + 10] ^ state[x + 15] ^
                       state[x + 20];
            }

            for (int x = 0; x < 5; x++) {
                D[x] = C[(x + 4) % 5] ^
                       ROTL64(C[(x + 1) % 5], 1);
            }

            for (int x = 0; x < 5; x++) {
                for (int y = 0; y < 5; y++) {
                    state[x + 5 * y] ^= D[x];
                }
            }

            // Rho + Pi
            uint64_t B[25];

            for (int x = 0; x < 5; x++) {
                for (int y = 0; y < 5; y++) {

                    int idx = x + 5 * y;

                    int newX = y;
                    int newY = (2 * x + 3 * y) % 5;

                    B[newX + 5 * newY] =
                        ROTL64(state[idx],
                               rotationOffsets[idx]);
                }
            }

            // Chi
            for (int y = 0; y < 5; y++) {

                uint64_t row[5];

                for (int x = 0; x < 5; x++)
                    row[x] = B[x + 5 * y];

                for (int x = 0; x < 5; x++) {
                    state[x + 5 * y] =
                        row[x] ^
                        ((~row[(x + 1) % 5]) &
                          row[(x + 2) % 5]);
                }
            }

            // Iota
            state[0] ^= roundConstants[round];
        }
    }

public:

    string hash(const string& input) {

        memset(state, 0, sizeof(state));

        vector<uint8_t> msg(input.begin(), input.end());

        // SHA3 padding
        msg.push_back(0x06);

        while ((msg.size() % RATE) != RATE - 1)
            msg.push_back(0x00);

        msg.push_back(0x80);

        // Absorb
        for (size_t offset = 0; offset < msg.size(); offset += RATE) {

            for (int i = 0; i < RATE / 8; i++) {

                uint64_t lane = 0;

                for (int b = 0; b < 8; b++) {
                    lane |=
                        (uint64_t)msg[offset + i * 8 + b]
                        << (8 * b);
                }

                state[i] ^= lane;
            }

            keccakF();
        }

        // Squeeze 256 bits
        uint8_t digest[32];

        for (int i = 0; i < 32; i++) {
            digest[i] =
                (state[i / 8] >> (8 * (i % 8))) & 0xFF;
        }

        stringstream ss;

        for (int i = 0; i < 32; i++) {
            ss << hex
               << setw(2)
               << setfill('0')
               << (int)digest[i];
        }

        return ss.str();
    }
};

const uint64_t SHA3_256::roundConstants[24] = {
    0x0000000000000001ULL,
    0x0000000000008082ULL,
    0x800000000000808AULL,
    0x8000000080008000ULL,
    0x000000000000808BULL,
    0x0000000080000001ULL,
    0x8000000080008081ULL,
    0x8000000000008009ULL,
    0x000000000000008AULL,
    0x0000000000000088ULL,
    0x0000000080008009ULL,
    0x000000008000000AULL,
    0x000000008000808BULL,
    0x800000000000008BULL,
    0x8000000000008089ULL,
    0x8000000000008003ULL,
    0x8000000000008002ULL,
    0x8000000000000080ULL,
    0x000000000000800AULL,
    0x800000008000000AULL,
    0x8000000080008081ULL,
    0x8000000000008080ULL,
    0x0000000080000001ULL,
    0x8000000080008008ULL
};

const int SHA3_256::rotationOffsets[25] = {
     0,  1, 62, 28, 27,
    36, 44,  6, 55, 20,
     3, 10, 43, 25, 39,
    41, 45, 15, 21,  8,
    18,  2, 61, 56, 14
};

int main() {

    SHA3_256 sha3;

    string message;

    cout << "Enter message: ";
    getline(cin, message);

    cout << "\nSHA3-256 Hash:\n";
    cout << sha3.hash(message) << endl;

    return 0;
}