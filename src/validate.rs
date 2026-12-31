//! Translation validation for a finite input domain, never a universal proof.
use super::Result;
use bfster::{
    fold,
    hir::Program,
    mir::executable::{Failure, Image, LowerError, lower},
};
use serde_json::json;
use std::io::{self, Write};

#[derive(Default)]
struct Output(Vec<u8>);
impl Write for Output {
    fn write(&mut self, data: &[u8]) -> io::Result<usize> {
        if self.0.len() + data.len() > 65536 {
            return Err(io::Error::other("limite de saída"));
        }
        self.0.extend_from_slice(data);
        Ok(data.len())
    }
    fn flush(&mut self) -> io::Result<()> {
        Ok(())
    }
}

fn observe(image: &Image, arg: i32, budget: u64) -> Result<serde_json::Value> {
    let mut out = Output::default();
    let outcome = match image.run(&[arg.to_string()], &mut out, budget) {
        Ok(r) => {
            json!({"exit":r.status,"allocations":r.allocations,"drops":r.drops,"live_bytes":r.live_bytes,"collections":r.collections,"reclaimed":r.reclaimed})
        }
        Err(Failure::Trap(line, reason)) => json!({"trap":reason,"line":line}),
        Err(other) => return Err(format!("{other:?}").into()),
    };
    Ok(json!({"result":outcome,"stdout":String::from_utf8(out.0)?}))
}

pub fn run(
    before: &Image,
    program: &mut Program,
    source: &str,
    range: Option<(i32, i32)>,
    budget: u64,
) -> Result<u8> {
    let (lo, hi) = range.unwrap_or((-16, 16));
    if lo > hi || i64::from(hi) - i64::from(lo) >= 1024 {
        return Err("use --range INÍCIO FIM com 1 a 1024 entradas i32".into());
    }
    for f in &mut program.functions {
        fold::optimize(&mut f.body);
    }
    let after = match lower(program, source) {
        Ok(image) => image,
        Err(LowerError::Invalid(msg) | LowerError::Unsupported(msg)) => return Err(msg.into()),
    };
    let mut traps = 0;
    let mut first = None;
    for x in lo..=hi {
        let pair = observe(before, x, budget).and_then(|a| Ok((a, observe(&after, x, budget)?)));
        match pair {
            Err(error) => {
                println!(
                    "{}",
                    json!({"status":"inconclusive","arg0":x,"reason":error.to_string()})
                );
                return Ok(3);
            }
            Ok((a, b)) if a != b => {
                println!(
                    "{}",
                    json!({"status":"diverged","arg0":x,"before":a,"after":b})
                );
                return Ok(1);
            }
            Ok((a, _)) if a["result"]["trap"].is_string() => {
                traps += 1;
                first.get_or_insert_with(|| json!({"arg0":x,"observed":a}));
            }
            _ => (),
        }
    }
    println!(
        "{}",
        json!({"status":"equivalent_on_range","min":lo,"max":hi,"cases":i64::from(hi)-i64::from(lo)+1,"traps":traps,"first_trap":first})
    );
    Ok(0)
}
