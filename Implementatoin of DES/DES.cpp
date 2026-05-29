
#include <bits/stdc++.h>
using namespace std;


int IP[64] = {
    58,50,42,34,26,18,10,2,
    60,52,44,36,28,20,12,4,
    62,54,46,38,30,22,14,6,
    64,56,48,40,32,24,16,8,
    57,49,41,33,25,17, 9,1,
    59,51,43,35,27,19,11,3,
    61,53,45,37,29,21,13,5,
    63,55,47,39,31,23,15,7
};


int IP_INV[64] = {
    40,8,48,16,56,24,64,32,
    39,7,47,15,55,23,63,31,
    38,6,46,14,54,22,62,30,
    37,5,45,13,53,21,61,29,
    36,4,44,12,52,20,60,28,
    35,3,43,11,51,19,59,27,
    34,2,42,10,50,18,58,26,
    33,1,41, 9,49,17,57,25
};

//  Expansion table (E) 
int E[48] = {
    32, 1, 2, 3, 4, 5,
     4, 5, 6, 7, 8, 9,
     8, 9,10,11,12,13,
    12,13,14,15,16,17,
    16,17,18,19,20,21,
    20,21,22,23,24,25,
    24,25,26,27,28,29,
    28,29,30,31,32, 1
};

//  Permutation table (P)
int P[32] = {
    16, 7,20,21,29,12,28,17,
     1,15,23,26, 5,18,31,10,
     2, 8,24,14,32,27, 3, 9,
    19,13,30, 6,22,11, 4,25
};


int PC1[56] = {
    57,49,41,33,25,17, 9,
     1,58,50,42,34,26,18,
    10, 2,59,51,43,35,27,
    19,11, 3,60,52,44,36,
    63,55,47,39,31,23,15,
     7,62,54,46,38,30,22,
    14, 6,61,53,45,37,29,
    21,13, 5,28,20,12, 4
};


int PC2[48] = {
    14,17,11,24, 1, 5, 3,28,
    15, 6,21,10,23,19,12, 4,
    26, 8,16, 7,27,20,13, 2,
    41,52,31,37,47,55,30,40,
    51,45,33,48,44,49,39,56,
    34,53,46,42,50,36,29,32
};


int SHIFTS[16] = {
    1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1
};

int SBOX[8][4][16] = {
    // S1
    {{14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7},
     {0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8},
     {4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0},
     {15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13}},
    // S2
    {{15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10},
     {3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5},
     {0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15},
     {13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9}},
    // S3
    {{10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8},
     {13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1},
     {13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7},
     {1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12}},
    // S4
    {{7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15},
     {13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9},
     {10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4},
     {3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14}},
    // S5
    {{2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9},
     {14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6},
     {4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14},
     {11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3}},
    // S6
    {{12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11},
     {10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8},
     {9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6},
     {4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13}},
    // S7
    {{4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1},
     {13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6},
     {1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2},
     {6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12}},
    // S8
    {{13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7},
     {1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2},
     {7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8},
     {2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11}}
};

 
bitset<64> hexToBitset64(const string& hex) {
    bitset<64> bits;
    int pos = 63;                         
    for (char c : hex) {                   
        int val = stoi(string(1, c), nullptr, 16); 
        for (int i = 3; i >= 0; i--) {    
            bits[pos--] = (val >> i) & 1; 
        }
    }
    return bits;
}


string bitset64ToHex(const bitset<64>& bits) {
    string hex = "";
    for (int i = 63; i >= 0; i -= 4) {    
        int val = 0;
        for (int j = 3; j >= 0; j--) {   
            val = (val << 1) | bits[i - (3 - j)];
        }
        //num to hex char
        hex += (char)(val < 10 ? '0' + val : 'A' + val - 10);
    }
    return hex;
}

bitset<64> permute(const bitset<64>& input, const int* table, int n) {
    bitset<64> output;
    for (int i = 0; i < n; i++) {

        output[63 - i] = input[64 - table[i]];
    }
    return output;
}


bitset<64> leftShift28(const bitset<64>& key, int shifts) {
    bitset<64> result;
    for (int i = 0; i < 28; i++) {
        // (i + shifts) % 28
        result[63 - i] = key[63 - ((i + shifts) % 28)];
    }
    return result;
}
 

vector<bitset<48>> generateSubkeys(const bitset<64>& key) {

   
    bitset<64> permKey = permute(key, PC1, 56);

    bitset<64> C, D;
    for (int i = 0; i < 28; i++) {
        C[63 - i] = permKey[63 - i];        
        D[63 - i] = permKey[63 - 28 - i];   
    }

    vector<bitset<48>> subkeys(16);

    // For each of the 16 rounds:
    for (int round = 0; round < 16; round++) {

        C = leftShift28(C, SHIFTS[round]);
        D = leftShift28(D, SHIFTS[round]);

        // Combine C and D into one 56-bit 
        bitset<64> CD;
        for (int i = 0; i < 28; i++) {
            CD[63 - i]      = C[63 - i];   
            CD[63 - 28 - i] = D[63 - i];   
        }

       
        bitset<64> subkey64 = permute(CD, PC2, 48);
        for (int i = 0; i < 48; i++) {
            subkeys[round][47 - i] = subkey64[63 - i];  // copy top 48 bits
        }
    }
    return subkeys;
}


