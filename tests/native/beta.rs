use super::*;

fn reject(src: &str, expected: &str) {
    let e = bfster::analyze(src).err().expect(src);
    assert!(e.msg.contains(expected), "{src}: {e:?}");
}
fn bad(body: &str, expected: &str) {
    reject(&format!("fn main(){{{body}}}"), expected)
}
fn valid(body: &str) {
    run(&format!("fn main(){{{body}}}"), 0, "", "")
}
fn trap(body: &str, expected: &str) {
    run(&format!("fn main(){{{body}}}"), 101, "", expected)
}

#[test]
fn cycle_collection_is_idempotent() {
    run(include_str!("../cycles.bfster"), 0, "", "")
}
#[test]
fn strong_handle_survives_detach() {
    valid(
        "val a=@::gc(1); if true {val b=@::gc(2); @::link(a,b)} val b=@::edge(a,0); @::unlink(a,0); assert(@::collect()==0 && @::value(b)==2)",
    )
}
#[test]
fn gc_alias_observes_shared_mutation() {
    valid(
        "val a:Gc=@::gc(9); val alias=a; @::set(alias,8); assert(a==alias && @::value(a)==8 && @::live()==1)",
    )
}
#[test]
fn expired_weak_cannot_upgrade() {
    run(
        "fn get():Weak{val n=@::gc(5); ret @::weak(n)} fn main(){val w=get(); @::collect(); val n=@::upgrade(w)}",
        101,
        "",
        "expirada",
    )
}
#[test]
fn weak_is_not_a_root() {
    run(include_str!("../weak.bfster"), 0, "", "")
}
#[test]
fn roots_are_cleaned_on_loop_exits() {
    run(include_str!("../gc_paths.bfster"), 0, "", "")
}
#[test]
fn cannot_nest_unrooted_allocations() {
    bad("@::link(@::gc(1),@::gc(2))", "declaração val")
}
#[test]
fn gc_return_requires_an_explicit_future_abi() {
    reject(
        "fn leak():Gc{val a=@::gc(1); ret a} fn main(){}",
        "tipo desconhecido",
    )
}
#[test]
fn gc_and_weak_have_distinct_types() {
    bad("val x=@::gc(2); @::set(@::weak(x),3)", "esperava Gc")
}
#[test]
fn empty_edge_is_checked() {
    trap("val n=@::gc(0); val child=@::edge(n,0)", "índice")
}
#[test]
fn inline_edges_spill_and_stay_ordered() {
    run(include_str!("../fanout.bfster"), 0, "", "")
}
#[test]
fn adopt_requires_explicit_move() {
    bad(r#"val x=String("x"); val n=@::adopt(x)"#, "move")
}
#[test]
fn adopt_invalidates_source_across_paths() {
    bad(
        r#"val x=String("x"); if @::arg(0,1)==1 {val n=@::adopt(move x)} @::out(x)"#,
        "uso após move",
    )
}
#[test]
fn text_transfer_is_destructive_for_aliases() {
    trap(
        r#"val s=String("x"); val n=@::adopt(move s); val a=n; val t=@::take_text(n); val u=@::take_text(a)"#,
        "sem String",
    )
}
#[test]
fn copied_text_is_independent_of_take() {
    valid(
        r#"val s=String("ê"); val n=@::adopt(move s); val copy=@::copy_text(n); val original=@::take_text(n); assert(copy==original)"#,
    )
}
#[test]
fn runtime_is_optional() {
    let src = "fn main(){val a=[1]; @::out(a[0])}";
    let c = bfster::backend::generate(&bfster::analyze(src).unwrap(), src);
    assert!(
        !c.contains("struct Node")
            && !c.contains("pthread_create")
            && !c.contains("static void grow(")
    )
}
#[test]
fn named_view_blocks_adoption() {
    bad(
        r#"val s=String("x"); val r=&s; val node=@::adopt(move s); @::out(r)"#,
        "empréstimo",
    )
}
#[test]
fn last_use_allows_move_in_other_branch() {
    valid(r#"val s=String("x"); val r=&s; if @::arg(0,0)==0 {val y=move s} else {val z=clone(r)}"#)
}
#[test]
fn back_edge_extends_a_loan() {
    bad(
        "mut v:Vec<i32>=[1]; val r=&v; for i in 0..2 {assert(r[0]==1); @::push(&mut v,i)}",
        "empréstimo",
    )
}
#[test]
fn loan_is_recreated_each_iteration() {
    valid("mut x=0; for i in 0..3 {val r=&mut x; *r+=1; x+=1} assert(x==6)")
}
#[test]
fn exclusive_alias_blocks_direct_reads() {
    bad("mut x=0; val r=&mut x; @::out(x); *r=2", "empréstimo")
}
#[test]
fn shared_alias_rejects_exclusive_call() {
    reject(
        "fn write(a:&mut i32){} fn main(){mut x=2; val r=&x; write(&mut x); @::out(*r)}",
        "empréstimo",
    )
}
#[test]
fn earlier_argument_is_live_during_later_call() {
    reject(
        "fn f(a:&i32,b:i32){} fn g(x:&mut i32):i32{ret *x} fn main(){mut x=1; val r=&x; f(r,g(&mut x))}",
        "empréstimo",
    )
}
#[test]
fn named_exclusive_reference_cannot_be_copied() {
    bad("mut x=0; val r=&mut x; val next=r", "não copie")
}
#[test]
fn reborrow_cannot_be_persisted() {
    bad(
        "mut x=[1]; val r=&mut x; val inner=&r[0..1]",
        "proprietário",
    )
}
#[test]
fn named_string_borrow_ends_at_last_use() {
    valid(
        r#"val s=String("ok"); val r:&String=&s; val copy=clone(r); val y=move s; assert(y==copy)"#,
    )
}
#[test]
fn cannot_resize_borrowed_vec() {
    bad(
        "mut v:Vec<i32>=[1]; val a=&v; @::reserve(&mut v,5); @::out(a[0])",
        "empréstimo",
    )
}
#[test]
fn vector_index_proof_excludes_shrinking_owner() {
    trap(
        "mut v:Vec<i32>=[1,2]; for i in 0..@::count(v){@::clear(&mut v); @::out(v[i])}",
        "índice",
    )
}
#[test]
fn compact_generic_syntax_and_bool() {
    valid("mut bits:Vec<bool>=[]; @::push(&mut bits,true); val x=@::pop(&mut bits); assert(x)")
}
#[test]
fn reserve_preserves_values_and_capacity() {
    valid(
        "mut v:Vec<i64>=[3000000000]; @::reserve(&mut v,100); val n=@::capacity(v); @::reserve(&mut v,2); assert(v[0]==3000000000 && @::capacity(v)==n)",
    )
}
#[test]
fn float_insert_and_remove() {
    valid(
        "mut a:Vec<f64>=[1.5,3.5]; @::insert(&mut a,1,2.5); @::reverse(&mut a); val y=@::remove(&mut a,1); assert(a[0]==3.5 && y==2.5 && a[1]==1.5)",
    )
}
#[test]
fn move_preserves_vec_capacity() {
    valid(
        "mut x:Vec<i32>=[]; @::reserve(&mut x,42); mut y=move x; @::push(&mut y,7); assert(@::capacity(y)>=42 && y[0]==7)",
    )
}
#[test]
fn moved_vector_cannot_be_pushed() {
    bad(
        "mut x:Vec<i32>=[]; val y=move x; @::push(&mut x,1)",
        "uso após move",
    )
}
#[test]
fn vector_requires_unique_mut_owner() {
    bad("val x:Vec<i32>=[]; @::clear(&mut x)", "imutável");
    bad("mut x=[0]; @::push(&mut x,1)", "Vec")
}
#[test]
fn pop_checks_empty() {
    trap("mut v:Vec<i32>=[]; val n=@::pop(&mut v)", "vazio")
}
#[test]
fn negative_capacity_is_rejected() {
    trap("mut v:Vec<i32>=[]; @::reserve(&mut v,-1)", "negativa")
}
#[test]
fn nested_resize_cannot_invalidate_destination() {
    bad("mut v:Vec<i32>=[1]; v[0]=@::pop(&mut v)", "declaração")
}
#[test]
fn vector_element_type_checked() {
    bad("mut v:Vec<bool>=[]; @::push(&mut v,2)", "bool")
}
#[test]
fn parallel_remainder_and_negative_range() {
    run(include_str!("../parallel.bfster"), 0, "", "")
}
#[test]
fn predicate_cannot_reach_gc_indirectly() {
    reject(
        "fn main(){@::parallel_count(0,42,2,p)} fn p(i:i32):bool{ret q()} fn q():bool{ret @::live()==0}",
        "predicado paralelo",
    )
}
#[test]
fn predicate_rejects_io_through_recursion() {
    reject(
        "fn p(i:i32):bool{if i>0 {ret p(i-1)} @::out(i); ret true} fn main(){@::parallel_count(0,1,2,p)}",
        "predicado paralelo",
    )
}
#[test]
fn parallel_worker_bound_is_checked() {
    run(
        "fn p(i:i32):bool{ret true} fn main(){@::parallel_count(0,10,65,p)}",
        101,
        "",
        "threads",
    )
}
#[test]
fn parallel_predicate_signature_checked() {
    reject(
        "fn p(i:i64):bool{ret true} fn main(){@::parallel_count(0,1,1,p)}",
        "fn(i32)",
    )
}
#[test]
fn parallel_range_cannot_overflow_result() {
    run(
        "fn p(i:i32):bool{ret true} fn main(){@::parallel_count(-2147483648,1,2,p)}",
        101,
        "",
        "grande demais",
    )
}
#[test]
fn stats_preserve_stdout_and_account_for_transfer() {
    let dir = tempdir().unwrap();
    fs::write(dir.path().join("file.bfster"),r#"fn main(){val s=String("abc"); val n=@::adopt(move s); val x=@::take_text(n); @::out(x)}"#).unwrap();
    let out = cli(dir.path(), &["run", "file.bfster", "--stats", "--release"]);
    assert_eq!(out.stdout, b"abc\n");
    let data: serde_json::Value = serde_json::from_slice(&out.stderr).unwrap();
    for (key, n) in [
        ("allocations", 2),
        ("drops", 2),
        ("live_bytes", 0),
        ("copied_bytes", 4),
        ("peak_nodes", 1),
        ("reclaimed", 1),
    ] {
        assert_eq!(data[key], n, "{key}")
    }
}
#[test]
fn incremental_checks_source_and_output() {
    let tmp = tempdir().unwrap();
    let file = tmp.path().join("sample.bfster");
    let build = || cli(tmp.path(), &["build", "sample.bfster", "--incremental"]);
    fs::write(&file, "fn main(){ret 0}").unwrap();
    assert!(build().stderr.is_empty());
    assert!(String::from_utf8_lossy(&build().stderr).contains("reutilizado"));
    let bin = tmp.path().join(".bfster/debug/sample");
    fs::write(&bin, b"invalid").unwrap();
    assert!(build().stderr.is_empty());
    assert!(fs::read(&bin).unwrap().starts_with(b"\x7fELF"));
    fs::write(&file, "fn main(){ret 7}").unwrap();
    assert!(build().stderr.is_empty());
    assert_eq!(Command::new(bin).status().unwrap().code(), Some(7));
}
#[test]
fn invalid_program_never_hits_cache() {
    let tmp = tempdir().unwrap();
    let src = tmp.path().join("main.bfster");
    fs::write(&src, "fn main(){}").unwrap();
    let args = ["build", "main.bfster", "--incremental"];
    ok(cli(tmp.path(), &args));
    fs::write(src, "fn main(){ret false}").unwrap();
    assert!(!cli(tmp.path(), &args).status.success())
}
