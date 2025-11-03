#include <math.h>
#include "math_methods.h"

#include <QtCore>

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL
//#define END   goto _END_LABEL  ; _END_LABEL

#include "void_value_work.h"

/*==================================================================*/
/* Класс, реализующий различные функции для математических расчётов */
/*==================================================================*/

double TMathMethods :: MFuncY (double par)
{
    /* если выполняется оптимизация функции одной переменной (Y от X) */
    if      (Optimtype == opttypeY_BY_X) return FuncY (par);

    /* если выполняется оптимизация функции двух переменных (Z от X и Y) */
    /* по одной одной из них - X при фиксированной второй - Y            */
    else if (Optimtype == opttypeZ_BY_X) return FuncZ (par, Yfixed);

    /* если выполняется оптимизация функции двух переменных (Z от X и Y) */
    /* по одной одной из них - Y при фиксированной второй - X            */
    else if (Optimtype == opttypeZ_BY_Y) return FuncZ (Xfixed, par);

    return 0.0;
}

/*------------------------------------------------------------------*/
/**
 * @brief TMathMethods::MaxYByX поиск максимума функции одной переменной
 * @param Xmax
 * @param Ymax
 * @param epsX
 * @param epsY
 * @param IterMaxCnt
 * @param Method
*/
/*------------------------------------------------------------------*/
void TMathMethods:: MaxYByX   (double &Xmax, double &Ymax, double epsX, double epsY, int IterMaxCnt, int Method)
{   /*
VAR: */
    bool exit_flag = false;

    double xa, xb, xc, xd;
    double ya, yb, yc, yd;
    double tau   = 0.618034;
    double tau_1 = 1.0 - 0.618034;
    int cnt = 0;
BEGIN:

    Q_UNUSED (Method)

//  if (FuncY == 0) return;

    /* реализация метода золотого сечения */

    xa = X0;
    xb = XK;
    ya = MFuncY (xa);
    yb = MFuncY (xb);

    xc = xa + (xb - xa) * tau_1;
    xd = xa + (xb - xa) * tau  ;
    yc = MFuncY (xc);
    yd = MFuncY (xd);

    while (!exit_flag)
    {
        double delta_x;
        double delta_y;

        cnt ++ ;

        delta_x = (xc > xd) ? (xc-xd) : (xd-xc);
        delta_y = (yc > yd) ? (yc-yd) : (yd-yc);

        if (cnt > IterMaxCnt)
        {
            exit_flag = 1;
        }
        else if (delta_x <= epsX)
        {
            exit_flag = 1;
        }
        else if ((delta_y <= epsY) && (yc >= ya) && (yc >= yb))
        {
            exit_flag = 1;
        }
        else if ((ya > yd) && (ya > yc) && (ya > yb))
        {
            xb = xd; yb = yd;
            xd = xc; yd = yc;
            xc = xa + (xb - xa) * tau_1;
            yc = MFuncY (xc);
        }
        else if ((yb > yc) && (yb > yd))
        {
            xa = xc; ya = yc;
            xc = xd; yc = yd;
            xd = xa + (xb - xa) * tau  ;
            yd = MFuncY (xd);
        }
        else if (yc > yd)
        {
            xb = xd; yb = yd;
            xd = xc; yd = yc;
            xc = xa + (xb - xa) * tau_1;
            yc = MFuncY (xc);
        }
        else
        {
            xa = xc; ya = yc;
            xc = xd; yc = yd;
            xd = xa + (xb - xa) * tau  ;
            yd = MFuncY (xd);
        }
    }
    goto END;

END:
    Xmax = (xc + xd) / 2.0;
    Ymax = (yc + yd) / 2.0;

    return;
}




/*
static double ZWithFixedY (double x)
{
    int i = (int) x;
    return yyy_model->data (yyy_model->index (i, TDataBase :: fldidxmodEXPDATA_SIGMA_1)).toDouble ();
}
*/
/*------------------------------------------------------------------*/
/**
 * @brief TMathMethods::MaxYByX поиск максимума функции двух переменных
 * @param Xmax
 * @param Ymax
 * @param Zmax
 * @param epsX
 * @param epsY
 * @param epsZ
 * @param IterMaxCnt
 * @param Method
*/
/*------------------------------------------------------------------*/
void TMathMethods:: MaxZByXY   (double &Xmax, double &Ymax, double &Zmax, double epsX, double epsY, double epsZ, int IterMaxCnt, int Method)
{   /*
VAR: */
    bool exit_flag = false;

    double x_cur, x_new;
    double y_cur, y_new;
    double z_cur, z_new;

    double z_chk_max; /* контрольное значение, которое следует превзойти или хотя бы достигнуть в процессе оптимизации */
    double z_chk;

    double tau   = 0.618034;
    double tau_1 = 1.0 - 0.618034;
    int cnt = 0;
/*
    TMathMethods mX;
    TMathMethods mY;
*/
BEGIN:
    Q_UNUSED (tau)
    Q_UNUSED (Method)

    if (FuncZ == 0) return;

    /* реализация метода покоординатного подъёма */

    /* выбор начальной точки */
    x_cur = X0 + (XK - X0) * tau_1;
    y_cur = Y0 + (YK - Y0) * tau_1;
    z_cur = FuncZ (x_cur, y_cur);
/*
    mX.SetRangeX (X0, XK);
    mY.SetRangeX (Y0, YK);
*/
    /* нахождение контрольного значения, с которым сравнивается достигаемый результат */
    z_chk_max = z_cur;
    z_chk = FuncZ (   X0,    Y0); if (z_chk > z_chk_max) z_chk_max = z_chk;
    z_chk = FuncZ (   XK,    Y0); if (z_chk > z_chk_max) z_chk_max = z_chk;
    z_chk = FuncZ (   X0,    YK); if (z_chk > z_chk_max) z_chk_max = z_chk;
    z_chk = FuncZ (   XK,    YK); if (z_chk > z_chk_max) z_chk_max = z_chk;
    z_chk = FuncZ (x_cur,    Y0); if (z_chk > z_chk_max) z_chk_max = z_chk;
    z_chk = FuncZ (x_cur,    YK); if (z_chk > z_chk_max) z_chk_max = z_chk;
    z_chk = FuncZ (   X0, y_cur); if (z_chk > z_chk_max) z_chk_max = z_chk;
    z_chk = FuncZ (   XK, y_cur); if (z_chk > z_chk_max) z_chk_max = z_chk;

    while (!exit_flag)
    {
        double delta_x;
        double delta_y;
        double delta_z;

        /* поиск максимума по координате X */
        Optimtype = opttypeZ_BY_X;    /* оптимизация функции двух переменных (Z от X и Y) по одной одной из них - X при фиксированной второй - Y */
        Yfixed = y_cur;
//      mX.MaxYByX (x_new, z_new);
        MaxYByX (x_new, z_new);
        /* поиск максимума по координате Y */
        Optimtype = opttypeZ_BY_Y;    /* оптимизация функции двух переменных (Z от X и Y) по одной одной из них - Y при фиксированной второй - X */
        Xfixed = x_new;               /* x фиксируется на новом значении - найденном выше частном оптимуме */
//      mX.MaxYByX (y_new, z_new);
        MaxYByX (y_new, z_new);

        delta_x = (x_new > x_cur) ? (x_new-x_cur) : (x_cur-x_new);
        delta_y = (y_new > y_cur) ? (y_new-y_cur) : (y_cur-y_new);
        delta_z = (z_new > z_cur) ? (z_new-z_cur) : (z_cur-z_new);

        /* проверка на максимальное число итераций */
        cnt ++ ;
        if (cnt > IterMaxCnt)
        {
            exit_flag = 1;
        }
        /* проверка на близость новых и старых значений координат X и Y */
        if ((delta_x < epsX) && (delta_y < epsY))
        {
            exit_flag = 1;
        }
        /* проверка на близость новых и старых значений координаты Z */
        if ((delta_z < epsZ) && (z_new > z_chk_max))
        {
            exit_flag = 1;
        }
        /* если требуется продолжать процесс, то делаем новую точку текущею */
        x_cur = x_new;
        y_cur = y_new;
    }
    goto END;

END:
    Xmax = (x_cur + x_new) / 2.0;
    Ymax = (y_cur + y_new) / 2.0;
    Zmax = (z_cur + z_new) / 2.0;

    /* возвращаем стандартный тип оптимизации: оптимизация функции одной переменной (Y от X) */
    Optimtype = opttypeY_BY_X;

    return;
}

