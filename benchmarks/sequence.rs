fn main() {
    let mut x: i64 = 1;
    for _ in 0..10000000 {
        x = x * 48271 % 2147483647;
    }
    println!("{x}");
}
