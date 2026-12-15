set terminal pdfcairo enhanced font "Arial,12"
set output "OUTPUT/graph.pdf"
set title "График функции и касательной"
set xlabel "x"
set ylabel "y"
set xrange [-50:50]
set yrange [-50:50]
set grid
f(x) = sin(x**2.0) + (3.0*x**3.0 - 2.0*x + 5.0) / (x**2.0 + 1.0)
plot f(x) with lines lw 2 lc rgb "#9900ad" title "f(x)", \
     -2.36678157130806*x + 15.5124631991659 with lines lw 2 lc rgb "#008000" title "касательная в точке 3"
set output