/*------------------------------------------------------------------*/
/**
 * @brief TMathMethods::FindXByY
 * @param X
 * @param Y
 * @param epsX
 * @param epsY
 * @param IterMaxCnt
 * @param Method
 */
void TMathMethods :: FindXByY  (double &X, double Y, double epsX, double epsY, int IterMaxCnt, int Method)
{   /*
VAR: */
    bool exit_flag = false;

    double xa, xb, xc, xd;
    double ya, yb, yc, yd;
    double tau   = 0.618034;
    double tau_1 = 1.0 - 0.618034;
    int cnt = 0;
BEGIN:

    Q_UNUSED (yd)
    Q_UNUSED (Method)

//  if (FuncY == 0) return;

    Optimtype = opttypeY_BY_X;

    /* реализация метода золотого сечения */

    xa = X0;
    xb = XK;
    ya = MFuncY (xa);
    yb = MFuncY (xb);

    xc = xa + (xb - xa) * tau_1;
    xd = xa + (xb - xa) * tau  ;
    yc = MFuncY (xc);
    yd = MFuncY (xd);

    while (!exit_flag)
    {
        double delta_x;
        double delta_y;

        cnt ++ ;

        delta_x = (xa > xb) ? (xa-xb) : (xb-xa);
        delta_y = (ya > yb) ? (ya-yb) : (yb-ya);

        if (cnt > IterMaxCnt)
        {
            exit_flag = 1;
        }
        else if (delta_x <= epsX)
        {
            exit_flag = 1;
        }
        else if ((delta_y <= epsY))
        {
            exit_flag = 1;
        }
        else if ((Y > ya) && (Y > yb) /*&& (Y > yc)*/) // алгоритм рассчитан на решение уравнений на монотонных функци.
        {
            exit_flag = 1;
        }
        else if ((Y < ya) && (Y < yb) /*&& (Y < yc)*/) // алгоритм рассчитан на решение уравнений на монотонных функциях
        {
            exit_flag = 1;
        }
        else if ((ya >= Y) && (yc >= Y))
        {
            xa = xc; ya = yc;
            xc = xa + (xb - xa) * tau_1;
            yc = MFuncY (xc);
        }
        else if ((ya >= Y) && (yc <= Y))
        {
            xb = xc; yb = yc;
            xc = xa + (xb - xa) * tau_1;
            yc = MFuncY (xc);
        }
        else if ((ya <= Y) && (yc <= Y))
        {
            xa = xc; ya = yc;
            xc = xa + (xb - xa) * tau_1;
            yc = MFuncY (xc);
        }
        else if ((ya <= Y) && (yc >= Y))
        {
            xb = xc; yb = yc;
            xc = xa + (xb - xa) * tau_1;
            yc = MFuncY (xc);
        }
    }
    goto END;

END:
/*
    Xmax = (xa + xb) / 2.0;
    Ymax = (ya + yb) / 2.0;
*/
    X = (xa + xb) / 2.0;

    return;
}

/*------------------------------------------------------------------*/
/**
 * @brief TMathMethods::FindInVectorsYByX
 * @param x
 * @param y
 * @param x_val
 * @return
 */
double TMathMethods :: FindInVectorsYByX (QVector <double> x, QVector <double> y, double x_val)
{   /*
VAR: */
    int i, imax;
    double y_val = 0.0;
BEGIN:
    imax = x.size ();
    if (y.size() < imax) imax = y.size ();

    if      (imax <  1) {y_val = 0.0;                        goto END;}
    else if (imax == 1) {y_val = (x[0]==x_val) ? y[0] : 0.0; goto END;}

    for (i=1; i<imax; i++)
    {
        if      ( x[i]  == x_val)                    {y_val = y[i]; break;}
        else if ((x[i-1] < x_val) && (x[i] > x_val)) {y_val = y[i]; break;}
        else if ((x[i-1] > x_val) && (x[i] < x_val)) {y_val = y[i]; break;}
    }
END:
    return y_val;
}

/*------------------------------------------------------------------*/
/**
 * @brief FindInVectorsYByXWithY2
 * @param x
 * @param y
 * @param y2
 * @param x_val
 * @param y2_val
 * @return
 */
double TMathMethods :: FindInVectorsYByXWithY2 (QVector <double> x, QVector <double> y, QVector <double> y2, double x_val, double y2_val)
{   /*
VAR: */
    int i, imax;
    double y_val = 0.0;
BEGIN:
    imax = x.size ();
    if (y .size() < imax) imax = y .size ();
    if (y2.size() < imax) imax = y2.size ();

    if      (imax <  1) {y_val = 0.0;                        goto END;}
    else if (imax == 1) {y_val = (x[0]==x_val) ? y[0] : 0.0; goto END;}

    for (i=1; i<imax; i++)
    {
        bool x_found  = false;
        bool y2_found = false;

        if      ( x [i]  == x_val )                      {x_found  = true ;}
        else if ((x [i-1] < x_val ) && (x [i] > x_val )) {x_found  = true ;}
        else if ((x [i-1] > x_val ) && (x [i] < x_val )) {x_found  = true ;}

        if      ( y2[i]  == y2_val)                      {y2_found = true ;}
        else if ((y2[i-1] < y2_val) && (y2[i] > y2_val)) {y2_found = true ;}
        else if ((y2[i-1] > y2_val) && (y2[i] < y2_val)) {y2_found = true ;}

        if ((x_found) && (y2_found)) {y_val = y[i]; break;}
    }
END:
    return y_val;
}
/*------------------------------------------------------------------*/
/**
 * @brief TMathMethods::LinearEquationSystemGauss - решение системы
 *        линейных уравнений методом Гаусса. Алгоритм создан с использованием
 *        программных решений, представленных на странице
 *        http://alexeypetrov.narod.ru/C/gauss_about.html
 *        автор Петров Алексей Николаевич, Alexey Nikolayevich Petrov
 * @param N - размерность системы уравнений
 * @param A - указатель на двумерный (NxN) массив коэффициентов системы уравнений
 * @param B - указатель на массив (N) свободных членов уравнений
 * @param X - указатель на массив решений системы (туда будут записаны результаты)
 * @return 0 если решения найти не удалось, 1 если решения найдены
 */
int  TMathMethods :: LinearEquationSystemGauss (int N, double *A, double *B, double *X)
{   /*
VAR: */
    int result = 0;

    double a[N][N];
    double b[N];
    double x[N];

    int i, j, k;
    double tmp;
BEGIN:

    /* первоначальное переписывание исходных данных во внутренниие массивы */
    for (i=0; i<N; i++)
    {
        for (j=0; j<N; j++)
        {
            a[i][j] = *(A + N*i + j);
        }
        b[i] = *(B+i);
        x[i] = 0.0;
    }

    /* предварительно преобразуем систему так, чтобы на главной диагонали */
    /* не было нулей, чтобы не пришлось однажды делить на ноль в процессе */
    /* приведения матрицы к треугольному виду                             */
    for (i=0; i<N; i++)
    {
        if (a[i][i] == 0)
        {
            for (j=0; j<N; j++)
            {
                if (j==i) continue;
                if((a[j][i] != 0) && (a[i][j] != 0))
                {
                    for(k=0; k<N; k++)
                    {
                        tmp = a[j][k];
                        a[j][k] = a[i][k];
                        a[i][k] = tmp;
                    }
                    tmp  = b[j];
                    b[j] = b[i];
                    b[i] = tmp ;
                    break;
                }
            }
        }
    }

    /* Приведение матрицы коэффициентов системы к диагональному виду */
    for (k=0; k<N; k++)
    {
        for (i=k+1; i<N; i++)
        {
            if (a[k][k] == 0)
            {
                /* Solution is not exist */
                result = 0;
                goto END;
            }
            tmp = a[i][k] / a[k][k];
            for (j=k; j<N; j++)
            {
                a[i][j] -= tmp * a[k][j];
            }
            b[i] -= tmp * b[k];
        }
    }

    /* нахождение корней системы уравнений */
    for (i=N-1; i>=0; i--)
    {
        tmp = 0;
        for (j = i; j<N; j++)
        {
            tmp = tmp + a[i][j] * x[j];
        }
        x[i] = (b[i] - tmp) / a[i][i];
    }

    /* если все этапы решения успешно пройдены, переписываем */
    /* результат в массив решений системы и возвращаем 1     */
    for (i=0; i<N; i++) X[i] = x[i];
    result = 1;

END:
    return result;
}
/*------------------------------------------------------------------*/
/**
 * @brief TMathMethods::PolynomApproximation - аппроксимация набора
 *        данных полиномом заданной степени. Алгоритм создан с использованием
 *        программных решений, представленных на странице
 *        http://alexeypetrov.narod.ru/C/sqr_less_about.html
 *        автор Петров Алексей Николаевич, Alexey Nikolayevich Petrov
 * @param N - количество точек данных, которые нужно аппроксимировать
 * @param X - указатель на массив (N) абсцисс точек данных (координаты X точек)
 * @param Y - указатель на массив (N) ординат точек данных (координаты Y точек)
 * @param K - степень аппроксимирующего полинома (1..20)
 * @param A - указатель на массив (K+1) коэффициентов полинома (туда будут записаны результаты)
 * @return 0 если решения найти не удалось, 1 если решения найдены
 */
