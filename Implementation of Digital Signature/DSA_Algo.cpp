#include <iostream>
#include <string>

using namespace std;

class DSA
{

private:
    long long p, q, g;
    long long x; // Private Key
    long long y; // Public Key

    // Modular Exponentiation
    long long modExp(long long base,
                     long long exp,
                     long long mod)
    {

        long long result = 1;

        base %= mod;

        while (exp > 0)
        {

            if (exp % 2 == 1)
                result = (result * base) % mod;

            exp >>= 1;

            base = (base * base) % mod;
        }

        return result;
    }

    // GCD Function
    long long gcd(long long a,
                  long long b)
    {

        while (b != 0)
        {

            long long temp = b;

            b = a % b;

            a = temp;
        }

        return a;
    }

    // Modular Inverse
    long long modInverse(long long a,
                         long long m)
    {

        long long m0 = m;
        long long y = 0;
        long long x = 1;

        if (m == 1)
            return 0;

        while (a > 1)
        {

            long long q = a / m;

            long long t = m;

            m = a % m;
            a = t;

            t = y;

            y = x - q * y;
            x = t;
        }

        if (x < 0)
            x += m0;

        return x;
    }

    // Simple Hash Function
    long long simpleHash(string message)
    {

        long long hash = 0;

        for (char ch : message)
        {

            hash =
                (hash * 31 + ch) % 1000000007;
        }

        return hash;
    }

public:
    // Input Parameters
    void inputParameters()
    {

        cout << "Enter prime number p ";
        cout << "(greater than q): ";

        cin >> p;

        cout << "Enter prime number q ";
        cout << "(prime divisor of p-1): ";

        cin >> q;

        // Condition Check
        if ((p - 1) % q != 0)
        {

            cout << "\nInvalid Input!";
            cout << "\nq must divide (p-1)\n";

            exit(0);
        }

        cout << "Enter generator g ";
        cout << "(1 < g < p): ";

        cin >> g;

        // Condition Check
        if (g <= 1 || g >= p)
        {

            cout << "\nInvalid Input!";
            cout << "\ng must satisfy: 1 < g < p\n";

            exit(0);
        }

        cout << "Enter private key x ";
        cout << "(1 < x < q): ";

        cin >> x;

        // Condition Check
        if (x <= 1 || x >= q)
        {

            cout << "\nInvalid Input!";
            cout << "\nx must satisfy: 1 < x < q\n";

            exit(0);
        }

        // Public Key
        y = modExp(g, x, p);

        cout << "\nPublic Key y = "
             << y << endl;
    }

    // Signature Generation
    pair<long long, long long>
    sign(string message)
    {

        long long hash =
            simpleHash(message);

        long long k;

        cout << "\nEnter random number k ";
        cout << "(1 < k < q ";
        cout << "and gcd(k,q)=1): ";

        cin >> k;

        // Condition Check
        if (k <= 1 || k >= q)
        {

            cout << "\nInvalid k!";
            cout << "\nk must satisfy: ";
            cout << "1 < k < q\n";

            exit(0);
        }

        // GCD Check
        if (gcd(k, q) != 1)
        {

            cout << "\nInvalid k!";
            cout << "\ngcd(k,q) must be 1\n";

            exit(0);
        }

        // r = (g^k mod p) mod q
        long long r =
            modExp(g, k, p) % q;

        // k inverse
        long long kInv =
            modInverse(k, q);

        // s = k^-1(H(m)+xr) mod q
        long long s =
            (kInv * (hash + x * r)) % q;

        cout << "\nHash Value = "
             << hash;

        cout << "\nGenerated Signature:";
        cout << "\nr = " << r;
        cout << "\ns = " << s << endl;

        return {r, s};
    }

    // Verification
    bool verify(string message,
                long long r,
                long long s)
    {

        long long hash =
            simpleHash(message);

        // w = s^-1 mod q
        long long w =
            modInverse(s, q);

        // u1 = H(m)w mod q
        long long u1 =
            (hash * w) % q;

        // u2 = rw mod q
        long long u2 =
            (r * w) % q;

        // v = ((g^u1 * y^u2)
        // mod p) mod q
        long long v =

            ((modExp(g, u1, p) *
              modExp(y, u2, p)) %
             p) %
            q;

        cout << "\nVerification Values:";

        cout << "\nw = " << w;
        cout << "\nu1 = " << u1;
        cout << "\nu2 = " << u2;
        cout << "\nv = " << v << endl;

        return (v == r);
    }
};

int main()
{

    DSA dsa;

    dsa.inputParameters();

    cin.ignore();

    string message;

    cout << "\nEnter message: ";

    getline(cin, message);

    // Generate Signature
    pair<long long, long long>
        signature =
            dsa.sign(message);

    // Verify Signature
    bool valid =
        dsa.verify(
            message,
            signature.first,
            signature.second);

    if (valid)

        cout << "\nSignature VERIFIED Successfully.\n";

    else

        cout << "\nSignature Verification FAILED.\n";

    return 0;
}


/*

Mathematical Equations Used

Public key:

y=g ^ x (mod p)
Signature:

r=(g^k (mod p)mod q)

s = k^−1 (H(m)+xr)mod q

Verification:

v=((g^u1 * y^u2)(mod p)mod q)
*/