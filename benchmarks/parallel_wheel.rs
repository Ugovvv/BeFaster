fn prime(n: i32) -> bool {
    if n < 2 { return false; }
    if n % 2 == 0 { return n == 2; }
    if n % 3 == 0 { return n == 3; }
    let mut d = 5;
    while d <= n / d {
        if n % d == 0 || n % (d + 2) == 0 { return false; }
        d += 6;
    }
    true
}

fn stripe(worker: i32) -> i32 {
    let mut count = 0;
    for begin in (worker * 2048..1_000_000).step_by(8192) {
        for i in begin..(begin + 2048).min(1_000_000) {
            count += prime(i) as i32;
        }
    }
    count
}

fn main() {
    let jobs: Vec<_> = (1..4).map(|i| std::thread::spawn(move || stripe(i))).collect();
    let mut count = stripe(0);
    for job in jobs {
        count += job.join().unwrap();
    }
    println!("{count}");
}
