fn mark(composite: &mut [bool]) {
    let limit = composite.len() as i32;
    let mut p = 2;
    while p <= (limit - 1) / p {
        if !composite[p as usize] {
            let mut k = p * p;
            while k < limit {
                composite[k as usize] = true;
                k += p;
            }
        }
        p += 1;
    }
}
fn main() {
    let mut composite = vec![false; 1000000];
    mark(&mut composite);
    let mut count: i32 = 0;
    for i in 2..1000000 {
        if !composite[i] {
            count += 1
        }
    }
    println!("{count}");
}
