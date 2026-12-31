use super::*;

fn compile(source: &str) -> Image {
    lower(&crate::analyze(source).unwrap(), source).unwrap()
}
fn main_code(image: &mut Image) -> &mut [Inst] {
    &mut image.functions.get_mut(&image.main).unwrap().code
}
fn output(image: &Image) -> Vec<u8> {
    let mut bytes = vec![];
    image.run(&[], &mut bytes, 1000).unwrap();
    bytes
}

#[test]
fn invalid_target_and_type_are_rejected() {
    let mut image = compile("fn main(){@::out(42)}");
    main_code(&mut image)[0].op = Op::Jump(usize::MAX);
    assert!(image.verify().is_err());
    main_code(&mut image)[0].op = Op::Const(0, Value::Bool(true));
    assert!(image.verify().is_err());
}

#[test]
fn a_definition_on_only_one_path_does_not_reach_the_join() {
    let mut image = compile("fn main(){@::out(true && false)}");
    let f = image.functions.get_mut(&image.main).unwrap();
    // A legal instruction signature, but the early exit skips the only
    // definition of r1. Both edges must be analyzed, even with a constant.
    f.types = vec![Ty::Bool, Ty::I32, Ty::I32];
    f.code = [
        Op::Const(0, Value::Bool(true)),
        Op::Branch(0, true, 3),
        Op::Const(1, Value::Int(5)),
        Op::Out(vec![1], true),
        Op::Const(2, Value::Int(0)),
        Op::Ret(Some(2)),
    ]
    .into_iter()
    .map(|op| Inst { line: 1, op })
    .collect();
    assert!(
        image
            .verify()
            .unwrap_err()
            .contains("leitura sem definição")
    );
}

#[test]
fn changing_a_literal_or_a_branch_changes_the_observable() {
    let mut image = compile("fn main(){if @::arg(0,1)>0{@::out(1)}else{@::out(2)}}");
    assert_eq!(output(&image), b"1\n");
    for inst in main_code(&mut image) {
        if let Op::Branch(_, when, _) = &mut inst.op {
            *when = !*when;
        }
    }
    image.verify().unwrap();
    assert_eq!(output(&image), b"2\n");
    for inst in main_code(&mut image) {
        if let Op::Const(_, Value::Int(n)) = &mut inst.op
            && *n == 2
        {
            *n = 3;
        }
    }
    assert_eq!(output(&image), b"3\n");
}

#[test]
fn removing_cleanup_is_observable_on_early_return() {
    let mut image = compile("fn main(){val x=String(\"test\");val y=move x;ret 0}");
    for inst in main_code(&mut image) {
        if matches!(inst.op, Op::DropIfLive(_)) {
            inst.op = Op::Out(vec![], false);
        }
    }
    assert!(matches!(
        image.run(&[], &mut vec![], 1000),
        Err(Failure::Invalid(_))
    ));
}

#[test]
fn step_budget_is_inconclusive_but_recursion_is_a_program_trap() {
    let image = compile("fn main(){loop{@::write(0)}}");
    assert!(matches!(
        image.run(&[], &mut vec![], 25),
        Err(Failure::Limit("passos"))
    ));
    let image = compile("fn rec(){rec()} fn main(){rec()}");
    assert!(matches!(
        image.run(&[], &mut vec![], 10000),
        Err(Failure::Trap(1, "limite de recursão"))
    ));
}

#[test]
fn unsupported_code_is_rejected_before_side_effects() {
    let source = "fn main(){@::out(1);if false {val text=@::read_file(\"missing\");@::out(text)}}";
    assert!(matches!(
        lower(&crate::analyze(source).unwrap(), source),
        Err(LowerError::Unsupported(_))
    ));
}

#[test]
fn views_share_storage_and_verify_before_execution() {
    let mut image = compile("fn main(){mut a=[1,2];val v=&mut a[1..2];v[0]+=8;@::out(a[1])}");
    assert_eq!(output(&image), b"10\n");
    for inst in main_code(&mut image) {
        if let Op::Write(buf, i, _) = &mut inst.op {
            *i = *buf;
        }
    }
    assert!(image.verify().is_err());
}
#[test]
fn allocation_budget_is_inconclusive() {
    let image = compile("fn main(){val a=[1;2147483647];@::out(a[0])}");
    assert!(matches!(
        image.run(&[], &mut vec![], 100),
        Err(Failure::Limit(_))
    ));
}
