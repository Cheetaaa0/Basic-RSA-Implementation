#include <stdio.h>

int min(int a, int b);
int gcd(int a, int b);
int prime(int n);
int totient(int p, int q);
int choose_e(int phi);
int mod_inverse(int e, int phi);
long long modExp(long long base, long long exp, long long mod);

//Basic RSA Implementation

//ENCRYPTING ONLY NUMBERS

/*int main(){             

    int p,q,n,phi,e,d;
    int message, cipher, decrypted;

    printf("Enter prime number p: ");
    scanf("%d",&p);

    if(prime(p)==0){
        printf("p is not prime\n");
        return 0;
    }

    printf("Enter prime number q: ");
    scanf("%d",&q);

    if(prime(q)==0){
        printf("q is not prime\n");
        return 0;
    }

    n = p*q;

    phi = totient(p,q);

    e = choose_e(phi);

    d = mod_inverse(e,phi);

    printf("\nPublic Key (e,n): (%d,%d)\n",e,n);
    printf("Private Key (d,n): (%d,%d)\n",d,n);

    printf("\nEnter message (number < %d): ",n);
    scanf("%d",&message);

    cipher = modExp(message,e,n);

    printf("Encrypted message: %d\n",cipher);

    decrypted = modExp(cipher,d,n);

    printf("Decrypted message: %d\n",decrypted);

    return 0;
}*/

//ENCRYPTING TEXTS

/*int main(){

    int p,q,n,phi,e,d;

    char message[100];       // boxes to store letters
    int encrypted[100];      // boxes to store encrypted numbers

    printf("Enter prime number p: ");
    scanf("%d",&p);

    if(prime(p)==0){
        printf("p is not prime\n");
        return 0;
    }

    printf("Enter prime number q: ");
    scanf("%d",&q);

    if(prime(q)==0){
        printf("q is not prime\n");
        return 0;
    }

    n = p*q;

    phi = totient(p,q);

    e = choose_e(phi);

    d = mod_inverse(e,phi);

    printf("\nPublic Key (e,n): (%d,%d)\n",e,n);
    printf("Private Key (d,n): (%d,%d)\n",d,n);

    printf("\nEnter message (CAPS only): ");
    scanf("%s", message);

    // ENCRYPTION
    printf("Encrypted message: ");
    for(int i = 0; message[i] != '\0'; i++)
    {
        int m = message[i] - 'A';

        encrypted[i] = modExp(m,e,n);

        printf("%d ", encrypted[i]);
    }

    // DECRYPTION
    printf("\nDecrypted message: ");
    for(int i = 0; message[i] != '\0'; i++)
    {
        int decrypted = modExp(encrypted[i],d,n);

        char letter = decrypted + 'A';

        printf("%c", letter);
    }

    return 0;
}*/

//ENCRYPTING FULL SENTENCES

int main(){

    int p,q,n,phi,e,d;

    char message[200];
    int encrypted[200];

    printf("Enter prime number p: ");
    scanf("%d",&p);

    if(prime(p)==0){
        printf("p is not prime\n");
        return 0;
    }

    printf("Enter prime number q: ");
    scanf("%d",&q);

    if(prime(q)==0){
        printf("q is not prime\n");
        return 0;
    }

    n = p*q;
    phi = totient(p,q);

    e = choose_e(phi);
    d = mod_inverse(e,phi);

    printf("\nPublic Key (e,n): (%d,%d)\n",e,n);
    printf("Private Key (d,n): (%d,%d)\n",d,n);

    printf("\nEnter full message: ");
    scanf(" %[^\n]", message);

    // ENCRYPTION
    printf("Encrypted message: ");
    for(int i = 0; message[i] != '\0'; i++)
    {
        int m = message[i];  // ASCII value

        encrypted[i] = modExp(m,e,n);

        printf("%d", encrypted[i]);
    }

    // DECRYPTION
    printf("\nDecrypted message: ");
    for(int i = 0; message[i] != '\0'; i++)
    {
        int decrypted = modExp(encrypted[i],d,n);

        char letter = decrypted;

        printf("%c", letter);
    }

    return 0;
}

int min(int a, int b){
    if (a>b){
        return b;
    }
    else {
        return a;
    }
    return 0;
}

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

int prime(int n)
{
    if (n <= 1)
        return 0;

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int totient(int p, int q){
    int phi;
    phi = (p - 1) * (q - 1);
    return phi;
}

int choose_e(int phi){
    int e;

    for (e = 2; e < phi; e++)
    {
        if (gcd(e, phi) == 1)
        {
            return e;
        }
    }

    return -1;
}

int mod_inverse(int e, int phi)
{
    int t = 0;
    int newt = 1;

    int r = phi;
    int newr = e;

    while(newr != 0)
    {
        int quotient = r / newr;

        int temp = newt;
        newt = t - quotient * newt;
        t = temp;

        temp = newr;
        newr = r - quotient * newr;
        r = temp;
    }

    if(r > 1)
        return -1;

    if(t < 0)
        t = t + phi;

    return t;
}

long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;

    base = base % mod;

    while (exp > 0) {

        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }

        base = (base * base) % mod;

        exp = exp / 2;
    }

    return result;
}
