//! Per request, no process-global counters. Disabled traces never read the clock.
use std::{collections::BTreeMap, time::Instant};

#[derive(Default)]
pub struct Trace {
    pub(crate) analysis_file: Option<std::path::PathBuf>,
    start: Option<Instant>,
    last: Option<Instant>,
    pub phase: &'static str,
    times: BTreeMap<&'static str, u64>,
    pub counts: BTreeMap<&'static str, usize>,
}
impl Trace {
    pub fn new(enabled: bool) -> Self {
        let start = enabled.then(Instant::now);
        Self {
            analysis_file: None,
            start,
            last: start,
            phase: "read",
            times: Default::default(),
            counts: Default::default(),
        }
    }
    pub fn cache_analysis(&mut self, file: &std::path::Path) {
        self.analysis_file = Some(file.to_owned());
    }
    pub fn enter(&mut self, phase: &'static str) {
        if let Some(last) = self.last {
            let now = Instant::now();
            *self.times.entry(self.phase).or_default() +=
                now.duration_since(last).as_nanos() as u64;
            self.last = Some(now);
        }
        self.phase = phase;
    }
    pub fn count(&mut self, key: &'static str, n: usize) {
        if self.start.is_some() {
            self.counts.insert(key, n);
        }
    }
}
impl Drop for Trace {
    fn drop(&mut self) {
        if let Some(start) = self.start {
            self.enter("end");
            eprintln!(
                "{}",
                serde_json::json!({"schema":"bfster.timings.v1","ns":self.times,"counts":self.counts,"total_ns":start.elapsed().as_nanos() as u64})
            );
        }
    }
}
