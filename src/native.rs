//! ABI for compiler/core.bfster. Only this module constructs Array descriptors.
//! The generated routines are synchronous, never retain pointers, and write
//! exclusively through parameters declared &mut in the BeFaster source.
use std::ffi::{CString, c_char};

#[repr(C)]
struct Array {
    data: *const i32,
    len: i32,
    cap: i32,
}
fn array(s: &[i32]) -> Array {
    let len = i32::try_from(s.len()).unwrap();
    Array {
        data: s.as_ptr(),
        len,
        cap: len,
    }
}
fn output(s: &mut [i32]) -> Array {
    let len = i32::try_from(s.len()).unwrap();
    Array {
        data: s.as_mut_ptr(),
        len,
        cap: len,
    }
}
unsafe extern "C" {
    fn bfcore_ast_build(powers: Array, tree: Array) -> i32;
    fn bfcore_module_visit(active: Array, bindings: Array, path: i32, name: i32, mode: i32) -> i32;
    #[cfg(test)]
    fn bfcore_ast_links(post: Array, tree: Array, stack: Array) -> i32;
    fn bfcore_push_slot(slots: Array, position: i32, edit: i32) -> i32;
    fn bfcore_scope_step(heads: Array, rows: Array, op: i32, symbol: i32, base: i32) -> i32;
    fn bfcore_cycles(offsets: Array, edges: Array, work: Array, mark: Array) -> i32;
    fn bfcore_assemble(spans: Array, events: Array, size: i32, stream: Array) -> i32;
    fn bfcore_type_order(nodes: Array, edges: Array, order: Array) -> i32;
    #[cfg(feature = "body-parser")]
    fn bfcore_match_head(tokens: Array, after: i32, plan: Array) -> i32;
    #[cfg(feature = "body-parser")]
    fn bfcore_body_step(a: i32, b: i32, c: i32, state: Array) -> i32;
    #[cfg(feature = "body-parser")]
    fn bfcore_binding(tokens: Array, allow_try: i32, plan: Array) -> i32;
    fn bfcore_declaration(tokens: Array, mode: i32, rows: Array) -> i32;
    fn bfcore_layout(tokens: Array, events: Array, stack: Array) -> i32;
    #[cfg(test)]
    fn bfcore_postfix(powers: Array, out: Array) -> i32;
    fn bfcore_token_info(source: Array, spans: Array, info: Array) -> i32;
    fn bfcore_scan(src: Array, out: Array) -> i32;
    fn bfcore_binary_rule(op: *const c_char, kind: i32) -> i32;
    fn bfcore_plan(cmd: *const c_char, argc: i32, steps: Array) -> i32;
    fn bfcore_status(active: i32, installed: i32) -> i32;
    fn bfcore_api(s: Array, spans: Array, rows: Array) -> i32;
    fn bfcore_linear(ops: Array, moved: Array) -> i32;
    fn bfcore_ownership(cfg: Array, ops: Array, states: Array, id: i32, initial: i32) -> i32;
    fn bfcore_loan_block(events: Array, areas: Array, slots: Array, bad: Array) -> i32;
    fn bfcore_overlap(a: Array, start: i32, b: Array, offset: i32) -> i32;
    fn bfcore_loan(
        cfg: Array,
        ops: Array,
        states: Array,
        alias: i32,
        owner: i32,
        exclusive: i32,
        areas: Array,
        region: Array,
    ) -> i32;
}
pub(crate) fn assemble(spans: &[i32], events: &[i32], size: i32, stream: &mut [i32]) -> usize {
    unsafe { bfcore_assemble(array(spans), array(events), size, output(stream)) as usize }
}
pub(crate) fn type_order(nodes: &mut [i32], edges: &[i32], order: &mut [i32]) -> i32 {
    debug_assert_eq!(nodes.len(), 4 * order.len());
    unsafe { bfcore_type_order(output(nodes), array(edges), output(order)) }
}
#[cfg(feature = "body-parser")]
pub(crate) fn match_head(tokens: &[i32; 7], after: bool, plan: &mut [i32; 3]) -> i32 {
    unsafe { bfcore_match_head(array(tokens), i32::from(after), output(plan)) }
}
#[cfg(feature = "body-parser")]
pub(crate) fn body_step([a, b, c]: [i32; 3], state: &mut [i32; 3]) -> i32 {
    unsafe { bfcore_body_step(a, b, c, output(state)) }
}
#[cfg(feature = "body-parser")]
pub(crate) fn binding(tokens: &[i32; 13], allow_try: bool, plan: &mut [i32; 4]) -> i32 {
    debug_assert_eq!(tokens.last(), Some(&0));
    unsafe { bfcore_binding(array(tokens), i32::from(allow_try), output(plan)) }
}
pub(crate) fn declaration(tokens: &[i32], mode: i32, rows: &mut [i32]) -> i32 {
    debug_assert_eq!(tokens.last(), Some(&0));
    unsafe { bfcore_declaration(array(tokens), mode, output(rows)) }
}
pub(crate) fn layout(tokens: &[i32], events: &mut [i32], stack: &mut [i32]) -> i32 {
    unsafe { bfcore_layout(array(tokens), output(events), output(stack)) }
}
pub(crate) fn reductions(powers: &[i32]) -> Vec<[i32; 3]> {
    let mut tree = vec![[0; 3]; powers.len()];
    let n = unsafe { bfcore_ast_build(array(powers), output(tree.as_flattened_mut())) };
    assert_eq!(n as usize, powers.len() * 3);
    tree
}
pub(crate) fn module_visit(
    active: &mut [i32],
    bindings: &mut [i32],
    path: usize,
    name: usize,
    mode: i32,
) -> i32 {
    assert!(path < active.len() && name < bindings.len());
    unsafe {
        bfcore_module_visit(
            output(active),
            output(bindings),
            path as i32,
            name as i32,
            mode,
        )
    }
}
#[cfg(test)]
fn reference_reductions(powers: &[i32]) -> Vec<[i32; 3]> {
    let post = postfix(powers);
    let mut tree = vec![[0; 3]; powers.len()];
    let mut stack = vec![0; powers.len() + 1];
    let n = unsafe {
        bfcore_ast_links(
            array(&post),
            output(tree.as_flattened_mut()),
            output(&mut stack),
        )
    };
    assert_eq!(n as usize, 3 * powers.len());
    tree
}
pub(crate) fn push_slot(slots: &mut [i32], position: usize, edit: usize) -> i32 {
    unsafe { bfcore_push_slot(output(slots), position as i32, edit as i32) }
}
pub(crate) fn scope_step(
    heads: &mut [i32],
    rows: &mut [i32],
    op: i32,
    symbol: usize,
    base: usize,
) -> i32 {
    unsafe { bfcore_scope_step(output(heads), output(rows), op, symbol as i32, base as i32) }
}
#[cfg(test)]
fn postfix(powers: &[i32]) -> Vec<i32> {
    let mut out = vec![0; 3 * powers.len() + 1];
    let n = unsafe { bfcore_postfix(array(powers), output(&mut out)) };
    out.truncate(n as usize);
    out
}
fn bytes(src: &[u8]) -> Array {
    Array {
        data: src.as_ptr().cast(),
        len: i32::try_from(src.len()).unwrap(),
        cap: 0,
    }
}
pub(crate) fn scan(src: &[u8], out: &mut [i32]) -> i32 {
    unsafe { bfcore_scan(bytes(src), output(out)) }
}
pub(crate) fn token_info(src: &[u8], spans: &[i32], info: &mut [i32]) -> i32 {
    unsafe { bfcore_token_info(bytes(src), array(spans), output(info)) }
}
pub(crate) fn binary(op: &str, class: i32) -> i32 {
    let op = CString::new(op).unwrap();
    unsafe { bfcore_binary_rule(op.as_ptr(), class) }
}
pub fn version_status(active: bool, installed: bool) -> i32 {
    unsafe { bfcore_status(active.into(), installed.into()) }
}
pub fn plan(cmd: &str, argc: usize, steps: &mut [i32; 5]) -> i32 {
    let Ok(cmd) = CString::new(cmd) else {
        return -1;
    };
    unsafe { bfcore_plan(cmd.as_ptr(), argc as i32, output(steps)) }
}
pub(crate) fn linear(ops: &[i32], moved: &mut [i32]) -> i32 {
    unsafe { bfcore_linear(array(ops), output(moved)) }
}
pub(crate) fn ownership(
    cfg: &[i32],
    ops: &[i32],
    states: &mut [i32],
    id: i32,
    initial: i32,
) -> i32 {
    unsafe { bfcore_ownership(array(cfg), array(ops), output(states), id, initial) }
}
pub(crate) fn overlap(a: &[i32], b: &[i32]) -> bool {
    unsafe { bfcore_overlap(array(a), 0, array(b), 0) != 0 }
}
pub(crate) fn loan_block(
    events: &[i32],
    areas: &[i32],
    slots: &mut [i32],
) -> Option<(usize, usize)> {
    let mut alias = [0];
    let pos = unsafe {
        bfcore_loan_block(
            array(events),
            array(areas),
            output(slots),
            output(&mut alias),
        )
    };
    (pos >= 0).then_some((pos as usize, alias[0] as usize))
}
pub(crate) fn loan(
    cfg: &[i32],
    ops: &[i32],
    states: &mut [i32],
    alias: i32,
    owner: i32,
    exclusive: bool,
    regions: (&[i32], &[i32]),
) -> i32 {
    unsafe {
        bfcore_loan(
            array(cfg),
            array(ops),
            output(states),
            alias,
            owner,
            exclusive.into(),
            array(regions.0),
            array(regions.1),
        )
    }
}

