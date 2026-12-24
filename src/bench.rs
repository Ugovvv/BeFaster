use crate::Result;
use serde_json::json;
use std::{path::Path, process::Command, time::Instant};

#[derive(Default)]
pub struct Options {
    pub runs: Option<usize>,
    pub goal: Option<f64>,
    pub json: bool,
    pub expect: Option<String>,
}

fn median(sorted: &[f64]) -> f64 {
    let n = sorted.len();
    (sorted[(n - 1) / 2] + sorted[n / 2]) * 0.5
}

pub fn run(binary: &Path, source: &Path, args: &[String], opts: &Options) -> Result<u8> {
    let count = opts.runs.unwrap_or(21);
    if !(1..=10000).contains(&count) {
        return Err("--runs deve estar entre 1 e 10000".into());
    }
    if opts.goal.is_some_and(|ms| !ms.is_finite() || ms <= 0.0) {
        return Err("--goal-ms deve ser positivo e finito".into());
    }
    let mut raw = Vec::with_capacity(count);
    let mut reference = opts.expect.as_ref().map(|s| format!("{s}\n").into_bytes());
    for i in 0..(count + 2) {
        let start = Instant::now();
        let output = Command::new(binary).args(args).output()?;
        let elapsed = start.elapsed().as_secs_f64() * 1000.;
        if !output.status.success() {
            return Err(format!(
                "programa falhou ({}): {}",
                output.status,
                String::from_utf8_lossy(&output.stderr)
            )
            .into());
        }
        if let Some(expected) = &reference {
            if output.stdout != *expected {
                return Err(format!("saída divergente na execução {}", i + 1).into());
            }
        } else {
            reference = Some(output.stdout)
        }
        if i >= 2 {
            raw.push(elapsed)
        }
    }
    let mut sorted = raw.clone();
    sorted.sort_by(f64::total_cmp);
    let med = median(&sorted);
    let p95 = sorted[(95 * count).div_ceil(100) - 1];
    let mut deviations = raw.iter().map(|ms| (ms - med).abs()).collect::<Vec<_>>();
    deviations.sort_by(f64::total_cmp);
    let mad = median(&deviations);
    let passed = opts.goal.map(|goal| p95 < goal);
    let stdout = String::from_utf8(reference.unwrap())?;
    if opts.json {
        println!(
            "{}",
            json!({"bfster":env!("CARGO_PKG_VERSION"),"source":source,"args":args,"profile":"release",
            "runs":count,"warmups":2,"median_ms":med,"p95_ms":p95,"mad_ms":mad,"raw_ms":raw,
            "goal_ms":opts.goal,"passed":passed,"stdout":stdout})
        );
    } else {
        println!(
            "{} | release | {count} execuções após 2 aquecimentos",
            source.display()
        );
        println!("Mediana {med:.3} ms | MAD {mad:.3} ms | p95 {p95:.3} ms");
        if let Some(goal) = opts.goal {
            let status = if p95 < goal {
                "atingida"
            } else {
                "não atingida"
            };
            println!("Meta p95 < {goal} ms — {status}");
        }
        print!("{stdout}");
    }
    Ok(if passed == Some(false) { 2 } else { 0 })
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn median_even_and_odd() {
        assert_eq!(median(&[1., 3., 5., 9.]), 4.);
        assert_eq!(median(&[1., 3., 9.]), 3.);
    }
}
