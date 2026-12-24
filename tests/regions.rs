use bfster::analyze;

fn reject(src: &str, reason: &str) {
    let e = analyze(src).err().expect(src);
    assert!(e.msg.contains(reason), "{src}: {e:?}");
}

#[test]
fn interval_oracle() {
    let mut cases = 0;
    for (x, y) in [("", ""), ("mut ", ""), ("", "mut "), ("mut ", "mut ")] {
        let decl = format!("fn pair(a:&{x}i32[],b:&{y}i32[]){{}}");
        for a in 0..=5 {
            for b in a..=5 {
                for c in 0..=5 {
                    for d in c..=5 {
                        let lhs = format!("&{x}v[{a}..{b}]");
                        let rhs = format!("&{y}v[{c}..{d}]");
                        // Oracle compares actual element sets, independently
                        // of the interval predicate in compiler/core.bfster.
                        let forbidden =
                            (!x.is_empty() || !y.is_empty()) && (a..b).any(|i| (c..d).contains(&i));
                        for body in [
                            format!("pair({lhs},{rhs})"),
                            format!("val a={lhs};val b={rhs};pair(a,b)"),
                            format!("if @::arg(0,1)>0{{val a={lhs};val b={rhs};pair(a,b)}}"),
                        ] {
                            let src = format!("{decl}fn main(){{mut v=[0;5];{body}}}");
                            let e = analyze(&src).err();
                            assert_eq!(e.is_some(), forbidden, "{src}: {e:?}");
                            if let Some(e) = e {
                                assert!(e.msg.contains("empréstimo"), "{e:?}");
                            }
                            cases += 1;
                        }
                    }
                }
            }
        }
    }
    assert_eq!(cases, 5292);
}
#[test]
fn uncertain_ranges_and_reallocations_stay_exclusive() {
    let pre = "fn f(a:&mut i32[],b:&i32[]){} fn main(){mut v:Vec<i32>=[0;8];val n=@::arg(0,4);";
    for body in [
        "f(&mut v[0..n],&v[4..8])",
        "val a=&mut v[0..4];val b=&v[n..8];f(a,b)",
        "val a=&mut v[0..4];v[n]=3;@::out(a[0])",
        "val a=&v[0..0];@::push(&mut v,1);@::out(@::count(a))",
        "val a=&v[2..3];val z=move v;@::out(a[0])",
        "val a=&v[1..3];for i in 0..3{@::out(a[0]);v[1]=2}",
        "val a=&mut v[0..4];if n>0{v[3]=4};@::out(a[0])",
        "val a=&mut v[0..4];@::scaled_add(&mut v[2..4],&v[4..6],1);a[0]+=1",
    ] {
        reject(&format!("{pre}{body}}}"), "empréstimo");
    }
}
#[test]
fn nested_paths_observe_parents_and_last_use() {
    let pre = "struct P{x:i32,y:i32} struct R{p:P,q:P} fn both(a:&mut i32,b:&mut i32){} fn consume(p:P){} fn main(){mut r=R(P(0,1),P(2,3));";
    for body in [
        "both(&mut r.p.x,&mut r.p.x)",
        "val a=&mut r.p.x;consume(r.p);*a=4",
        "val a=&r.p.x;r.p.x+=1;@::out(*a)",
        "val a=&mut r.p.x;val z=move r;*a=4",
        "val a=&mut r.q.y;for i in 0..2{*a+=1;r.q.y=8}",
        "val a=&mut r.p.x;@::out(r.p.x);*a=4",
    ] {
        reject(&format!("{pre}{body}}}"), "empréstimo");
    }
    for body in [
        "both(&mut r.p.x,&mut r.q.x)",
        "val a=&mut r.p.x;consume(r.q);*a=4",
        "val a=&mut r.p.x;r.q.x=1;*a=2;r.p.x=4",
        "val a=&mut r.p.x;for i in 0..2{*a+=1;r.p.y=8}",
    ] {
        analyze(&format!("{pre}{body}}}")).unwrap();
    }
    reject(
        &format!("{pre}both(&mut r.p.x[0..1],&mut r.q.y)}}"),
        "fatia requer array",
    );
    reject(&format!("{pre}r=R(P(3,4),P(5,6))}}"), "campo escalar");
    reject(
        "struct P{x:i32} fn main(){val p=P(2);p.x=3}",
        "campo escalar",
    );
    reject(
        "struct P{x:i32} fn main(){val p=P(2);val a=&mut p.x}",
        "requer mut",
    );
    reject(
        "struct P{x:i32} fn main(){mut p=P(1); val a=move p;p.x=2}",
        "após move",
    );
}

#[test]
fn earlier_arguments_keep_their_region_until_the_call() {
    let pre = "fn f(a:&mut i32[],b:i32){} fn adjust(a:&mut i32[]):i32{a[0]+=1;ret a[0]} fn main(){mut v=[0;6];";
    reject(
        &format!("{pre}f(&mut v[1..3],adjust(&mut v[2..4]))}}"),
        "exclusivo",
    );
    reject(
        &format!("{pre}@::scaled_add(&mut v[0..2],&v[2..4],adjust(&mut v[3..5]))}}"),
        "exclusivo",
    );
    analyze(&format!("{pre}f(&mut v[1..3],adjust(&mut v[3..5]))}}")).unwrap();
}