int  TMathMethods :: PolynomApproximation      (int N, double *X, double *Y, int K, double *A)
{   /*
VAR: */
    int result = 0;

    double sum_x_2pow  [K+K+1];
    double sum_x_pow_y [K+1];
    double lin_equat_coef [K+1][K+1];

    int i, j, k;
    double tmp;
BEGIN:

    Q_UNUSED (k)
    Q_UNUSED (tmp)

    /* предварительная проверка на допустимость заданной степени полинома */
    if (K < 1 ) {result = 0; goto END;}
    if (K > 20) {result = 0; goto END;}

    /* предварительные вычисления - нахождение сумм степеней X (степени от 1 до 2K) */
    /* и произведений степеней X (степени от 0 до K) на Y                           */
    for (j=0; j<(K+K+1); j++) sum_x_2pow  [j] = 0.0;
    for (j=0; j<(K+1)  ; j++) sum_x_pow_y [j] = 0.0;

    for (i=0; i<N; i++)
    {
        double x_i = *(X+i);
        double y_i = *(Y+i);

        for (j=0; j<(K+K+1); j++) sum_x_2pow  [j] += pow (x_i, (double)(j));
        for (j=0; j<(K+1)  ; j++) sum_x_pow_y [j] += pow (x_i, (double)(j)) * y_i;
    }

    /* заполнение массива коэффициентов системы линейных уравнений, к */
    /* решению которой сводится задача нахождения параметров полинома */
    for (j=0; j<=K; j++)
    {
        for (i=0; i<=K; i++) lin_equat_coef [j][i] = sum_x_2pow [i+j];
    }

    /* вызов алгоритма Гаусса для решения системы линейных уравнений */
    /* Полученные корни этой системы и будут коэффициентами полинома */
    result = LinearEquationSystemGauss ((K+1), (double *)lin_equat_coef, (double *)sum_x_pow_y, A);

END:
    return result;
}
/*------------------------------------------------------------------*/
/* Генерация случайного числа, распрделённого нормально (имеющего   */
/* Гауссовское распределение) в диапазоне 0..1 (границы 3-ёх сигм)  */
/* !!!ATT!!!                                                        */
/* Текст функции создан на основе алгоритма и текста, приведённого  */
/* автором Алексеем с ником JleLLlka на форуме CyberForum, адрес:   */
/* http://www.cyberforum.ru/cpp-beginners/thread864095.html         */
/*------------------------------------------------------------------*/
double TMathMethods :: GaussRand (double MO, double SKO)
{
    double sum=0, x;

    for (int i=0; i<25; i++)
    {
        double rnd = (double) qrand ();
        sum += 1.0 * rnd / RAND_MAX;
    }
    x = (sqrt(2.0) * (SKO) * (sum-12.5)) / 1.99661 + MO;

    return x;
}

/*------------------------------------------------------------------*/
/* Генерация случайного числа, распрделённого нормально (имеющего   */
/* Гауссовское распределение) в заданном диапазоне (границы 3-ёх    */
/* сигм)                                                            */
/* !!!ATT!!!                                                        */
/* Текст функции создан на основе алгоритма и текста, приведённого  */
/* автором Алексеем с ником JleLLlka на форуме CyberForum, адрес:   */
/* http://www.cyberforum.ru/cpp-beginners/thread864095.html         */
/*------------------------------------------------------------------*/
double TMathMethods :: GaussRandWithRange  (double X0, double XK, bool StrongFlag)
{
    double x0 = X0, xk = XK;
    if (x0 > xk) {double tmp = xk; xk = x0; x0 = tmp;}

    double average = (x0 + xk) / 2.0;
    double sigma   = (average - x0) / 3.0;

    double y;
    bool   exit_flag = false;
    int    attempt_count = 0;

    while (!exit_flag)
    {
        // генерируется нормально распределённое число
        y = GaussRand (average, sigma);
        // если строгое соответствие границам не требуется, то это число и возвращается
        if (!StrongFlag)            return y;
        // если число входит в требуемые границы - ещё лучше
        if ((y >= x0) && (y <= xk)) return y;
        // ну а если число должно попасть в границы и не попало, то делаем новую попытку
        attempt_count ++ ;
        // если же попыток и так уже было много, генерируем равномерно распределённую величину
        if (attempt_count > 10)
        {
            double rnd = (double) qrand ();
            y = x0 + (xk-x0) * rnd / RAND_MAX;
            if ((y >= x0) && (y <= xk)) return y;
            else                        return ((x0+xk)/2.0);
        }
    }
    // сюда, вообще-то, попасть не должны
    return ((x0+xk)/2.0);
}
/*------------------------------------------------------------------*/



/**
 * @brief TMathMethods::FindLongestLinePartOfDataPointArray - поиск наиболее
 *        длинного линейного (почти линейного) участка кривой.
 *        Кривая задаётся парой массивов DataArrayX и DataArrayY (размер
 *        массивов - DataArraySize).
 *        Для задания массива используется SetDataPointArray.
 * @param *pP1X - координата X начала найденного участка
 * @param *pP1Y - координата Y начала найденного участка
 * @param *pP2X - координата X конца  найденного участка
 * @param *pP2Y - координата Y конца  найденного участка
 * @return 0 если решения найти не удалось, 1 если решения найдены
 */
int  TMathMethods :: FindLongestLinePartOfDataPointArray (double *pP1X, double *pP1Y, double *pP2X, double *pP2Y)
{
    Q_UNUSED (pP1X);
    Q_UNUSED (pP1Y);
    Q_UNUSED (pP2X);
    Q_UNUSED (pP2Y);

    return 0;
}
/*------------------------------------------------------------------*/
/**
 * @brief TMathMethods::LongestLinePartOfDataPointArray - поиск 
 *        параметров прямой линии, описывающей наиболее длинный
 *        (почти) линейный участок кривой.
 *        Кривая задаётся парой массивов DataArrayX и DataArrayY (размер
 *        массивов - DataArraySize).
 *        Для задания массива используется SetDataPointArray.
 *        Линия представляется выражением y = (A * x) + B.
 * @param *pA - коэффициент A найденной прямой линии
 * @param *pB - коэффициент B найденной прямой линии
 * @return 0 если решения найти не удалось, 1 если решения найдены
 */
