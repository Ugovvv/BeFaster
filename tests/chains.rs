use std::{fs, process::Command};

#[test]
fn long_branches_short_circuit_and_keep_loop_control() {
    let source = format!(
        "fn main(){{mut n=0;for i in 0..4{{if false{{}}{}else if i==0{{cont}}elif i==2{{brk}}elif i==1{{n+=1}}elif 1/0==0{{n+=10}}else{{n+=100}}}};@::out(n)}}",
        "elif false{}".repeat(400)
    );
    let tmp = tempfile::tempdir().unwrap();
    fs::write(tmp.path().join("x.bfster"), &source).unwrap();
    for mode in [
        &["interpret"][..],
        &["run"],
        &["run", "--release"],
        &["expand"],
    ] {
        let r = Command::new(env!("CARGO_BIN_EXE_bfster"))
            .args(mode)
            .arg("x.bfster")
            .current_dir(tmp.path())
            .output()
            .unwrap();
        assert!(r.status.success(), "{r:?}");
        if mode[0] == "expand" {
            bfster::analyze(&String::from_utf8(r.stdout).unwrap()).unwrap();
        } else {
            assert_eq!(r.stdout, b"1\n");
        }
    }
}
#[test]
fn every_arm_contributes_to_ownership_and_return_analysis() {
    let chain = "elif x==2{ret 4}".repeat(500);
    bfster::analyze(&format!(
        "fn f(x:i32):i32{{if x==0{{ret 1}}{chain}else{{ret 2}}}} fn main(){{ret f(1)}}"
    ))
    .unwrap();
    let src = format!(
        r#"fn main(){{val s=String("ok");val x=@::arg(0,1);if x==0{{}}{chain}elif x==1{{val t=move s}};@::out(s)}}"#
    );
    let err = bfster::analyze(&src).err().unwrap();
    assert!(err.msg.contains("move"), "{err:?}");
}
