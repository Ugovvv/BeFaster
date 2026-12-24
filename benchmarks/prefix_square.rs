fn prime(n: i32, divisors: &[i32]) -> bool {
    for i in 0..divisors.len() as i32 {
        let d = divisors[i as usize];
        if d * d > n {
            break;
        }
        if n % d == 0 {
            return false;
        }
    }
    true
}
fn main() {
    let mut divisors = vec![0; 1000];
    let mut size = 0;
    let mut count: i32 = 0;
    for n in 2..1000000 {
        if prime(n, &divisors[..size as usize]) {
            if n <= 1000 {
                divisors[size as usize] = n;
                size += 1;
            }
            count += 1;
        }
    }
    println!("{count}");
}