int  TMathMethods :: LongestLinePartOfDataPointArray (double *pA, double *pB)
{
    int i_first = -1;
    int i_last  = -1;
    return LongestLinePartOfDataPointArrayWithPoints (pA, pB, &i_first, &i_last );
}
int  TMathMethods :: LongestLinePartOfDataPointArrayWithPoints (double *pA, double *pB, int *pIdxFirst, int *pIdxLast)
{
    /** При поиске наиболее длинного линейного участка кривой 
        используется алгоритм товарища Хоугха 
        (может, его фамилиё кто-то и читает по другому, а мы вот так) */
    /*
VAR: */

    int result = 1;

    double tmp_val;

    double k_phi;
    double k_ro ;
    double k_a  ;
    double k_b  ;

    double *xs = 0;
    double *ys = 0;

    double ro_width ;
    double phi_width;

    // признак окончания итераций поиска
    int exit_flag = 0;
    // счётчик числа итераций
    int iter_cnt = 0;

    double x_min = +1.0e8, y_min = +1.0e8;
    double x_max = -1.0e8, y_max = -1.0e8;

    double x_size = 0.0;
    double y_size = 0.0;
    double max_size;
    double k_scale_x = 1.0;
    double k_scale_y = 1.0;

    // массив весовых коэффициентов совпадения
    const int d_phi_count = (HoughParams_dPhiCount > 2) ? HoughParams_dPhiCount : 2;
    const int d_ro_count  = (HoughParams_dRoCount  > 2) ? HoughParams_dRoCount  : 2;
    int n_arr [d_phi_count][d_ro_count];

    // настройки условия выхода из алгоритма
    double ro_width_exit  = HoughParams_RoWidthExit  ;
    double phi_width_exit = HoughParams_PhiWidthExit ;
    int    iter_cnt_exit  = HoughParams_IterCountExit;

BEGIN:

qDebug () << " -- 1 -- ";

    // предварительная проверка данных
    if (DataArrayX == NULL) {result = 0; goto END;}
    if (DataArrayY == NULL) {result = 0; goto END;}
    if (DataArraySize < HoughParams_MinArraySize) {result = 0; goto END;}

qDebug () << " -- 2 -- ";

qDebug () << " -- 3 -- ";

    // количество точек, по которым проводится аппроксимация
    int point_nmax;
    point_nmax = DataArraySize;

    // xs и ys - точки, приведённые к единому масштабу по x и по y
//  double x_min = +1.0e8, y_min = +1.0e8;
//  double x_max = -1.0e8, y_max = -1.0e8;
//  double x_curr, y_curr;

qDebug () << " -- 4 -- ";

    for (int i=0; i<point_nmax; i++)
    {
        double x_curr, y_curr;

        x_curr = DataArrayX[i];
        y_curr = DataArrayY[i];
        if (x_curr < x_min) x_min = x_curr;
        if (x_curr > x_max) x_max = x_curr;
        if (y_curr < y_min) y_min = y_curr;
        if (y_curr > y_max) y_max = y_curr;
    }

//  x_size = x_max - 0.0 /*x_min*/ ;
//  y_size = y_max - 0.0 /*y_min*/ ;
    x_size = x_max - x_min;
    y_size = y_max - y_min;
//  max_size;
    k_scale_x = 1.0;
    k_scale_y = 1.0;

qDebug () << " -- 5 -- ";

/*
    QVector <double> xs;
    QVector <double> ys;
    xs.clear (); ys.clear ();
    if   (y_size > x_size) {k_scale_x = (x_size < 1.0e-5)  ?  (y_size / x_size)  :  1.0;  max_size = y_size;}
    else                   {k_scale_y = (y_size < 1.0e-5)  ?  (x_size / y_size)  :  1.0;  max_size = x_size;}
    for (int i=0; i<point_nmax; i++)
    {
        xs.append (x[i] * k_scale_x);
        ys.append (y[i] * k_scale_y);
    }
*/
qDebug () << " -- 6 -- ";
/*
    double xs [DataArraySize];
    double ys [DataArraySize];
    if   (y_size > x_size) {k_scale_x = (x_size > 1.0e-5)  ?  (y_size / x_size)  :  1.0;  max_size = y_size;}
    else                   {k_scale_y = (y_size > 1.0e-5)  ?  (x_size / y_size)  :  1.0;  max_size = x_size;}
    for (int i=0; i<point_nmax; i++)
    {
        xs[i] = (DataArrayX[i] * k_scale_x);
        ys[i] = (DataArrayY[i] * k_scale_y);
    }
    double xs [point_nmax];
    double ys [point_nmax];
*/
    xs = new double [point_nmax];
    ys = new double [point_nmax];

    if   (y_size > x_size) {k_scale_x = (x_size > 1.0e-5)  ?  (y_size / x_size)  :  1.0;  max_size = y_size;}
    else                   {k_scale_y = (y_size > 1.0e-5)  ?  (x_size / y_size)  :  1.0;  max_size = x_size;}

    for (int i=0; i<point_nmax; i++)
    {
        double curr_xs = 0.0;
        curr_xs = DataArrayX[i];
qDebug () << "curr_xs=" << curr_xs << ", k_scale_x=" << k_scale_x;
//      curr_xs = curr_xs * k_scale_x;
//      xs[i] = curr_xs;

        xs[i] = (DataArrayX[i] * k_scale_x);
        ys[i] = (DataArrayY[i] * k_scale_y);
    }

qDebug () << " -- 7 -- ";

    // максимально рассматриваемые значения параметров ro и phi
    double phi_max;
    double ro_max ;
//  phi_max = 3.14159265354 / 2.0;
    phi_max = 3.14159265354;
    ro_max  = sqrt (max_size *max_size * 2) * 1.5;

    ro_width_exit = ro_max / 100.0;

    // сглаживание кривой перед распознаванием
    // сглаживание производится методом нелинейного сглаживания по 7 точкам
//  DataSmoothingBy7Elements (ys);

qDebug () << " -- 8 -- ";

    // границы диапазонов ro и phi, рассматриваемые на текущей итерации
    double ro_a , ro_b ;
    double phi_a, phi_b;
//  ro_a  = 0.0    ;
    ro_a  = -ro_max;
    ro_b  = ro_max ;
//  phi_a = 0.0    ;
//  phi_a =-phi_max;
//  phi_a = 3.14159265354 * 0.51;
//  phi_b = phi_max;
    phi_a = ( 5.0 + 90.0) / 180.0 * 3.14159265354;
    phi_b = (85.0 + 90.0) / 180.0 * 3.14159265354;

qDebug () << " -- 9 -- ";

    // ширирна рассматриваемого диапазона ro и phi
    ro_width  = ro_b  - ro_a ;
    phi_width = phi_b - phi_a;
    if (ro_width  < 1.0e-8) {result = 0; goto END;}
    if (phi_width < 1.0e-8) {result = 0; goto END;}

    // признак окончания итераций поиска
    exit_flag = 0;
    // счётчик числа итераций
    iter_cnt = 0;

qDebug () << " -- 10 -- ";

    // цикл итераций поиска наилучшего значения ro и phi
    while (!exit_flag)
    {
        // текущие рассматриваемые значения ro и phi
        double ro ;
        double phi;

        // шаг значений ro и phi внутри диапазона на текущей итерации
        double d_ro ;
        double d_phi;
        d_ro  = (ro_b  - ro_a ) / d_ro_count ;
        d_phi = (phi_b - phi_a) / d_phi_count;

        // обнуление массива весовых коэффициентов
        for (int i=0; i<d_phi_count; i++)
        {
            for (int j=0; j<d_ro_count; j++) n_arr[i][j] = 0;
        }

        // цикл прохода по всем возможным значениям phi
        phi = phi_a;
        for (int i=0; i<d_phi_count; i++)
        {
            // цикл по всем точкам - определение ro и увеличение весового
            // коэффициента, соответствующего паре ro & phi
            for (int k=0; k<point_nmax; k++)
            {
                if (DataArrayUseFlag [k] != true) continue;

//              ro = (x [k]*cos(phi) + y [k]*sin(phi)); /*if (ro < 0.0) ro = 0.0 - ro;*/ if (ro < 0.0) continue;
//              ro = (xs[k]*cos(phi) + ys[k]*sin(phi)); /*if (ro < 0.0) ro = 0.0 - ro;*/ if (ro < 0.0) continue;
                ro = (xs[k]*cos(phi) + ys[k]*sin(phi)); /*if (ro < 0.0) ro = 0.0 - ro;*/
                int j;
                j = (int)(((ro - ro_a) * d_ro_count) / ro_width);

                if ((j < 0) || (j >= d_ro_count)) continue;
                n_arr[i][j] ++ ;
            }
            phi = phi + d_phi;
        }

        // нахождение элемента массива, имеющего максимальный весовой
        // коэффициент и соответствующих ему значений ro и phi
        {
            int i_max, j_max, n_max;
            i_max = 0;
            j_max = 0;
            n_max = n_arr[i_max][j_max];
            for (int i=0; i<d_phi_count; i++)
            {
                for (int j=0; j<d_ro_count; j++)
                {
                    int n = n_arr[i][j];
                    if (n > n_max) {i_max = i; j_max = j; n_max = n;}
                }
            }
            k_phi = phi_a + d_phi * i_max;
            k_ro  = ro_a  + d_ro  * j_max;
        }
/*
        // выбор оптимальных значений ro и phi как точки "центра
        // тяжести" массива весовых коэффициентов
        {
            double i_max, j_max, sum_N = 0.0, sum_N_i = 0.0, sum_N_j = 0.0;
            i_max = 0.0;
            j_max = 0.0;
            for (int i=0; i<d_phi_count; i++)
            {
                for (int j=0; j<d_ro_count; j++)
                {
                    int N = Narr[i][j];
                    sum_N   = sum_N   + double (N);
                    sum_N_i = sum_N_i + double (N) * i;
                    sum_N_j = sum_N_j + double (N) * j;
                }
            }
            i_max = sum_N_i / sum_N; // (d_phi_count - 1);
            j_max = sum_N_j / sum_N; // (d_ro_count  - 1);
            k_phi = phi_a + d_phi * i_max;
            k_ro  = ro_a  + d_ro  * j_max;
        }
*/
        // определение признаков окончания итераций
        if      (iter_cnt > iter_cnt_exit)                                     exit_flag = 1;
        else if ((phi_width <= phi_width_exit) && (ro_width <= ro_width_exit)) exit_flag = 1;
        // если итерации ещё не оканчиваются, то готовимся к следующей
        else
        {
            iter_cnt ++ ;

            // сужаем диапазон поиска параметров ro и phi
//          if (phi_width > phi_width_exit) phi_width = phi_width / 2.0;
//          if (ro_width  > ro_width_exit ) ro_width  = ro_width  / 2.0;
            if (phi_width > phi_width_exit) phi_width = phi_width / 1.5;
            if (ro_width  > ro_width_exit ) ro_width  = ro_width  / 1.5;

            // соответственно, устанавливаем границы диапазонов ro и phi, рассматриваемые на текущей итерации
            phi_a = k_phi - (phi_width / 2.0);
//          if (phi_a < 0.0) {phi_a = 0.0;}
            if (phi_a < -phi_max) {phi_a = -phi_max;}
            phi_b = phi_a + phi_width;
            if (phi_b > phi_max) {phi_b = phi_max; phi_a = phi_b - phi_width;}
            ro_a = k_ro - (ro_width / 2.0);
// !!!ATT!!!
//          if (ro_a < 0.0) {ro_a = 0.0;}
            ro_b = ro_a + ro_width;
            if (ro_b > ro_max) {ro_b = ro_max; ro_a = ro_b - ro_width;}
            // sf
        }

    } // конец цикла итераций


qDebug () << " -- A -- ";

    // проверка, входит ли результат в допустимые ограничения
    {
    double k_phi_degree = k_phi / 3.14159265354 * 180.0 - 90.0;
qDebug () << " -- A k_phi_degree = " << k_phi_degree;
    if ((k_phi_degree < 45.0))
    {
        // ----- если результат не входит в ограничивающие условия, то ----- //
        // ----- удаляем точки, подходящие под этот результат и        ----- //
        // ----- вызываем ф-цию расчёта заново                         ----- //

        // цикл по всем точкам - определение ro и увеличение весового
        // коэффициента, соответствующего паре ro & phi
qDebug () << " -- A-1 -- ";
qDebug () << " -- A-1 k_ro=" << k_ro << ", ro_width=" << ro_width;
        for (int k=0; k<point_nmax; k++)
        {
            if (DataArrayUseFlag [k] != true) continue;

            double ro;
//          ro = (x [k]*cos(phi) + y [k]*sin(phi)); /*if (ro < 0.0) ro = 0.0 - ro;*/ if (ro < 0.0) continue;
//          ro = (xs[k]*cos(phi) + ys[k]*sin(phi)); /*if (ro < 0.0) ro = 0.0 - ro;*/ if (ro < 0.0) continue;
            ro = (xs[k]*cos(k_phi) + ys[k]*sin(k_phi)); /*if (ro < 0.0) ro = 0.0 - ro;*/
            if ((ro < k_ro+ro_width) && (ro > k_ro-ro_width)) DataArrayUseFlag [k] = false;
        }

qDebug () << " -- A-2 -- ";
        // если достаточного числа данных не осталось, то возвращаем 0
        int used_cnt = 0;
        for (int k=0; k<point_nmax; k++) if (DataArrayUseFlag[k]) used_cnt ++;
qDebug () << " -- A-2 used_cnt=" << used_cnt;
        if (used_cnt < 10/*HoughParams_MinArraySize*/) {result = 0; goto END;}

qDebug () << " -- A-3 -- ";
        // иначе - делаем новый вызов процедуры расчёта

        result = LongestLinePartOfDataPointArrayWithPoints (pA, pB, pIdxFirst, pIdxLast);
        goto END;
    }
    }
qDebug () << " -- A exit -- ";



qDebug () << " -- 11 -- ";

    // формирование результатов
    tmp_val = (k_phi - (3.14159265354 / 2.0));
    {
    double tmp_val_tan = tan (tmp_val);
    double tmp_val_cos = cos (tmp_val);
    if ((tmp_val_cos < 1.0e-8) && (tmp_val_cos > -1.0e-8)) {result = 0; goto END;}
    k_a = tmp_val_tan;
    k_b = k_ro / tmp_val_cos;
    }

qDebug () << " -- 12 -- ";

    // обратное приведение к исходному масштабу
    if ((k_scale_y < 1.0e-8) && (k_scale_y > -1.0e-8)) {result = 0; goto END;}
    k_a = k_a / k_scale_y * k_scale_x;
    k_b = k_b / k_scale_y ;

    *pA = k_a;
    *pB = k_b;

    // определение точек начала и завершения прямолинейного участка
    {
    int k_first = -1;
    int k_last  = -1;
    double ro_lim_hi = k_ro + (ro_width) / 2.0;
    double ro_lim_lo = k_ro - (ro_width) / 2.0;

    for (int k=0; k<point_nmax; k++)
    {
        double ro = (xs[k]*cos(k_phi) + ys[k]*sin(k_phi));
        if ((ro < ro_lim_hi) && (ro > ro_lim_lo)) k_first = k;
        if (k_first >= 0) break;
    }
    for (int k=point_nmax-1; k>=0; k--)
    {
        double ro = (xs[k]*cos(k_phi) + ys[k]*sin(k_phi));
        if ((ro < ro_lim_hi) && (ro > ro_lim_lo)) k_last  = k;
        if (k_last  >= 0) break;
    }

    *pIdxFirst = k_first;
    *pIdxLast  = k_last ;
    }

END:

    if (xs != 0) delete [] xs;
    if (ys != 0) delete [] ys;

    return result;
}
/*-----------------------------------   -------------------------------*/

