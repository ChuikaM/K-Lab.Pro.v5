# -----------------------------------------------------------------
# вывод исходного графика и найденного линейного участка
# 
# -----------------------------------------------------------------

set zeroaxis
set grid
stats 'partline.csv' using 2 name "STATS_X"
stats 'partline.csv' using 3 name "STATS_Y"
stats 'partline.csv' using 4 name "STATS_Y2"
set xrange  [0            : STATS_X_max    ]
set yrange  [STATS_Y_min  : STATS_Y_max*1.5]
set y2range [STATS_Y2_min : STATS_Y2_max   ]

set yrange [STATS_Y_min:STATS_Y_max*1.5]

plot 'partline.csv' using 2:3 w l lt rgb "gray"  title "Deviator(epsylon1) original"         axis x1y1, \
     'partline.csv' using 2:4 w l lt rgb "brown" title "Tangent line to Deviator(epsylon1)"  axis x1y1
     
           
