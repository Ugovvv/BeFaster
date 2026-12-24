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

#include <algorithm>
#include <thread>

static int stripe(int worker) {
    int count = 0;
    for (int begin = worker * 2048; begin < 1000000; begin += 8192)
        for (int i = begin; i < std::min(begin + 2048, 1000000); ++i)
            count += prime(i);
    return count;
}
int main() {
    int sums[4];
    std::thread threads[3];
    for (int i = 1; i < 4; ++i)
        threads[i-1] = std::thread([&,i] { sums[i] = stripe(i); });
    sums[0] = stripe(0);
    for (auto &t : threads) t.join();
    std::printf("%d\n", sums[0] + sums[1] + sums[2] + sums[3]);
}
