#include <cstdio>
#include <span>
#include <vector>

static void merge_sort(std::span<int> xs, std::span<int> scratch) {
    const int n = static_cast<int>(xs.size());
    if (n < 2) return;
    const int mid = n / 2;
    merge_sort(xs.first(mid), scratch.first(mid));
    merge_sort(xs.subspan(mid), scratch.subspan(mid));
    int left = 0, right = mid;
    for (int i = 0; i < n; ++i) {
        if (right == n || (left < mid && xs[left] <= xs[right])) {
            scratch[i] = xs[left++];
        } else {
            scratch[i] = xs[right++];
        }
    }
    for (int i = 0; i < n; ++i) xs[i] = scratch[i];
}

int main() {
    const int n = 200000;
    std::vector<int> data(n), scratch(n);
    for (int i = 0; i < n; ++i) data[i] = i * 97 % 65521;
    merge_sort(data, scratch);
    int checksum = 0;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && data[i - 1] > data[i]) return 1;
        checksum = (checksum * 31 + data[i]) % 1000003;
    }
    std::printf("%d\n", checksum);
}
