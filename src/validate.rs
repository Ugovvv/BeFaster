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
    options: &super::Options,
) -> Result<u8> {
    let budget = options.steps.unwrap_or(1_000_000);
    let (lo, hi) = options.range.unwrap_or((-16, 16));
    if lo > hi || i64::from(hi) - i64::from(lo) >= 1024 {
        return Err("use --range INÍCIO FIM com 1 a 1024 entradas i32".into());
    }
    let debug_c = options
        .native
        .then(|| bfster::backend::emit(program, source, false));
    for f in &mut program.functions {
        fold::optimize(&mut f.body);
    }
    let after = match lower(program, source) {
        Ok(image) => image,
        Err(LowerError::Invalid(msg) | LowerError::Unsupported(msg)) => return Err(msg.into()),
    };
    let mut engines = vec!["mir", "mir-fold"];
    let mut native = None;
    if options.native || options.x64 {
        let mut suite = super::validate_native::Engines::new()?;
        if options.x64 {
            for (name, image) in [("x64-debug", before), ("x64-release", &after)] {
                let assembly = match image.emit_linux_x64(name == "x64-release") {
                    Ok(asm) => asm,
                    Err(reason) => {
                        println!(
                            "{}",
                            json!({"status":"unsupported","engine":name,"reason":reason})
                        );
                        return Ok(2);
                    }
                };
                suite.add_asm(name, &assembly)?;
            }
        }
        if let Some(code) = debug_c {
            suite.add_c(&code, false)?;
            suite.add_c(&bfster::backend::emit(program, source, true), true)?;
        }
        native = Some(suite);
    }
    if let Some(suite) = &native {
        engines.extend(suite.names());
    }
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
            Ok((a, _)) => {
                if let Some(suite) = &native {
                    match suite.compare(x, &a) {
                        Ok(None) => {}
                        Ok(Some(diff)) => {
                            println!("{diff}");
                            return Ok(1);
                        }
                        Err(err) => {
                            println!(
                                "{}",
                                json!({"status":"inconclusive","arg0":x,"reason":err.to_string()})
                            );
                            return Ok(3);
                        }
                    }
                }
                if a["result"]["trap"].is_string() {
                    traps += 1;
                    first.get_or_insert_with(|| json!({"arg0":x,"observed":a}));
                }
            }
        }
    }
    println!(
        "{}",
        json!({"status":"equivalent_on_range","engines":engines,"min":lo,"max":hi,"cases":i64::from(hi)-i64::from(lo)+1,"traps":traps,"first_trap":first})
    );
    Ok(0)
}
