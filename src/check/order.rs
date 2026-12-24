//! Intern type names once. BeFaster decides which by-value types can be
//! constructed and bounds destructor depth and expanded field count.
use super::ast::Declaration;
use crate::Result;
use std::collections::HashMap;

pub(super) fn resolve(types: Vec<Declaration>) -> Result<Vec<Declaration>> {
    if types.is_empty() {
        return Ok(types);
    }
    let mut index = HashMap::with_capacity(types.len());
    let mut nodes = Vec::with_capacity(types.len() * 4);
    let mut edges = Vec::new();
    for (id, ty) in types.iter().enumerate() {
        if index.insert(ty.name.text.as_str(), id).is_some() {
            return Err(ty.name.err("tipo duplicado ou reservado"));
        }
        nodes.extend([ty.members.len() as i32, 0, -1, 1]);
    }
    for (id, ty) in types.iter().enumerate() {
        for (_, field) in &ty.members {
            let Some(child) = field.as_ref().and_then(|t| index.get(t.text.as_str())) else {
                continue;
            };
            let link = 4 * child + 2;
            let prev = nodes[link];
            nodes[link] = edges.len() as i32;
            edges.extend([id as i32, prev]);
            nodes[4 * id + 1] += 1;
        }
    }
    let mut order = vec![0; types.len()];
    let rc = crate::native::type_order(&mut nodes, &edges, &mut order);
    if rc != 0 {
        let t = &types[order[0] as usize].name;
        return Err(t.err(match rc {
            -1 => "tipo composto grande demais (limite de 65536 campos expandidos)",
            -2 => "tipo recursivo por valor ou dependência de um ciclo",
            _ => "profundidade de tipos excedida (limite de 64 níveis)",
        }));
    }
    let mut slots: Vec<_> = types.into_iter().map(Some).collect();
    Ok(order
        .into_iter()
        .map(|i| {
            slots[i as usize]
                .take()
                .expect("tipo repetido na ordem nativa")
        })
        .collect())
}
