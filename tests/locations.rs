#[test]
fn imported_positions_match_prefix_oracle_with_multiple_names_per_line() {
    let dir = tempfile::tempdir().unwrap();
    let src = "use local::first\nuse local::second\nfn main(){@::out(first::a(),second::b())}";
    let modules = [
        (
            "first",
            "use local::leaf\n/* 🙂 */ fn a():i32{ret leaf::z()} fn next():i32{ret 1}",
        ),
        ("second", "// 🧪\r\n\nfn b():i32{ret 4}"),
        ("leaf", "/* ç🧪 */ fn z():i32{ret 3}"),
    ];
    for (name, body) in modules {
        std::fs::write(dir.path().join(format!("{name}.bfster")), body).unwrap();
    }
    let p = bfster::analyze_at(src, Some(dir.path())).unwrap();
    assert_eq!(p.external.len(), 4);
    for f in p.functions.iter().filter(|f| f.name.text != "main") {
        let loc = &p.external[&f.name.pos];
        let (module, id) = f.name.text.split_once("::").unwrap();
        let source = modules.iter().find(|m| m.0 == module).unwrap().1;
        let prefix = &source[..source.find(&format!("fn {id}(")).unwrap() + 3];
        assert_eq!(loc.path.file_stem().unwrap(), module);
        assert_eq!(loc.line, prefix.matches('\n').count());
        assert_eq!(
            loc.column,
            prefix.rsplit('\n').next().unwrap().encode_utf16().count()
        );
    }
}
