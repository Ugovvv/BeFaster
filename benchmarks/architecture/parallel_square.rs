fn prime(n: i32) -> bool {
    if n < 2 { return false; }
    if n % 2 == 0 { return n == 2; }
    if n % 3 == 0 { return n == 3; }
    if n % 5 == 0 { return n == 5; }
    if n < 49 { return true; }
    let mut d = 7;
    while d * d <= n {
        if n % (d + 0) == 0 || n % (d + 4) == 0 || n % (d + 6) == 0 || n % (d + 10) == 0 || n % (d + 12) == 0 || n % (d + 16) == 0 || n % (d + 22) == 0 || n % (d + 24) == 0 { return false; }
        d += 30;
    }
    return true;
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
