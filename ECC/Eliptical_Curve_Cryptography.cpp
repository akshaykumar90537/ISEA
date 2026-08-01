#include <iostream>
using namespace std;

struct Point {
    long long x, y;
    bool infinity;

    Point() : x(0), y(0), infinity(true) {}
    Point(long long x, long long y) : x(x), y(y), infinity(false) {}
};

class ECC {
private:
    long long a, p;

    long long mod(long long x) {                  // ECC works in a finite field.
        return ((x % p) + p) % p;
    }

    long long modInverse(long long n) {
        long long t = 0, newt = 1;
        long long r = p, newr = mod(n);

        while (newr != 0) {
            long long q = r / newr;

            long long temp = newt;
            newt = t - q * newt;
            t = temp;

            temp = newr;
            newr = r - q * newr;
            r = temp;
        }

        if (t < 0) t += p;
        return t;
    }

public:
    ECC(long long a, long long p) {
        this->a = a;
        this->p = p;
    }

    Point negate(Point P) {                   // It finds the negative (inverse) of a point.
        if (P.infinity) return P;
        return Point(P.x, mod(-P.y));           // because ECC works inside a finite field modulo p.
    }

    Point add(Point P, Point Q) {

        if (P.infinity) return Q;
        if (Q.infinity) return P;

        if (P.x == Q.x && mod(P.y + Q.y) == 0)
            return Point();

        long long lambda;

        if (P.x == Q.x && P.y == Q.y) {
            lambda = mod((3 * P.x * P.x + a) *
                         modInverse(2 * P.y));
        } else {
            lambda = mod((Q.y - P.y) *
                         modInverse(Q.x - P.x));          //(y2-y1)/(x2-x1);
        }

        long long xr = mod(lambda * lambda - P.x - Q.x);    //xr = lambda^2-x1-x2;
        long long yr = mod(lambda * (P.x - xr) - P.y);      //yr = lambda(x1-xr)-y1;

        return Point(xr, yr);
    }

    Point subtract(Point P, Point Q) {
        return add(P, negate(Q));
    }

    Point multiply(Point P, long long k) {

        Point result;

        while (k > 0) {

            if (k & 1)
                result = add(result, P);

            P = add(P, P);
            k >>= 1;
        }

        return result;
    }
};

int main() {

    long long a, p;

    cout << "Enter curve parameter a: ";
    cin >> a;

    cout << "Enter prime p: ";
    cin >> p;

    ECC ecc(a, p);

    long long gx, gy;

    cout << "\nEnter Generator Point G(x y): ";
    cin >> gx >> gy;

    Point G(gx, gy);

    long long dA, dB;

    cout << "\nEnter Private Key of A: ";
    cin >> dA;

    cout << "Enter Private Key of B: ";
    cin >> dB;

    Point PA = ecc.multiply(G, dA);
    Point PB = ecc.multiply(G, dB);

    cout << "\nPublic Key A = ("
         << PA.x << "," << PA.y << ")\n";

    cout << "Public Key B = ("
         << PB.x << "," << PB.y << ")\n";

    int choice;

    cout << "\n1. Encrypt";
    cout << "\n2. Decrypt";
    cout << "\nEnter Choice: ";
    cin >> choice;

    if(choice == 1) {

        long long mx, my;

        cout << "\nEnter Message Point Pm(x y): ";
        cin >> mx >> my;

        Point Pm(mx, my);

        long long k;

        cout << "Enter Random Integer k: ";
        cin >> k;

        Point C1 = ecc.multiply(G, k);

        Point kPB = ecc.multiply(PB, k);

        Point C2 = ecc.add(Pm, kPB);

        cout << "\n----- Cipher Text -----\n";

        cout << "C1 = ("
             << C1.x << "," << C1.y << ")\n";

        cout << "C2 = ("
             << C2.x << "," << C2.y << ")\n";
    }

    else if(choice == 2) {

        long long c1x,c1y,c2x,c2y;

        cout << "\nEnter C1(x y): ";
        cin >> c1x >> c1y;

        cout << "Enter C2(x y): ";
        cin >> c2x >> c2y;

        Point C1(c1x,c1y);
        Point C2(c2x,c2y);

        Point dBC1 = ecc.multiply(C1,dB);

        Point Pm = ecc.subtract(C2,dBC1);

        cout << "\nRecovered Message Point = ("
             << Pm.x << ","
             << Pm.y << ")\n";
    }

    else {
        cout << "Invalid Choice";
    }

    return 0;
}

















/*
In real ECC.

k is usually a very large random number.

For example, on the curve secp256k1:

k ≈ 256-bit random integer

Example:

k = 938475983475983475983475983475983475


Since we using a tiny curve (p = 97), values like:

k = 3
k = 7
k = 11
k = 15

are fine for demonstration.


Parameter	Meaning:-->
a =	Curve coefficient
p = Prime modulus (finite field)
G = Generator/Base point
dA = Private key of A
dB = Private key of B
PA = dA × G	Public key of A
PB = dB × G	Public key of B
Pm = Message point on the curve
k = Random ephemeral key
C1 = kG	First ciphertext point
C2 = Pm + kPB	Second ciphertext point

we are usin the Pm Message point on the curve but in the real wrold 
ECC firstly the input text messaget encoded on the curve and encrypte at curve points.

*/