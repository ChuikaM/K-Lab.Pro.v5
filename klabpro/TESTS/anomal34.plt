# -----------------------------------------------------------------
# вывод исходного графика и найденного линейного участка
# 
# -----------------------------------------------------------------

set zeroaxis
set grid
stats 'anomal1.csv' using 2 name "STATS_X"
stats 'anomal1.csv' using 3 name "STATS_Y"
set xrange  [0            : STATS_X_max    ]
set yrange  [STATS_Y_min  : STATS_Y_max*1.5]

plot 'anomal1.csv' using 2:3 w l lt rgb "gray"  title "Deviator(epsylon1) original"              axis x1y1, \
     'anomal1.csv' using 2:4 w l lt rgb "green" title "global approximation of Deviator"         axis x1y1, \
     'anomal2.csv' using 2:3 w p lt rgb "brown" title "reference points to global approximation" axis x1y1, \
     'anomal3.csv' using 2:4 w l lt rgb "blue"  title "global approximation of Deviator"         axis x1y1, \
     'anomal4.csv' using 2:3 w p lt rgb "red"   title "reference points to global approximation" axis x1y1


           
