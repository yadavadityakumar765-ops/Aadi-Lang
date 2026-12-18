# Aadi microbenchmarks
 Linux-6.18.64-x86_64-with-glibc2.41 x86_64

One warm-up, seven samples per cell. Compilation includes process startup and disk I/O. Execution excludes parsing and compilation. The final requested collection counts toward collections. Peak RSS and dynamic instruction count unavailable.

|example|engine|median_ms|stdev_ms|compile_cli_ms|bytes|collections|
|---|---|---|---|---|---|---|
|fibonacci|ast-O0|2.1048|0.891665|—|—|1|
|fibonacci|vm-O0|0.172526|0.038345|2.5242|388|1|
|fibonacci|vm-O2|0.177643|0.063167|2.7943|388|1|
|iterative|ast-O0|0.038377|0.008116|—|—|1|
|iterative|vm-O0|0.04024|0.051674|2.6589|519|1|
|iterative|vm-O2|0.043594|0.004031|2.424|519|1|
|sieve|ast-O0|0.312363|0.108332|—|—|1|
|sieve|vm-O0|0.107049|0.03326|2.5385|1035|1|
|sieve|vm-O2|0.124784|0.088385|2.5086|1035|1|
|merge_sort|ast-O0|0.199034|0.039084|—|—|1|
|merge_sort|vm-O0|0.104795|0.03774|2.5744|1774|1|
|merge_sort|vm-O2|0.102282|0.01551|2.4637|1774|1|
|matrix_multiplication|ast-O0|0.07447|0.113781|—|—|1|
|matrix_multiplication|vm-O0|0.058407|0.008384|2.7568|1219|1|
|matrix_multiplication|vm-O2|0.07413|0.048822|3.014|1219|1|
|reversal|ast-O0|0.035253|0.004889|—|—|1|
|reversal|vm-O0|0.028232|0.002228|2.1633|471|1|
|reversal|vm-O2|0.031537|0.033392|2.1389|471|1|
|gc|ast-O0|0.951148|0.28118|—|—|8|
|gc|vm-O0|0.826284|0.16229|2.6242|407|8|
|gc|vm-O2|0.929656|0.070086|2.6115|407|8|
|binary_power|ast-O0|0.029053|0.004543|—|—|1|
|binary_power|vm-O0|0.032358|0.03785|2.6851|591|1|
|binary_power|vm-O2|0.037335|0.071798|2.4765|591|1|

![Execution timings](timings.svg)
