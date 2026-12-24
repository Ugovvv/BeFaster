fn prime(n: i32) -> bool {
    if n < 2 {
        return false;
    }
    let mut d = 2;
    while d * d <= n {
        if n % d == 0 {
            return false;
        }
        d += 1;
    }
    true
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