static double KaOfLinePart;
static TMathMethods *pThisObject;
double EfficiencyOfKb (double argKb)
{
/* !!!ATT!!! Этот фрагмент кода не использовался (в конце функции просто стоит return 0.0)
             Почему так было сделано, уже непонятно. Со временем стОит разобраться в этом вопросе
             21.12.2021 г.

    // массив весовых коэффициентов совпадения
    const int d_phi_count = (pThisObject->HoughParams_dPhiCount > 2) ? pThisObject->HoughParams_dPhiCount : 2;
    const int d_ro_count  = (pThisObject->HoughParams_dRoCount  > 2) ? pThisObject->HoughParams_dRoCount  : 2;
    int n_arr [d_phi_count][d_ro_count];

    // настройки условия выхода из алгоритма
    double ro_width_exit  = pThisObject->HoughParams_RoWidthExit  ;
    double phi_width_exit = pThisObject->HoughParams_PhiWidthExit ;
    int    iter_cnt_exit  = pThisObject->HoughParams_IterCountExit;
*/
/** @toto разобраться с функцией EfficiencyOfKb */

    Q_UNUSED (argKb);

    return 0.0;
}

double TMathMethods :: KbForLongestLinePartOfDataPointArray (double argA)
{
    double k_b = 0.0;
    double k_b_efficiency = 0.0;

    KaOfLinePart = argA;
    pThisObject = this;
    SetFuncY (EfficiencyOfKb);
    MaxYByX   (k_b, k_b_efficiency);

    return k_b;
}

