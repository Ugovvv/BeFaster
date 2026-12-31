use std::fs;
#[test]
fn block_comments_keep_exact_bytes_and_fake_delimiters_are_ignored() {
    let diagram = "/* Análise\r\n \t|a|   |b|  \r\n\t */";
    let source = format!("fn main(){{\n@::out(\"/*\") // /*\n{diagram}\n@::out(1)\n}}");
    let formatted = bfster::format(&source).unwrap();
    assert!(formatted.contains(diagram));
    assert!(formatted.contains("\n    @::out(1)"));
    assert_eq!(bfster::format(&formatted).unwrap(), formatted);
}
#[test]
fn stale_writers_cannot_replace_an_edited_or_new_file() {
    let tmp = tempfile::tempdir().unwrap();
    let p = tmp.path().join("x");
    bfster::replace(&p, None, b"first").unwrap();
    assert!(bfster::replace(&p, None, b"second").is_err());
    assert!(bfster::replace(&p, Some(b"stale"), b"second").is_err());
    assert_eq!(fs::read(&p).unwrap(), b"first");
    assert_eq!(fs::read_dir(tmp.path()).unwrap().count(), 1);
}
#[test]
#[cfg(unix)]
fn hard_links_are_not_silently_separated() {
    let tmp = tempfile::tempdir().unwrap();
    let p = tmp.path().join("x");
    fs::write(&p, b"before").unwrap();
    fs::hard_link(&p, tmp.path().join("alias")).unwrap();
    assert!(bfster::replace(&p, Some(b"before"), b"after").is_err());
    assert_eq!(fs::read(&p).unwrap(), b"before");
}