/// Return signature slices without expanding or dropping unused templates.
pub fn signatures(source: &str) -> crate::Result<Vec<&str>> {
    crate::parser::parse(crate::lexer::lex(source)?)?;
    let mut spans = vec![0; source.len() * 2];
    let n = scan(source.as_bytes(), &mut spans);
    let spans = &spans[..n as usize];
    let mut rows = vec![0; spans.len() + 3];
    let len = unsafe { bfcore_api(bytes(source.as_bytes()), array(spans), output(&mut rows)) };
    Ok(rows[..len as usize]
        .as_chunks::<3>()
        .0
        .iter()
        .map(|r| &source[r[1] as usize..r[2] as usize])
        .collect())
}

pub(crate) fn cycles(offsets: &[i32], edges: &[i32]) -> Vec<i32> {
    let n = offsets.len() - 1;
    let mut workspace = vec![0; n * 6];
    let mut marks = vec![0; n];
    let visited = unsafe {
        bfcore_cycles(
            array(offsets),
            array(edges),
            output(&mut workspace),
            output(&mut marks),
        )
    };
    assert_eq!(visited as usize, n);
    marks
}

#[cfg(test)]
mod tests {
    #[test]
    fn all_small_graphs_agree_with_transitive_closure() {
        // All 65,536 directed graphs on four vertices, including self loops.
        for mask in 0..=u16::MAX {
            let mut path = [[false; 4]; 4];
            let mut edges = vec![];
            let mut offsets = vec![0];
            for (i, row) in path.iter_mut().enumerate() {
                for (j, arc) in row.iter_mut().enumerate() {
                    *arc = mask & (1 << (4 * i + j)) != 0;
                    if *arc {
                        edges.push(j as i32);
                    }
                }
                offsets.push(edges.len() as i32);
            }
            for k in 0..4 {
                for i in 0..4 {
                    for j in 0..4 {
                        path[i][j] |= path[i][k] && path[k][j];
                    }
                }
            }
            let marks = super::cycles(&offsets, &edges);
            for i in 0..4 {
                assert_eq!(marks[i], i32::from(path[i][i]), "mask {mask}, vertex {i}");
            }
        }
    }
}

#[test]
fn direct_ast_matches_postfix_for_every_short_precedence_sequence() {
    for n in 0..=6 {
        for mut code in 0..6u32.pow(n) {
            let powers = (0..n)
                .map(|_| {
                    let next = code % 6;
                    code /= 6;
                    next as i32 + 1
                })
                .collect::<Vec<_>>();
            assert_eq!(
                reductions(&powers),
                reference_reductions(&powers),
                "{powers:?}"
            );
        }
    }
}