bitset<32> feistel(const bitset<32>& R, const bitset<48>& K) {

   
    bitset<64> R64;
    for (int i = 0; i < 32; i++)
        R64[63 - i] = R[31 - i];            

    bitset<64> expanded64 = permute(R64, E, 48);

   
    bitset<48> expanded;
    for (int i = 0; i < 48; i++)
        expanded[47 - i] = expanded64[63 - i];

    
    bitset<48> xored = expanded ^ K;
   

    
    bitset<32> sboxOut;
    for (int i = 0; i < 8; i++) {                  

     
        int b[6];
        for (int j = 0; j < 6; j++)
            b[j] = xored[47 - (i * 6 + j)];        // 1 bit at a time

      
        int row = b[0] * 2 + b[5];

      
        int col = b[1] * 8 + b[2] * 4 + b[3] * 2 + b[4];

        int val = SBOX[i][row][col];

        for (int j = 0; j < 4; j++)
            sboxOut[31 - (i * 4 + j)] = (val >> (3 - j)) & 1;
    }

   
    bitset<64> sbox64;
    for (int i = 0; i < 32; i++)
        sbox64[63 - i] = sboxOut[31 - i];          

    bitset<64> perm64 = permute(sbox64, P, 32);

    bitset<32> result;
    for (int i = 0; i < 32; i++)
        result[31 - i] = perm64[63 - i];           

    return result;
}

// STEP 5 – MAIN DES ENCRYPT / DECRYPT FUNCTION
bitset<64> des(const bitset<64>& plaintext, const bitset<64>& key, bool encrypt) {

    
    vector<bitset<48>> subkeys = generateSubkeys(key);

    // apply inital permutation
    bitset<64> permText = permute(plaintext, IP, 64);

    bitset<32> L, R;
    for (int i = 0; i < 32; i++) {
        L[31 - i] = permText[63 - i];       
        R[31 - i] = permText[63 - 32 - i];  
    }

    for (int round = 0; round < 16; round++) {

        int keyIndex = encrypt ? round : (15 - round);

        bitset<32> newR = L ^ feistel(R, subkeys[keyIndex]);
        L = R;       
        R = newR;    
    }

 
    bitset<64> combined;
    for (int i = 0; i < 32; i++) {
        combined[63 - i]      = R[31 - i];  
        combined[63 - 32 - i] = L[31 - i];  
    }

    // apply inverse permuation.
    bitset<64> ciphertext = permute(combined, IP_INV, 64);

    return ciphertext;
}

// STEP 6 – MAIN  
int main() {

    cout << "    DES Encryption / Decryption    " << endl << endl;

    string hexKey;

    cout << "Enter 64-bit key in HEX (16 chars): ";
    cin >> hexKey;

    if (hexKey.size() != 16) {
        cout << "ERROR: Key must be exactly 16 hex characters!" << endl;
        return 1;
    }

    bitset<64> key = hexToBitset64(hexKey);

    int check;

    cout << "\nEnter 1 for Encryption" << endl;
    cout << "Enter 0 for Decryption" << endl;
    cin >> check;

    //  ENCRYPTION
    if(check == 1) {

        string hexPlain;

        cout << "\nEnter Plaintext in HEX: ";
        cin >> hexPlain;

        
        while(hexPlain.size() % 16 != 0) {
            hexPlain += "0";
        }

        string finalCipher = "";

        
        for(int i = 0; i < hexPlain.size(); i += 16) {

            string block = hexPlain.substr(i, 16);

            bitset<64> plaintext = hexToBitset64(block);

            bitset<64> ciphertext =  des(plaintext, key, true);

            finalCipher +=  bitset64ToHex(ciphertext);
        }

        cout << "\nEncrypted Ciphertext:\n"
             << finalCipher << endl;
    }

    //  DECRYPT 
    else if(check == 0) {

        string fullCipher;

        cout << "\nEnter Ciphertext in HEX: ";
        cin >> fullCipher;

        if(fullCipher.size() % 16 != 0) {
            cout << "ERROR: Ciphertext length must be multiple of 16!" << endl;
            return 1;
        }

        string finalPlain = "";

        for(int i = 0; i < fullCipher.size(); i += 16) {

            string block = fullCipher.substr(i, 16);

            bitset<64> cipher =  hexToBitset64(block);

            bitset<64> decrypted = des(cipher, key, false);

            finalPlain += bitset64ToHex(decrypted);
        }

        cout << "\nDecrypted Text:\n" << finalPlain << endl;
    }

    else {
        cout << "Invalid Input!!" << endl;
    }

    return 0;
}