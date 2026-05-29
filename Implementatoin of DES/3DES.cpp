#include <iostream>
#include <string>
#include <vector>
#include <bitset>
#include <algorithm>

using namespace std;

int IP[] = {
58,50,42,34,26,18,10,2,
60,52,44,36,28,20,12,4,
62,54,46,38,30,22,14,6,
64,56,48,40,32,24,16,8,
57,49,41,33,25,17,9,1,
59,51,43,35,27,19,11,3,
61,53,45,37,29,21,13,5,
63,55,47,39,31,23,15,7
};

int FP[] = {
40,8,48,16,56,24,64,32,
39,7,47,15,55,23,63,31,
38,6,46,14,54,22,62,30,
37,5,45,13,53,21,61,29,
36,4,44,12,52,20,60,28,
35,3,43,11,51,19,59,27,
34,2,42,10,50,18,58,26,
33,1,41,9,49,17,57,25
};

int E[] = {
32,1,2,3,4,5,
4,5,6,7,8,9,
8,9,10,11,12,13,
12,13,14,15,16,17,
16,17,18,19,20,21,
20,21,22,23,24,25,
24,25,26,27,28,29,
28,29,30,31,32,1
};

int P[] = {
16,7,20,21,
29,12,28,17,
1,15,23,26,
5,18,31,10,
2,8,24,14,
32,27,3,9,
19,13,30,6,
22,11,4,25
};

int PC1[] = {
57,49,41,33,25,17,9,
1,58,50,42,34,26,18,
10,2,59,51,43,35,27,
19,11,3,60,52,44,36,
63,55,47,39,31,23,15,
7,62,54,46,38,30,22,
14,6,61,53,45,37,29,
21,13,5,28,20,12,4
};

int PC2[] = {
14,17,11,24,1,5,
3,28,15,6,21,10,
23,19,12,4,26,8,
16,7,27,20,13,2,
41,52,31,37,47,55,
30,40,51,45,33,48,
44,49,39,56,34,53,
46,42,50,36,29,32
};

int SHIFTS[] = {
1,1,2,2,
2,2,2,2,
1,2,2,2,
2,2,2,1
};

int SBOX[8][4][16] = {

{
{14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7},
{0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8},
{4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0},
{15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13}
},

{
{15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10},
{3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5},
{0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15},
{13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9}
},

{
{10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8},
{13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1},
{13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7},
{1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12}
},

{
{7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15},
{13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9},
{10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4},
{3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14}
},

{
{2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9},
{14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6},
{4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14},
{11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3}
},

{
{12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11},
{10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8},
{9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6},
{4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13}
},

{
{4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1},
{13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6},
{1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2},
{6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12}
},

{
{13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7},
{1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2},
{7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8},
{2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11}
}

};

string XOR(string a, string b)
{
    string result = "";

    for(int i=0;i<a.size();i++)
    {
        result += (a[i]==b[i]) ? '0' : '1';
    }

    return result;
}

string permute(string input, int table[], int size)
{
    string output = "";

    for(int i=0;i<size;i++)
    {
        output += input[table[i]-1];
    }

    return output;
}

string leftShift(string input, int shifts)
{
    rotate(input.begin(), input.begin()+shifts, input.end());

    return input;
}

string hexToBinary(string hex)
{
    string binary = "";

    for(char c : hex)
    {
        switch(toupper(c))
        {
            case '0': binary += "0000"; break;
            case '1': binary += "0001"; break;
            case '2': binary += "0010"; break;
            case '3': binary += "0011"; break;
            case '4': binary += "0100"; break;
            case '5': binary += "0101"; break;
            case '6': binary += "0110"; break;
            case '7': binary += "0111"; break;
            case '8': binary += "1000"; break;
            case '9': binary += "1001"; break;
            case 'A': binary += "1010"; break;
            case 'B': binary += "1011"; break;
            case 'C': binary += "1100"; break;
            case 'D': binary += "1101"; break;
            case 'E': binary += "1110"; break;
            case 'F': binary += "1111"; break;
        }
    }

    return binary;
}

string binaryToHex(string binary)
{
    string hex = "";

    for(int i=0;i<binary.size();i+=4)
    {
        string bits = binary.substr(i,4);

        if(bits=="0000") hex+='0';
        else if(bits=="0001") hex+='1';
        else if(bits=="0010") hex+='2';
        else if(bits=="0011") hex+='3';
        else if(bits=="0100") hex+='4';
        else if(bits=="0101") hex+='5';
        else if(bits=="0110") hex+='6';
        else if(bits=="0111") hex+='7';
        else if(bits=="1000") hex+='8';
        else if(bits=="1001") hex+='9';
        else if(bits=="1010") hex+='A';
        else if(bits=="1011") hex+='B';
        else if(bits=="1100") hex+='C';
        else if(bits=="1101") hex+='D';
        else if(bits=="1110") hex+='E';
        else if(bits=="1111") hex+='F';
    }

    return hex;
}

