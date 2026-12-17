# Reproducing measurements

Run python3 benchmarks/run.py build-release/aadi from the root. The timer surrounds execution after compilation. VM compilation uses a separate wall clock measurement. Each sample checks expected output. See [measurements](../benchmarks/REPORT.md). Small workloads are sensitive to scheduling noise.
