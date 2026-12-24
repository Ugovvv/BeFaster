#include <cstdio>
#include <vector>

static void mark(std::vector<unsigned char>& composite) {
    const int limit = static_cast<int>(composite.size());
    for (int p = 2; p <= (limit - 1) / p; ++p) {
        if (!composite[p]) {
            for (int k = p * p; k < limit; k += p) composite[k] = 1;
        }
    }
}
int main() {
    std::vector<unsigned char> composite(1000000, 0);
    mark(composite);
    int count = 0;
    for (int i = 2; i < 1000000; ++i)
        if (!composite[i]) ++count;
    std::printf("%d\n", count);
}
