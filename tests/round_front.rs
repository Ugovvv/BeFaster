#[test]
fn linked_scopes_shadow_restore_and_reject_duplicates() {
    for level in 1..=30 {
        let mut s = "fn main(){val x=42;".to_string();
        for _ in 0..level {
            s.push_str("if true{val x=true;assert(x);");
        }
        for _ in 0..level {
            s.push_str("assert(x)}");
        }
        s.push_str("assert(x==42)}");
        bfster::analyze(&s).unwrap();
    }
    assert!(bfster::analyze("fn main(){val x=0;val x=1}").is_err());
    assert!(bfster::analyze("fn main(){if true{val x=0};@::out(x)}").is_err());
}
#[test]
fn push_replaces_without_reordering_or_changing_other_arms() {
    let text = "fn main(){if false{@::out(10);@::out(11)} <<> elif false{@::out[2](12);@::out(13)} <<> else{@::out[1](14)}}";
    let image = bfster::mir::executable::lower(&bfster::analyze(text).unwrap(), text).unwrap();
    let mut out = vec![];
    image.run(&[], &mut out, 500).unwrap();
    assert_eq!(out, b"14\n11\n");
}
