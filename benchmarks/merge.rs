fn merge_sort(xs: &mut [i32], scratch: &mut [i32]) {
    let n = xs.len();
    if n < 2 {
        return;
    }
    let mid = n / 2;
    merge_sort(&mut xs[..mid], &mut scratch[..mid]);
    merge_sort(&mut xs[mid..], &mut scratch[mid..]);
    let (mut left, mut right) = (0, mid);
    for i in 0..n {
        if right == n || (left < mid && xs[left] <= xs[right]) {
            scratch[i] = xs[left];
            left += 1;
        } else {
            scratch[i] = xs[right];
            right += 1;
        }
    }
    for i in 0..n {
        xs[i] = scratch[i];
    }
}
fn main() {
    let n = 200000;
    let mut data = vec![0; n];
    let mut scratch = vec![0; n];
    for i in 0..n {
        data[i] = i as i32 * 97 % 65521;
    }
    merge_sort(&mut data, &mut scratch);
    let mut checksum = 0;
    for i in 0..n {
        assert!(i == 0 || data[i - 1] <= data[i]);
        checksum = (checksum * 31 + data[i]) % 1000003;
    }
    println!("{checksum}");
}
