use bfster::mir::executable::{Failure, Report, lower};

fn run(src: &str, steps: u64) -> Result<(String, Report), Failure> {
    let program = bfster::analyze(src).unwrap();
    let image = lower(&program, src).unwrap();
    let mut out = vec![];
    let report = image.run(&[], &mut out, steps)?;
    Ok((String::from_utf8(out).unwrap(), report))
}

#[test]
fn disjoint_views_share_one_owner_and_preserve_sentinels() {
    let src = r#"fn main(){
    mut v=[20,2,3,4,5,99,30]
    @::matmul(&mut v[5..6],&v[1..3],&v[3..5],1,2,1)
    @::scaled_add(&mut v[3..5],&v[1..3],-2)
    @::out(v[0],v[3],v[4],v[5],v[6])
}"#;
    let (s, r) = run(src, 1000).unwrap();
    assert_eq!(s, "20 0 -1 23 30\n");
    assert_eq!(r.live_bytes, 0);
}

#[test]
fn checks_product_before_sum_and_rejects_wrong_lengths() {
    for src in [
        "fn main(){val a=[1,1073741824];val b=[-1,2];mut d=[0];@::matmul(&mut d,&a,&b,1,2,1)}",
        "fn main(){val a=[2147483647,1];val b=[1,1];mut d=[0];@::matmul(&mut d,&a,&b,1,2,1)}",
        "fn main(){val a=[-2147483648];mut d=[-1];@::scaled_add(&mut d,&a,-1)}",
    ] {
        assert!(matches!(run(src, 500), Err(Failure::Trap(1, "overflow"))));
    }
    assert!(matches!(
        run(
            "fn main(){val a=[1];mut d=[0];@::matmul(&mut d,&a,&a,-1,-1,-1)}",
            500
        ),
        Err(Failure::Trap(1, "dimensões incompatíveis"))
    ));
    assert!(matches!(
        run(
            "fn main(){val a=[1];mut d=[1,2];@::scaled_add(&mut d,&a,0)}",
            500
        ),
        Err(Failure::Trap(1, "vetores de tamanhos diferentes"))
    ));
}

#[test]
fn empty_reductions_clear_the_output_and_work_is_bounded() {
    let src = "fn main(){val a=[0.0;0];mut d=[1.0;6];@::matmul_f64(&mut d,&a,&a,2,0,3);@::out(d[0],d[5])}";
    assert_eq!(run(src, 500).unwrap().0, "0 0\n");
    let src = "fn main(){val a=[1;4096];mut d=[0;4096];@::matmul(&mut d,&a,&a,64,64,64)}";
    assert!(matches!(run(src, 1000), Err(Failure::Limit("passos"))));
    let (_, r) = run(src, 300000).unwrap();
    assert!(r.steps >= 64 * 64 * 65);
}

#[test]
fn dot_product_keeps_left_to_right_rounding() {
    let src = "fn main(){val a=[1e20,1.0,-1e20,2.0];val b=[1.0;4];mut d=[12.0];@::matmul_f64(&mut d,&a,&b,1,4,1);@::out(d[0])}";
    assert_eq!(run(src, 500).unwrap().0, "2\n");
}
