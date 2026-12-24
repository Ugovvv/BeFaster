use super::*;

#[test]
fn payloads_and_queue_draining() {
    run(include_str!("../results13.bfster"), 0, "", "");
    run(include_str!("../cancel.bfster"), 0, "", "");
    run(
        "fn main(){val ch=@::channel(1);assert(@::send(ch,42));val bad=@::receive(ch,-2);match bad{Err(e){assert(e==23)} _{assert(false)}} assert(@::await(ch)==42); val pool=@::try_pool(65);match pool{Err(e){assert(e==24)} _{assert(false)}}}",
        0,
        "",
        "",
    );
}

#[test]
fn recover_io() {
    let tmp = tempdir().unwrap();
    let dir = tmp.path();
    let write = |name: &str, body: &[u8]| fs::write(dir.join(name), body).unwrap();
    write(
        "io.bfster",
        br#"
fn save():Result<i32,i32>{
    val a=try @::try_write_file("file","ab")
    val b=try @::try_append_file("file","c")
    val data=try @::try_read_file("file")
    assert(a==2 && b==1 && @::bytes(data)==3)
    ret Result<i32,i32>::Ok(a+b)
}
fn main(){
    val result=save()
    match result{Ok(n){assert(n==3)} _{assert(false)}}
    val bad=@::try_read_file("bad")
    match bad{Err(code){assert(code==14)} _{assert(false)}}
    val lost=@::try_write_file("absent/file","a")
    match lost{Err(code){assert(code==11)} _{assert(false)}}
}"#,
    );
    for bytes in [
        &[0u8][..],
        b"\xff",
        b"\xed\xa0\x80",
        b"\xc0\x80",
        b"\xf4\x90\x80\x80",
        b"\xf0\x9f",
    ] {
        write("bad", bytes);
        ok(cli(dir, &["run", "io.bfster", "--release"]));
        assert_eq!(fs::read(dir.join("file")).unwrap(), b"abc");
    }
}

#[test]
fn vendor_is_relocatable_and_verified() {
    let tmp = tempdir().unwrap();
    let dir = tmp.path();
    let file = dir.join("helper.bfster");
    fs::write(&file, "fn receive():i32{ret 9}").unwrap();
    ok(cli(dir, &["pkg", "add", "helper", "helper.bfster"]));
    ok(cli(dir, &["pkg", "vendor", "offline"]));
    assert!(!cli(dir, &["pkg", "vendor", "offline"]).status.success());
    fs::remove_file(file).unwrap();
    let dest = dir.join("offline");
    ok(cli(&dest, &["pkg", "verify"]));
    fs::write(
        dest.join("app.bfster"),
        "use pkg::helper\nfn main(){@::out(helper::receive())}",
    )
    .unwrap();
    assert_eq!(ok(cli(&dest, &["run", "app.bfster"])), "9\n");
    fs::write(dest.join("helper.bfster"), "fn receive():i32{ret 0}").unwrap();
    assert!(!cli(&dest, &["pkg", "verify"]).status.success());
    assert!(!cli(&dest, &["run", "app.bfster"]).status.success());
}

#[test]
fn invalidate_deep_dependency() {
    let tmp = tempdir().unwrap();
    let dir = tmp.path();
    let write = |name: &str, body: &str| fs::write(dir.join(name), body).unwrap();
    write(
        "app.bfster",
        "use local::helper\nfn main(){@::out(helper::x())}",
    );
    write(
        "helper.bfster",
        "use local::deep\nfn x():i32{ret deep::f()}",
    );
    let args = ["build", "app.bfster", "--incremental", "--release"];
    for n in [1, 2, 1] {
        write("deep.bfster", &format!("fn f():i32{{ret {n}}}"));
        let out = ok(cli(dir, &args));
        assert_eq!(
            ok(Command::new(dir.join(out.trim())).output().unwrap()),
            format!("{n}\n")
        );
        assert!(String::from_utf8_lossy(&cli(dir, &args).stderr).contains("reutilizado"));
    }
    write("deep.bfster", "fn f():i32{ret false}");
    assert!(!cli(dir, &args).status.success());
}

#[test]
fn docs_preserve_templates() {
    let tmp = tempdir().unwrap();
    fs::write(
        tmp.path().join("api.bfster"),
        "// fn hidden(){}\nfn id<T>(x:T):T{ret x}\nfn main(){@::out(\"fn other()\")}\n",
    )
    .unwrap();
    let doc = ok(cli(tmp.path(), &["doc", "api.bfster"]));
    assert!(
        doc.contains("fn id<T>(x:T):T") && !doc.contains("hidden") && !doc.contains("other"),
        "{doc}"
    );
}

#[test]
fn simd_word_transitions() {
    let mut source = String::from("fn main(){\n");
    let mut seed = 52_u32;
    for len in 0..=257 {
        let mut s = String::new();
        for _ in 0..len {
            seed = seed.wrapping_mul(1664525).wrapping_add(1013904223);
            s.push(
                [
                    'x', 'ç', ' ', '\t', '\r', '\n', '\x0b', '\x0c', '💛', 'z', '_', '1',
                ][(seed >> 16) as usize % 12],
            );
        }
        let count = s
            .split([' ', '\t', '\r', '\n', '\x0b', '\x0c'])
            .filter(|w| !w.is_empty())
            .count();
        source.push_str(&format!(
            "assert(@::words({})=={count})\n",
            serde_json::to_string(&s).unwrap()
        ));
    }
    source.push('}');
    run(&source, 0, "", "");
}