/*------------------------------------------------------------------*/
/// \brief FindPointLeftOfXInDataPointArray поиск индекса точки в
///     массиве DataPointArray, у которой X находится сразу слева
///     от заданной точки или совпадает с ней
///     Предполагается, что массив точек DataPointArray отсортирован
///     по абсциссе (по X)
/// \param x - X заданной точки
/// \param argpIndex - индекс точки, лежащей левее x (или совпадающнй с ней)
/// \return 1 (true ) если точка найденв, иначе, если левее x нет точек,
///     возвращается 0 (false)
int /*bool*/ TMathMethods :: FindPointLeftOfXInDataPointArray  (double x, int *argpIndex)
{
    int idx = -1;
    for (int i=0; i<DataArraySize; i++)
    {
        if (DataArrayX[i] <= x) idx = i;
    }
    *argpIndex = idx;
    return (idx >= 0);
}
/// \brief FindPointRightOfXInDataPointArray поиск индекса точки в
///     массиве DataPointArray, у которой X находится сразу справа
///     от заданной точки (и не совпадает с ней)
/// \param x - X заданной точки
/// \param argpIndex - индекс точки, лежащей правее x
/// \return 1 (true)  если точка найденв, иначе, если правее x нет точек,
///     возвращается 0 (false)
int /*bool*/ TMathMethods :: FindPointRightOfXInDataPointArray (double x, int *argpIndex)
{
    int idx = -1;
    for (int i=DataArraySize; i>0; i--)
    {
        if (DataArrayX[i] > x) idx = i;
    }
    *argpIndex = idx;
    return (idx >= 0);
}

/*------------------------------------------------------------------*/
/// \brief IntervalForPieceApproxDataPointArray выбор N точек для
///     кусочной аппроксимации массива DataPointArray вблизи точки x
/// \details Ищутся N точек, расположенных наиболее близко к заданной
///     точке x. Если x находится в середине интервала табличных
///     значений DataPointArray, то для аппроксимации берётся
///     N/2 точек слева и N/2 справ от x. Если x располагается на
///     краю интервала, то берутся крайние N точек.
///     Если общее число точек меньше N, то для аппроксимации будет
///     взят весь имеющийся интервал, все точки массива DataPointArray.
///     При этом результат функции будет 0 (false).
/// \param x - координата x точки, вокруг которой набирается
///     отрезок аппроксимации.
/// \param N - требуемое количество точек
/// \param argpIdxBegin - индекс первой    точки для аппрокимации
/// \param argpIdxEnd   - индекс последней точки для аппрокимации
/// \return 1 (true ) если найдено нужное число точек, 0 (false)
///     если число точек меньше запрашиваемого
int /*bool*/ TMathMethods :: IntervalForPieceApproxDataPointArray (double x, int N, int *argpIdxBegin, int *argpIdxEnd)
{

qDebug () << " - 00 - IntervalForPieceApproxDataPointArray: " << "x=" << x << ", N=" << N << ", argIdxBegin=" << *argpIdxBegin << ", argIdxEnd=" << *argpIdxEnd;

    int idx_begin = -1, idx_end = -1;

    // # Выбор начальной точки (левого  края группы точек кусочной аппроксимации)

qDebug () << " - 10 - IntervalForPieceApproxDataPointArray: " << "x=" << x << ", N=" << N << ", argIdxBegin=" << *argpIdxBegin << ", argIdxEnd=" << *argpIdxEnd;

    // Поиск точки слева от argX (её индекс будет idx_left)
    int idx_left = -1;
    if (FindPointLeftOfXInDataPointArray (x, &idx_left) && // Есть точка
        (idx_left >= (N / 2 - 1)                      )  ) // idx_left >= (N / 2 - 1)
    {
        idx_begin = idx_left - (N/2 - 1); // idx_begin = idx_left - (N/2 - 1)
    }
    else
    {
        idx_begin = 0;                    // idx_begin = 0
    }

    // # Выбор конечной  точки (правого края группы точек кусочной аппроксимации)

qDebug () << " - 20 - IntervalForPieceApproxDataPointArray: " << "x=" << x << ", N=" << N << ", argIdxBegin=" << *argpIdxBegin << ", argIdxEnd=" << *argpIdxEnd;

    idx_end = idx_begin + N - 1; // idx_end = idx_begin + N - 1

    if (idx_end >= DataArraySize)
    {
        idx_end = DataArraySize - 1;
        idx_begin = idx_end - N + 1;
        if (idx_begin < 0) idx_begin = 0;
    }

    // № Формирование значений аргументов

qDebug () << " - 30 - IntervalForPieceApproxDataPointArray: " << "x=" << x << ", N=" << N << ", argIdxBegin=" << *argpIdxBegin << ", argIdxEnd=" << *argpIdxEnd;

    *argpIdxBegin = idx_begin;
    *argpIdxEnd   = idx_end  ;

    // # Проверка полученного числа точек аппроксимации

qDebug () << " - 40 - IntervalForPieceApproxDataPointArray: " << "x=" << x << ", N=" << N << ", argIdxBegin=" << *argpIdxBegin << ", argIdxEnd=" << *argpIdxEnd;

    int n_new = idx_end - idx_begin + 1;

    if (n_new < N) return 0;
    else           return 1;
}

/*------------------------------------------------------------------*/
double TMathMethods :: Polynom (double ArgX, int PolynomPower, double * CoeffArray)
{
    int m = PolynomPower;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int j=0; j<=m; j++)
    {
        a     = CoeffArray [j];
        y     = y + a * x_pow;
        x_pow = x_pow * ArgX;
    }
    return y;
}

/* Функция, вычисляющая производную полинома */
double TMathMethods :: PolynomDeriv (double ArgX, int PolynomPower, double * CoeffArray)
{
    int m = PolynomPower;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=1; i<=m; i++)
    {
        a     = CoeffArray [i];
        y     = y + a * i * x_pow;
        x_pow = x_pow * ArgX;
    }
    return y;
}

/* Функция, вычисляющая вторую производную полинома */
double TMathMethods :: PolynomDerivDeriv (double ArgX, int PolynomPower, double * CoeffArray)
{
    int m = PolynomPower;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=2; i<=m; i++)
    {
        a     = CoeffArray [i];
        y     = y + a * i * (i-1) * x_pow;
        x_pow = x_pow * ArgX;
    }
    return y;
}

