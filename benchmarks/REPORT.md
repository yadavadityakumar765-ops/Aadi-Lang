# Aadi microbenchmarks
 Linux-6.18.64-x86_64-with-glibc2.41 x86_64

One warm-up, seven samples per cell. Compilation includes process startup and disk I/O. Execution excludes parsing and compilation. The final requested collection counts toward collections. Peak RSS and dynamic instruction count unavailable.

|example|engine|median_ms|stdev_ms|compile_cli_ms|bytes|collections|
|---|---|---|---|---|---|---|
|fibonacci|ast-O0|2.90257|0.572251|—|—|1|
|fibonacci|vm-O0|0.189042|0.062305|4.9451|388|1|
|fibonacci|vm-O2|0.171056|0.146961|5.1665|388|1|
|iterative|ast-O0|0.051938|0.002293|—|—|1|
|iterative|vm-O0|0.04702|0.170278|5.3377|519|1|
|iterative|vm-O2|0.050887|0.015838|4.43|519|1|
|sieve|ast-O0|0.457144|0.25929|—|—|1|
|sieve|vm-O0|0.097235|0.070755|6.1533|1035|1|
|sieve|vm-O2|0.102442|0.036522|5.6331|1035|1|
|merge_sort|ast-O0|0.399502|0.194034|—|—|1|
|merge_sort|vm-O0|0.127649|0.065831|5.2346|1774|1|
|merge_sort|vm-O2|0.10842|0.295392|5.3222|1774|1|
|matrix_multiplication|ast-O0|0.073829|0.107989|—|—|1|
|matrix_multiplication|vm-O0|0.070996|0.016152|5.9952|1219|1|
|matrix_multiplication|vm-O2|0.068752|0.046186|3.7028|1219|1|
|reversal|ast-O0|0.037675|0.002485|—|—|1|
|reversal|vm-O0|0.039689|0.002907|4.3618|471|1|
|reversal|vm-O2|0.043153|0.274779|7.8266|471|1|
|gc|ast-O0|1.30618|0.295021|—|—|8|
|gc|vm-O0|1.23934|0.745321|7.1859|407|8|
|gc|vm-O2|0.685886|0.325945|6.7074|407|8|
|binary_power|ast-O0|0.04051|0.440366|—|—|1|
|binary_power|vm-O0|0.131084|0.492294|6.0718|591|1|
|binary_power|vm-O2|0.038728|0.002275|5.2009|591|1|

![Execution timings](timings.svg)
