fn prime(n: i32) -> bool {
    if n < 2 { return false; }
    if n % 2 == 0 { return n == 2; }
    if n % 3 == 0 { return n == 3; }
    if n % 5 == 0 { return n == 5; }
    if n < 49 { return true; }
    let mut d = 7;
    while d <= n / d {
        if n % (d + 0) == 0 || n % (d + 4) == 0 || n % (d + 6) == 0 || n % (d + 10) == 0 || n % (d + 12) == 0 || n % (d + 16) == 0 || n % (d + 22) == 0 || n % (d + 24) == 0 { return false; }
        d += 30;
    }
    return true;
}
fn main() {
    let mut count = 0;
    for n in 0..1000000 {
        if prime(n) {
            count += 1;
        }
    }
    println!("{count}");
}
