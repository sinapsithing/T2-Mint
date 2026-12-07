# Statistical core
Bounded series of up to 4096 observations. Nonnegative numeric telemetry only, within uint64 range; missing and invalid observations reduce coverage. Welford population variance, standard deviation, exact input extrema and sample-index EWMA. Floating-point mean and variance are approximate; EWMA skips missing values and is not time normalized. Negative temperatures require a separate signed metric contract. No trend, quantiles, entropy, anomaly classification or prediction authority yet.

Optional dioe-history --summary adds host and per-PCI-address GPU statistics. Coverage denominator is accepted records, not attempted samples. PCI addresses are session-local identities, not durable device identifiers. Duplicate addresses in a snapshot are treated as missing. Thermal metrics excluded pending signed contract.

Temporal core: linearly interpolated empirical P50/P95/P99 (index (n-1)*p), unweighted ordinary least squares slope in metric units per second, relative monotonic nanoseconds, missing values excluded. Strictly increasing timestamps required. No forecast, confidence interval or time-weighted quantile. Core not yet wired into CLI summaries.
