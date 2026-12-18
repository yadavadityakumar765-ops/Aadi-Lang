# Aadi microbenchmarks
 Linux-6.18.64-x86_64-with-glibc2.41 x86_64

One warm-up, seven samples per cell. Compilation includes process startup and disk I/O. Execution excludes parsing and compilation. The final requested collection counts toward collections. Peak RSS and dynamic instruction count unavailable.

|example|engine|median_ms|stdev_ms|compile_cli_ms|bytes|collections|
|---|---|---|---|---|---|---|
|fibonacci|ast-O0|1.84066|0.158481|—|—|1|
|fibonacci|vm-O0|0.158664|0.029915|2.3825|388|1|
|fibonacci|vm-O2|0.158315|0.084691|2.4024|388|1|
|iterative|ast-O0|0.040009|0.136234|—|—|1|
|iterative|vm-O0|0.03441|0.008915|2.2928|519|1|
|iterative|vm-O2|0.035884|0.010733|2.2449|519|1|
|sieve|ast-O0|0.339252|0.742583|—|—|1|
|sieve|vm-O0|0.097214|0.054076|3.4272|1035|1|
|sieve|vm-O2|0.085647|0.003981|2.8902|1035|1|
|merge_sort|ast-O0|0.208358|0.035601|—|—|1|
|merge_sort|vm-O0|0.088101|0.024321|2.3625|1774|1|
|merge_sort|vm-O2|0.113738|0.185647|2.7134|1774|1|
|matrix_multiplication|ast-O0|0.060449|0.059142|—|—|1|
|matrix_multiplication|vm-O0|0.051156|0.34982|2.3888|1219|1|
|matrix_multiplication|vm-O2|0.052628|0.002116|2.4054|1219|1|
|reversal|ast-O0|0.026199|0.001079|—|—|1|
|reversal|vm-O0|0.030915|0.083049|2.4013|471|1|
|reversal|vm-O2|0.029253|0.016024|2.6008|471|1|
|gc|ast-O0|0.910058|0.160244|—|—|8|
|gc|vm-O0|0.785994|0.791914|2.4116|407|8|
|gc|vm-O2|0.671454|1.019191|3.0069|407|8|
|binary_power|ast-O0|0.032358|0.107367|—|—|1|
|binary_power|vm-O0|0.027641|0.019592|2.1833|591|1|
|binary_power|vm-O2|0.025798|0.028241|1.9336|591|1|

![Execution timings](timings.svg)
