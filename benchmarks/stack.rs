fn main() {
    let mut stack = Vec::<i32>::new();
    let mut distance = 0;
    for i in 0..1_000_000 {
        let x = i * 997 % 65521;
        while let Some(&top) = stack.last() {
            if top * 997 % 65521 > x {
                break;
            }
            distance += i - stack.pop().unwrap();
        }
        stack.push(i);
    }
    println!("{distance}");
}