/*------------------------------------------------------------------*/
double TMathMethods :: PPA_CalcFunction   (double Argument)
{
    // # Выбор диапазона точек для кусочной аппроксимации
    int idx_begin = -1;
    int idx_end   = -1;
    IntervalForPieceApproxDataPointArray (Argument, PPA_ApproximationArea, &idx_begin, &idx_end);

    // # Подготовка вызова функции полиномиальной аппроксимации
    int n = idx_end - idx_begin + 1;
    double x[n], y[n];
    for (int i=0; i<n; i++)
    {
        x [i] = DataArrayX [idx_begin + i];
        y [i] = DataArrayY [idx_begin + i];
    }
    double a [PPA_PolynomPower + 1];
    // # Вызов аппроксимации
    PolynomApproximation (n, x, y, PPA_PolynomPower, a);

    // # Получение значeния полинома
    return Polynom (Argument, PPA_PolynomPower, a);
}
double TMathMethods :: PPA_CalcDerivation (double Argument)
{
    // # Выбор диапазона точек для кусочной аппроксимации
    int idx_begin = -1;
    int idx_end   = -1;
    IntervalForPieceApproxDataPointArray (Argument, PPA_ApproximationArea, &idx_begin, &idx_end);

qDebug () << "PPA_CalcDerivation - After IntervalForPieceApproxDataPointArray: " << "idx_begin = " << idx_begin << ", idx_end = " << idx_end;

    // # Подготовка вызова функции полиномиальной аппроксимации
    int n = idx_end - idx_begin + 1;
    double x[n], y[n];
    for (int i=0; i<n; i++)
    {
        x [i] = DataArrayX [idx_begin + i];
        y [i] = DataArrayY [idx_begin + i];
    }
    double a [PPA_PolynomPower + 1];
    // # Вызов аппроксимации
    PolynomApproximation (n, x, y, PPA_PolynomPower, a);
qDebug () << "PPA_CalcDerivation - After PolynomApproximation: " << "n=" << n << ", x[0.." << (n-1) << "]=" << x[0] << x[n-1];
qDebug () << "PPA_CalcDerivation - After PolynomApproximation: " << "n=" << n << ", y[0.." << (n-1) << "]=" << y[0] << y[n-1];
qDebug () << "PPA_CalcDerivation - After PolynomApproximation: " << "PolynomPower=" << PPA_PolynomPower << ", a[0.." << (PPA_PolynomPower) << "]=" << a[0] << a[PPA_PolynomPower];

    // # Получение значeния полинома
qDebug () << "PPA_CalcDerivation - After PolynomApproximation: " << "Argument=" << Argument;
    double deriv = PolynomDeriv (Argument, PPA_PolynomPower, a);
qDebug () << "PPA_CalcDerivation - After PolynomDeriv: " << "deriv=" << deriv;
    return deriv;
}
double TMathMethods :: PPA_CalcDerivDeriv (double Argument)
{
    // # Выбор диапазона точек для кусочной аппроксимации
    int idx_begin = -1;
    int idx_end   = -1;
    IntervalForPieceApproxDataPointArray (Argument, PPA_ApproximationArea, &idx_begin, &idx_end);

    // # Подготовка вызова функции полиномиальной аппроксимации
    int n = idx_end - idx_begin + 1;
    double x[n], y[n];
    for (int i=0; i<n; i++)
    {
        x [i] = DataArrayX [idx_begin + i];
        y [i] = DataArrayY [idx_begin + i];
    }
    double a [PPA_PolynomPower + 1];
    // # Вызов аппроксимации
    PolynomApproximation (n, x, y, PPA_PolynomPower, a);

    // # Получение значeния полинома
    return PolynomDerivDeriv (Argument, PPA_PolynomPower, a);
}
/*------------------------------------------------------------------*/
/// \brief SplInt_Recalc - производит расчёт коэффициентов для сплайнов.
/// Функция вызывается после того, как заданы наборы точек аргумента и
/// результата.
/// \details Функция сделана на основе алгоритма, описанного Алексеем Петровым
/// в статье http://alexeypetrov.narod.ru/C/spline_about.html <br>
/// Предполагается, что точки аргумента выстроены в последовально
/// возрастающем порядке и не повторяются.
void TMathMethods :: SplInt_Recalc ()
{
    bool calc_result = false;

    SplInt_DataClear ();

    if ( (DataArraySize < 3 ) || // для сплайн интерполяции используется минимум 3 точки
         (DataArrayX == NULL) ||
         (DataArrayY == NULL) ||
         false
       )
    {
        goto END;
    }

    SplInt_h      = new double [DataArraySize];
    SplInt_l      = new double [DataArraySize];
    SplInt_delta  = new double [DataArraySize];
    SplInt_lambda = new double [DataArraySize];
    SplInt_c      = new double [DataArraySize];
    SplInt_d      = new double [DataArraySize];
    SplInt_b      = new double [DataArraySize];

    // нахождение значений h - расстояний между точками аргумента
    // и l - наклонов участков между точками аргумента
    SplInt_h [0] = 0.0;
    SplInt_l [0] = 0.0;
    for (int i=1; i<DataArraySize; i++)
    {
        SplInt_h [i] = DataArrayX [i] - DataArrayX [i-1];
        if (SplInt_h [i] <= 1.0e-8) goto END;
        SplInt_l [i] = (DataArrayY [i] - DataArrayY [i-1]) / SplInt_h [i];
    }

    // нахождение значений delta и lambda
    SplInt_delta  [1] = - SplInt_h [2] / (2 * (SplInt_h [1] + SplInt_h [2]));
    SplInt_lambda [1] = 1.5 * (SplInt_l [2] - SplInt_l [1]) / (SplInt_h [1] + SplInt_h [2]);
    for (int i=3; i<DataArraySize; i++)
    {
        SplInt_delta  [i-1] = - SplInt_h [i] / ((2.0 * SplInt_h [i-11]) + (2.0 * SplInt_h [i]) + SplInt_h [i-1] * SplInt_delta[i-2]);
        SplInt_lambda [i-1] = ((3.0 * SplInt_l [i]) - (3.0 * SplInt_l [i-1]) - (SplInt_h [i-1] * SplInt_lambda [i-2])) /
                      ((2.0 * SplInt_h [i-1]) + (2.0 * SplInt_h [i]) + (SplInt_h [i-1] * SplInt_delta [i-2]));
    }

    // нахождение значений c
    SplInt_c [0              ] = 0.0;
    SplInt_c [DataArraySize-1] = 0.0;
    for (int i=DataArraySize-1; i>=2; i--)
    {
        SplInt_c [i-1] = SplInt_delta [i-1] * SplInt_c [i] + SplInt_lambda [i-1];
    }

    // нахождение значений b и d
    for (int i=1; i<DataArraySize; i++)
    {
        SplInt_d [i] = (SplInt_c [i] - SplInt_c [i-1]) / (3.0 * SplInt_h [i]);
        SplInt_b [i] = SplInt_l [i] + (2.0 * SplInt_c [i] * SplInt_h [i] + (SplInt_h [i] * SplInt_c [i-1])) / 3.0;
    }

    calc_result = true ;

END:
    if (!calc_result)
    {
        SplInt_DataClear ();
    }
}
double TMathMethods :: SplInt_CalcFunction   (double Argument)
{
//  double result = 0.0; // переделать на NaN
    double result = TVoidValueWork :: GetValue ();
    int k = -1;

    if ( (DataArraySize < 3 ) || // для сплайн интерполяции используется минимум 3 точки
         (DataArrayX == NULL) ||
         (DataArrayY == NULL) ||
         false
       )
    {
        goto END;
    }

    // проверка, что расчёт параметров сплайновой интерполяции был произведён
    if (SplInt_h      == NULL) goto END;
    if (SplInt_l      == NULL) goto END;
    if (SplInt_delta  == NULL) goto END;
    if (SplInt_lambda == NULL) goto END;
    if (SplInt_c      == NULL) goto END;
    if (SplInt_d      == NULL) goto END;
    if (SplInt_b      == NULL) goto END;

    // собственно расчёт значения параметра

    //find k, where s in [x_k-1; x_k]
    for (int i=1; i<DataArraySize; i++)
    {
        if ((Argument >= DataArrayX [i-1]) &&  (Argument <= DataArrayX [i]))
        {
            k = i;
            break;
        }
    }
    if (k <= 0) goto END;

    result = DataArrayY [k] +
             (SplInt_b [k] *     (Argument - DataArrayX [k]   )) +
             (SplInt_c [k] * pow (Argument - DataArrayX [k], 2)) +
             (SplInt_d [k] * pow (Argument - DataArrayX [k], 3)) ;

END:
    return result;
}

double TMathMethods :: SplInt_CalcDerivation (double Argument)
{
//  double result = 0.0; // переделать на NaN
    double result = TVoidValueWork :: GetValue ();
    int k = -1;

    if ( (DataArraySize < 3 ) || // для сплайн интерполяции используется минимум 3 точки
         (DataArrayX == NULL) ||
         (DataArrayY == NULL) ||
         false
       )
    {
        goto END;
    }

    // проверка, что расчёт параметров сплайновой интерполяции был произведён
    if (SplInt_h      == NULL) goto END;
    if (SplInt_l      == NULL) goto END;
    if (SplInt_delta  == NULL) goto END;
    if (SplInt_lambda == NULL) goto END;
    if (SplInt_c      == NULL) goto END;
    if (SplInt_d      == NULL) goto END;
    if (SplInt_b      == NULL) goto END;

    // собственно расчёт значения параметра

    //find k, where s in [x_k-1; x_k]
    for (int i=1; i<DataArraySize; i++)
    {
        if ((Argument >= DataArrayX [i-1]) &&  (Argument <= DataArrayX [i]))
        {
            k = i;
            break;
        }
    }
    if (k <= 0) goto END;

    result =
             (SplInt_b [k]                                     ) +
             (SplInt_c [k] * 2.0 *     (Argument - DataArrayX [k]   )) +
             (SplInt_d [k] * 3.0 * pow (Argument - DataArrayX [k], 2)) ;

END:
    return result;
}