vector<string> generateKeys(string key)
{
    vector<string> roundKeys;

    key = permute(key, PC1, 56);

    string left = key.substr(0,28);
    string right = key.substr(28,28);

    for(int i=0;i<16;i++)
    {
        left = leftShift(left, SHIFTS[i]);
        right = leftShift(right, SHIFTS[i]);

        string combined = left + right;

        string roundKey = permute(combined, PC2, 48);

        roundKeys.push_back(roundKey);
    }

    return roundKeys;
}

string sbox(string input)
{
    string output="";

    for(int i=0;i<8;i++)
    {
        string block=input.substr(i*6,6);

        int row=(block[0]-'0')*2 + (block[5]-'0');

        int col=
        (block[1]-'0')*8 +
        (block[2]-'0')*4 +
        (block[3]-'0')*2 +
        (block[4]-'0');

        int value=SBOX[i][row][col];

        output += bitset<4>(value).to_string();
    }

    return output;
}

string DES(string plaintext, vector<string> keys, bool encrypt)
{
    plaintext = permute(plaintext, IP, 64);

    string left = plaintext.substr(0,32);
    string right = plaintext.substr(32,32);

    for(int i=0;i<16;i++)
    {
        string expanded = permute(right, E, 48);

        string roundKey =
        encrypt ? keys[i] : keys[15-i];

        string xored = XOR(expanded, roundKey);

        string sboxed = sbox(xored);

        string permuted = permute(sboxed, P, 32);

        string newRight = XOR(left, permuted);

        left = right;
        right = newRight;
    }

    string combined = right + left;

    return permute(combined, FP, 64);
}

string TripleDES_Encrypt(
string plaintext,
vector<string> k1,
vector<string> k2,
vector<string> k3)
{
    string step1 = DES(plaintext,k1,true);

    string step2 = DES(step1,k2,false);

    string step3 = DES(step2,k3,true);

    return step3;
}

string TripleDES_Decrypt(
string ciphertext,
vector<string> k1,
vector<string> k2,
vector<string> k3)
{
    string step1 = DES(ciphertext,k3,false);

    string step2 = DES(step1,k2,true);

    string step3 = DES(step2,k1,false);

    return step3;
}

int main()
{
    int choice;

    cout << "1. Encrypt" << endl;
    cout << "0. Decrypt" << endl;

    cout << "Enter Choice: ";
    cin >> choice;

    cin.ignore();

    string inputText;

    string key1,key2,key3;

    cout << "\nEnter Key1 (16 HEX digits): ";
    cin >> key1;

    cout << "Enter Key2 (16 HEX digits): ";
    cin >> key2;

    cout << "Enter Key3 (16 HEX digits): ";
    cin >> key3;

    cin.ignore();

    vector<string> k1 = generateKeys(hexToBinary(key1));
    vector<string> k2 = generateKeys(hexToBinary(key2));
    vector<string> k3 = generateKeys(hexToBinary(key3));

    if(choice == 1)
    {
        cout << "\nEnter Plaintext: ";

        getline(cin,inputText);

        string binaryText = "";

        for(char c : inputText)
        {
            binaryText += bitset<8>(c).to_string();
        }

        while(binaryText.size() % 64 != 0)
        {
            binaryText += "00000000";
        }

        string finalCipherBinary = "";

        for(int i = 0; i < binaryText.size(); i += 64)
        {
            string block = binaryText.substr(i,64);

            string cipherBlock =
            TripleDES_Encrypt(block,k1,k2,k3);

            finalCipherBinary += cipherBlock;
        }

        string cipherHex = binaryToHex(finalCipherBinary);

        cout << "\nCiphertext (HEX):" << endl;
        cout << cipherHex << endl;
    }

    else if(choice == 0)
    {
        cout << "\nEnter Ciphertext (HEX): ";

        getline(cin,inputText);

        string binaryCipher = hexToBinary(inputText);

        string finalPlainBinary = "";

        for(int i = 0; i < binaryCipher.size(); i += 64)
        {
            string block = binaryCipher.substr(i,64);

            string plainBlock =
            TripleDES_Decrypt(block,k1,k2,k3);

            finalPlainBinary += plainBlock;
        }

        string plaintext = "";

        for(int i = 0; i < finalPlainBinary.size(); i += 8)
        {
            string byte = finalPlainBinary.substr(i,8);

            char c = char(bitset<8>(byte).to_ulong());

            plaintext += c;
        }

        cout << "\nRecovered Plaintext:" << endl;
        cout << plaintext << endl;
    }

    else
    {
        cout << "\nInvalid Choice!" << endl;
    }

    return 0;
}