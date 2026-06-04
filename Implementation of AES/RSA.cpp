#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Function to check prime number
bool isPrime(int n)
{
    if (n <= 1)
        return false;

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return false;
    }

    return true;
}

// Function to calculate GCD
int gcd(int a, int b)
{
    while (b != 0)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

// Function for modular exponentiation
long long modPower(long long base, long long exp, long long mod)
{
    long long result = 1;

    while (exp > 0)
    {
        if (exp % 2 == 1)
        {
            result = (result * base) % mod;
        }

        base = (base * base) % mod;
        exp = exp / 2;
    }

    return result;
}

// Function to find modular inverse
int modInverse(int e, int phi)
{
    for (int d = 1; d < phi; d++)
    {
        if ((e * d) % phi == 1)
        {
            return d;
        }
    }

    return -1;
}

int main()
{
    int p, q;

    // Input p
    cout << "Enter first prime number (p): ";
    cin >> p;

    if (!isPrime(p))
    {
        cout << "ERROR: " << p << " is not a prime number." << endl;
        return 0;
    }

    // Input q
    cout << "Enter second prime number (q): ";
    cin >> q;

    if (!isPrime(q))
    {
        cout << "ERROR: " << q << " is not a prime number." << endl;
        return 0;
    }

    // RSA calculations
    int n = p * q;
    int phi = (p - 1) * (q - 1);

    // Find e
    int e;

    for (e = 2; e < phi; e++)
    {
        if (gcd(e, phi) == 1)
        {
            break;
        }
    }

    // Find d
    int d = modInverse(e, phi);

    // Display keys
    cout << "\n===== RSA KEY GENERATION =====" << endl;

    cout << "Public Key (e, n) = (" << e << ", " << n << ")" << endl;

    cout << "Private Key (d, n) = (" << d << ", " << n << ")" << endl;

    // Choice
    int choice;

    cout << "\n1. Encryption";
    cout << "\n2. Decryption";
    cout << "\nEnter your choice: ";
    cin >> choice;

    cin.ignore();

    // ENCRYPTION
    if (choice == 1)
    {
        string message;

        cout << "\nEnter plaintext message: ";
        getline(cin, message);

        cout << "\nEncrypted Ciphertext:\n";

        for (char ch : message)
        {
            long long cipher = modPower((int)ch, e, n);
            cout << cipher << " ";
        }

        cout << endl;
    }

    // DECRYPTION
    else if (choice == 2)
    {
        int size;

        cout << "\nEnter number of encrypted values: ";
        cin >> size;

        vector<long long> encrypted(size);

        cout << "Enter encrypted values:\n";

        for (int i = 0; i < size; i++)
        {
            cin >> encrypted[i];
        }

        string decryptedMessage = "";

        for (long long val : encrypted)
        {
            char ch = (char)modPower(val, d, n);
            decryptedMessage += ch;
        }

        cout << "\nDecrypted Message: " << decryptedMessage << endl;
    }

    else
    {
        cout << "Invalid Choice." << endl;
    }

    return 0;
}





/*
Why RSA Is Secure

RSA security depends on:

Factorization Problem

Given:

n = p × q

It is easy to multiply primes.

But extremely difficult to find:

p and q from n

when numbers are very large (2048-bit).
*/