double TMathMethods :: SplInt_CalcDerivDeriv (double Argument)
{
//  double result = 0.0; // переделать на NaN
    double result = TVoidValueWork :: GetValue ();
    int k = -1;

    if ( (DataArraySize < 3 ) || // для сплайн интерполяции используется минимум 3 точки
         (DataArrayX == NULL) ||
         (DataArrayY == NULL) ||
         false
       )
    {
        goto END;
    }

    // проверка, что расчёт параметров сплайновой интерполяции был произведён
    if (SplInt_h      == NULL) goto END;
    if (SplInt_l      == NULL) goto END;
    if (SplInt_delta  == NULL) goto END;
    if (SplInt_lambda == NULL) goto END;
    if (SplInt_c      == NULL) goto END;
    if (SplInt_d      == NULL) goto END;
    if (SplInt_b      == NULL) goto END;

    // собственно расчёт значения параметра

    //find k, where s in [x_k-1; x_k]
    for (int i=1; i<DataArraySize; i++)
    {
        if ((Argument >= DataArrayX [i-1]) &&  (Argument <= DataArrayX [i]))
        {
            k = i;
            break;
        }
    }
    if (k <= 0) goto END;

    result =
             (SplInt_c [k] * 2.0                                     ) +
             (SplInt_d [k] * 6.0 *     (Argument - DataArrayX [k]   )) ;

END:
    return result;
}

/*------------------------------------------------------------------*/
void TMathMethods :: SplInt_DataClear ()
{
    if (SplInt_h      != NULL) delete [] SplInt_h     ;
    if (SplInt_l      != NULL) delete [] SplInt_l     ;
    if (SplInt_delta  != NULL) delete [] SplInt_delta ;
    if (SplInt_lambda != NULL) delete [] SplInt_lambda;
    if (SplInt_c      != NULL) delete [] SplInt_c     ;
    if (SplInt_d      != NULL) delete [] SplInt_d     ;
    if (SplInt_b      != NULL) delete [] SplInt_b     ;

    SplInt_DataSetNULL ();
}
void TMathMethods :: SplInt_DataSetNULL ()
{
    SplInt_h      = NULL;
    SplInt_l      = NULL;
    SplInt_delta  = NULL;
    SplInt_lambda = NULL;
    SplInt_c      = NULL;
    SplInt_d      = NULL;
    SplInt_b      = NULL;
}
/*------------------------------------------------------------------*/
/// \brief LinInt_CalcFunction - расчёт линейно интерполированного значения
/// функции. Перед вызовом данного метода должны быть заданы табличные
/// значения - наборы точек аргумента и результата.
/// \param Argument - значение аргумента, для которого рассчитывается
/// интерполированное значение функции. Если аргумент выходит за
/// пределы таблично заданного диапазона значений, то значение
/// будет неопределено
/// \return
double TMathMethods :: LinInt_CalcFunction   (double Argument)
{
//  double result = 0.0; // переделать на NaN
    double result = TVoidValueWork :: GetValue ();
    int k = -1;
    double x_k_1 = 0.0;
    double y_k_1 = 0.0;
    double x_k   = 0.0;
    double y_k   = 0.0;
    double delta_x = 0.0;
    double delta_y = 0.0;

    if ( (DataArraySize < 2 ) || // для линейной интерполяции используется минимум 2 точки
         (DataArrayX == NULL) ||
         (DataArrayY == NULL) ||
         false
       )
    {
        goto END;
    }

    // собственно расчёт значения параметра

    //find k, where s in [x_k-1; x_k]
    for (int i=1; i<DataArraySize; i++)
    {
        if ((Argument >= DataArrayX [i-1]) &&  (Argument <= DataArrayX [i]))
        {
            k = i;
            break;
        }
    }
    if (k <= 0) goto END;

    x_k_1 = DataArrayX [k-1];
    y_k_1 = DataArrayY [k-1];
    x_k   = DataArrayX [k  ];
    y_k   = DataArrayY [k  ];
    delta_x = x_k - x_k_1;
    delta_y = y_k - y_k_1;

    if ((delta_x < 1.0e-8) && (delta_x > -1.0e-8)) goto END;

    result = y_k_1 + delta_y / delta_x * (Argument - x_k_1);

END:
    return result;
}
double TMathMethods :: LinInt_CalcDerivation (double Argument)
{
//  double result = 0.0; // переделать на NaN
    double result = TVoidValueWork :: GetValue ();
    int k = -1;
    double x_k_1 = 0.0;
    double y_k_1 = 0.0;
    double x_k   = 0.0;
    double y_k   = 0.0;
    double delta_x = 0.0;
    double delta_y = 0.0;

    if ( (DataArraySize < 2 ) || // для линейной интерполяции используется минимум 2 точки
         (DataArrayX == NULL) ||
         (DataArrayY == NULL) ||
         false
       )
    {
        goto END;
    }

    // собственно расчёт значения параметра

    //find k, where s in [x_k-1; x_k]
    for (int i=1; i<DataArraySize; i++)
    {
        if ((Argument >= DataArrayX [i-1]) &&  (Argument <= DataArrayX [i]))
        {
            k = i;
            break;
        }
    }
    if (k <= 0) goto END;

    x_k_1 = DataArrayX [k-1];
    y_k_1 = DataArrayY [k-1];
    x_k   = DataArrayX [k  ];
    y_k   = DataArrayY [k  ];
    delta_x = x_k - x_k_1;
    delta_y = y_k - y_k_1;

    if ((delta_x < 1.0e-8) && (delta_x > -1.0e-8)) goto END;

    result = delta_y / delta_x;

END:
    return result;
}
double TMathMethods :: LinInt_CalcDerivDeriv (double Argument)
{
    Q_UNUSED (Argument);

    return 0.0; // на линейном участке вторая производная всегда равна 0.0
}

/*------------------------------------------------------------------*/
// Поиск среди набора точек на плоскости XY такой, которая расположена
// ближе всех к заданной точке
// При расчёте расстояния координаты X и Y приводятся к единому масштабу
// с учётом диапазонов их значений.
// QVector X, QVector Y - координаты точек. Размерности векторов должны
// быть равны (если они не равны, берётся наименьшая размерность)
// x_min, x_max, y_min, y_max - границы диапазонов координат
// x_target и y_target - координаты заданной точки
// idx_result - индекс найденной ближайшей точки в массиве
// x_result, y_result - координаты найденной ближайшей точки
void TMathMethods :: FindNearestPointInVectorsXY (QVector <double> X, QVector <double> Y,
                                         double x_min, double x_max, double y_min, double y_max,
                                         double x_target, double y_target,
                                         int &idx_result, double &x_result, double &y_result)
{
    double k_scale_x = 1.0 / (x_max - x_min);
    double k_scale_y = 1.0 / (y_max - y_min);
    double dist_scale_square_min;

    idx_result = -1;
    TVoidValueWork::SetNoValue (x_result);
    TVoidValueWork::SetNoValue (y_result);

    int idx_max = X.count () - 1;
    if (Y.count () < X.count ()) {idx_max = Y.count () - 1;}

    for (int idx = 0; idx <= idx_max; idx++)
    {
        double dist_scale_x = (X[idx] - x_target) * k_scale_x;
        double dist_scale_y = (Y[idx] - y_target) * k_scale_y;
        double dist_scale_square = (dist_scale_x * dist_scale_x) + (dist_scale_y * dist_scale_y);

        if (idx == 0)
        {
            idx_result = 0;
            dist_scale_square_min = dist_scale_square;
            continue;
        }

        if (dist_scale_square < dist_scale_square_min)
        {
            idx_result = idx;
            dist_scale_square_min = dist_scale_square;
        }

    }

    if ((idx_result >= 0) && (idx_result <= idx_max))
    {
        x_result = X [idx_result];
        y_result = Y [idx_result];
    }
}
/*------------------------------------------------------------------*/
