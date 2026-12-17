# Aadi microbenchmarks
 Linux-6.18.64-x86_64-with-glibc2.41 x86_64

One warm-up, seven samples per cell. Compilation includes process startup and disk I/O. Execution excludes parsing and compilation. The final requested collection counts toward collections. Peak RSS and dynamic instruction count unavailable.

|example|engine|median_ms|stdev_ms|compile_cli_ms|bytes|collections|
|---|---|---|---|---|---|---|
|fibonacci|ast-O0|3.05622|0.872325|—|—|1|
|fibonacci|vm-O0|0.246946|0.0768|5.1618|388|1|
|fibonacci|vm-O2|0.246253|0.096645|3.0849|388|1|
|iterative|ast-O0|0.053202|0.013189|—|—|1|
|iterative|vm-O0|0.038166|0.0154|3.5631|519|1|
|iterative|vm-O2|0.041324|0.052025|4.1639|519|1|
|sieve|ast-O0|0.277332|0.287894|—|—|1|
|sieve|vm-O0|0.119959|0.029645|4.0846|1034|1|
|sieve|vm-O2|0.093996|0.087293|3.7964|1034|1|
|merge_sort|ast-O0|0.22165|0.047892|—|—|1|
|merge_sort|vm-O0|0.132263|0.113381|3.8351|1773|1|
|merge_sort|vm-O2|0.134196|0.314572|4.1572|1773|1|
|matrix_multiplication|ast-O0|0.059005|0.01165|—|—|1|
|matrix_multiplication|vm-O0|0.05577|0.072193|4.9452|1217|1|
|matrix_multiplication|vm-O2|0.073084|0.089433|3.3803|1217|1|
|reversal|ast-O0|0.029429|0.035604|—|—|1|
|reversal|vm-O0|0.030374|0.017221|3.943|471|1|
|reversal|vm-O2|0.029188|0.006082|3.9829|471|1|
|gc|ast-O0|0.916624|0.216156|—|—|8|
|gc|vm-O0|1.06738|0.462911|3.481|407|8|
|gc|vm-O2|0.740474|0.217256|3.0835|407|8|
|binary_power|ast-O0|0.034334|0.020789|—|—|1|
|binary_power|vm-O0|0.037598|0.035077|3.9734|591|1|
|binary_power|vm-O2|0.033644|0.053012|3.2585|591|1|

![Execution timings](timings.svg)
