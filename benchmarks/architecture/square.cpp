#include <cstdio>
static bool prime(int n) {
    if (n < 2) { return false; }
    if (n % 2 == 0) { return n == 2; }
    if (n % 3 == 0) { return n == 3; }
    if (n % 5 == 0) { return n == 5; }
    if (n < 49) { return true; }
    int d = 7;
    while (d * d <= n) {
        if (n % (d + 0) == 0 || n % (d + 4) == 0 || n % (d + 6) == 0 || n % (d + 10) == 0 || n % (d + 12) == 0 || n % (d + 16) == 0 || n % (d + 22) == 0 || n % (d + 24) == 0) { return false; }
        d += 30;
    }
    return true;
}
int main() {
    int count = 0;
    for (int n = 0; n < 1000000; ++n)
        if (prime(n)) ++count;
    std::printf("%d\n", count);
}
