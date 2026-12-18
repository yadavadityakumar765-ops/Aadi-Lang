"""Run from the project root with a release executable."""
import csv
import json
import platform
import statistics
import subprocess
import sys
import tempfile
import time
from pathlib import Path

binary = sys.argv[1]
rows = []
expected = json.loads(Path("examples/expected.json").read_text())


def measure(*args):
    start = time.perf_counter_ns()
    p = subprocess.run([binary, *args], capture_output=True, text=True, check=True)
    return (time.perf_counter_ns()-start)/1e6, p


with tempfile.TemporaryDirectory() as d:
    bc = Path(d)/"bench.aadiBC"
    for name in ["fibonacci", "iterative", "sieve", "merge_sort",
                 "matrix_multiplication", "reversal", "gc", "binary_power"]:
        source = Path("examples")/(name+".aadi")
        for engine, level in [("ast","-O0"), ("vm","-O0"), ("vm","-O2")]:
            times, builds = [], []
            for i in range(8):
                if engine == "vm":
                    elapsed, _ = measure("compile",source,level,"-o",bc)
                    builds.append(elapsed)
                _, p = measure("benchmark", source, "--engine="+engine, level,"--gc-stats")
                assert p.stdout == expected[name]+"\n"
                times.append(float(p.stderr.split()[0]))
            rows.append(dict(example=name, engine=engine+level,
                             median_ms=statistics.median(times[1:]),
                             stdev_ms=round(statistics.stdev(times[1:]),6),
                             compile_cli_ms=round(statistics.median(builds[1:]),4) if builds else None,
                             bytes=bc.stat().st_size if builds else None,
                             collections=int(p.stderr.split("collections=")[1].split()[0])))
out = Path("benchmarks")
(out/"results.json").write_text(json.dumps(rows,indent=2)+"\n")
with (out/"results.csv").open("w") as f:
    writer = csv.DictWriter(f,fieldnames=rows[0],lineterminator="\n")
    writer.writeheader()
    writer.writerows(rows)
with (out/"REPORT.md").open("w") as f:
    print("# Aadi microbenchmarks\n",platform.platform(),platform.machine(),file=f)
    print("\nOne warm-up, seven samples per cell. Compilation includes process startup and disk I/O. Execution excludes parsing and compilation. The final requested collection counts toward collections. Peak RSS and dynamic instruction count unavailable.\n",file=f)
    print("|"+"|".join(rows[0])+"|\n|"+"---|"*len(rows[0]),file=f)
    for row in rows:
        print("|"+"|".join(str(v) if v is not None else "—" for v in row.values())+"|",file=f)

# A log scale keeps small examples visible beside recursive workloads.
import math
with (out/"timings.svg").open("w") as chart:
    chart.write('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 760 710"><rect width="100%" height="100%" fill="#151d2b"/><g fill="white" font-family="monospace" font-size="13"><text x="18" y="28">Aadi • median execution time in µs (log scale)</text>')
    for i, row in enumerate(rows):
        y = 58+i*27
        us = row["median_ms"]*1000
        width = 95*math.log10(1+us)
        color = ["#68ddc8","#88baff","#ffa864"][i%3]
        chart.write(f'<text x="18" y="{y}">{row["example"]} {row["engine"]}</text><rect x="270" y="{y-11}" width="{width}" height="12" fill="{color}"/><text x="665" y="{y}">{us:.2f}</text>')
    chart.write('</g></svg>\n')
with (out/"REPORT.md").open("a") as f:
    f.write("\n![Execution timings](timings.svg)\n")
