use bfster::analyze;

#[test]
fn diamond_and_repeated_children() {
    analyze("struct Both{a:A,b:B} struct B{pair:Leaf} struct A{x:Leaf,y:Leaf} struct Leaf{s:String} fn main(){}").unwrap();
    analyze("enum Message{A(X),B(Y)} struct Y{k:X} struct X{n:i32} fn main(){}").unwrap();
}

fn failure(src: &str, expected: &str) {
    let err = analyze(src).err().expect("tipo inválido aceito");
    assert!(err.msg.contains(expected), "{err:?}");
}
#[test]
fn distinguishes_depth_width_and_cycles() {
    let chain = |n: usize, duplicate: bool| {
        let mut s = String::new();
        for i in 1..n {
            let child = i - 1;
            s.push_str(&format!("struct T{i}{{a:T{child}"));
            if duplicate {
                s.push_str(&format!(",b:T{child}"));
            }
            s.push('}');
        }
        s + "struct T0{x:i32}fn main(){}"
    };
    analyze(&chain(64, false)).unwrap();
    failure(&chain(65, false), "64 níveis");
    analyze(&chain(15, true)).unwrap();
    failure(&chain(16, true), "65536 campos");
    failure("struct A{x:B} enum B{X(A)} fn main(){}", "recursivo");
    failure("struct A{x:i32} struct A{y:bool} fn main(){}", "duplicado");
}

#[test]
fn directed_graphs_match_independent_reachability() {
    // All labelled graphs on three vertices, including self loops.
    for mask in 0..512 {
        let mut paths = [[false; 3]; 3];
        let mut s = String::new();
        for (i, row) in paths.iter_mut().enumerate() {
            s.push_str(&format!("struct T{i}{{n:i32"));
            for (j, edge) in row.iter_mut().enumerate() {
                *edge = mask & (1 << (3 * i + j)) != 0;
                if *edge {
                    s.push_str(&format!(",x{j}:T{j}"));
                }
            }
            s.push('}');
        }
        for k in 0..3 {
            for i in 0..3 {
                for j in 0..3 {
                    paths[i][j] |= paths[i][k] && paths[k][j];
                }
            }
        }
        s.push_str("fn main(){}");
        if (0..3).any(|i| paths[i][i]) {
            failure(&s, "recursivo");
        } else {
            analyze(&s).unwrap();
        }
    }
}
