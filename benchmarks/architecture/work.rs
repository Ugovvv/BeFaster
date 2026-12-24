#[cfg(matrix)]
fn main() {
    let n = std::env::args()
        .nth(1)
        .map(|x| x.parse::<usize>().unwrap())
        .unwrap_or(160);
    let (mut a, mut b, mut c) = (vec![0; n * n], vec![0; n * n], vec![0; n * n]);
    for i in 0..n * n {
        a[i] = (i % 7) as i32;
        b[i] = (i % 5) as i32;
    }
    for i in 0..n {
        for k in 0..n {
            for j in 0..n {
                c[i * n + j] += a[i * n + k] * b[k * n + j];
            }
        }
    }
    println!("{}", c.iter().sum::<i32>())
}
#[cfg(graph)]
fn main() {
    let n = std::env::args()
        .nth(1)
        .map(|x| x.parse::<usize>().unwrap())
        .unwrap_or(100000);
    let (mut o, mut e, mut d, mut q) = (vec![0; n + 1], vec![0; 2 * n], vec![-1i32; n], vec![0; n]);
    for i in 0..n {
        o[i] = 2 * i;
        e[i * 2] = (i + 1) % n;
        e[2 * i + 1] = (i * 97 + 5) % n;
    }
    o[n] = 2 * n;
    d[0] = 0;
    let (mut h, mut t) = (0, 1);
    while h < t {
        let u = q[h];
        h += 1;
        for &v in &e[o[u]..o[u + 1]] {
            if d[v] < 0 {
                d[v] = d[u] + 1;
                q[t] = v;
                t += 1;
            }
        }
    }
    println!("{}", t as i32 + d.iter().sum::<i32>())
}
#[cfg(any(text, report))]
fn main() {
    let s = std::fs::read_to_string(std::env::args().nth(1).unwrap()).unwrap();
    let (mut inside, mut words) = (false, 0);
    for c in s.bytes() {
        let w = c != 32 && !(9..=13).contains(&c);
        words += (w && !inside) as i32;
        inside = w;
    }
    #[cfg(text)]
    println!("{words}");
    #[cfg(report)]
    println!("{words} {} {}", s.len(), s.chars().count());
}
