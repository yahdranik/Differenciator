set terminal pdfcairo enhanced font "Arial,12"
set output "OUTPUT/graph.pdf"
set title "График данной функции" 
set xlabel "x"
set ylabel "y"
set xrange [-50:50]
set yrange [-50:50]
set grid
f(x) = x**2*sin(x) + log(x) / x + 1 - atan(x**3)
plot f(x) with lines lw 2 lc rgb "#9900ad" title " y = 2x клянусь" 
set output
