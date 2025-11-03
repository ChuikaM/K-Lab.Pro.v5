#ifndef MATH_METHODS_H
#define MATH_METHODS_H

#include <QVector>

/*==================================================================*/
/* Класс, реализующий различные функции для математических расчётов */
/*==================================================================*/


/// \warning в некоторых случаях вместо bool применяется int и
///     вместо true  и false, соответственно, 1 и 0. Это
///     сделано для того, чтобы фрагмент проще было адаптировать
///     для работы в составе других программ, в том числе, написанных
///     на простом C (ANSI C)

class TMathMethods
{
  public:

    enum TOptimtype
    {
        opttypeY_BY_X = 0,
        opttypeZ_BY_X = 1,
        opttypeZ_BY_Y = 2,

        opttypeStub = 0
    };

    TMathMethods (void) 
    {
        Optimtype = opttypeY_BY_X; 
        SetRangeX (0.0, 1.0); 
        SetRangeY (0.0, 1.0); 
        FuncY = 0; 
        FuncZ = 0;

        DataArrayX = NULL;
        DataArrayY = NULL;
        DataArraySize = 0;
        DataArrayUseFlag = NULL;

        HoughParams_MinArraySize  = 20;
        HoughParams_RoWidthExit   = 1.0e-2;
        HoughParams_PhiWidthExit  = 1.0e-2;
        HoughParams_IterCountExit = 500;
        HoughParams_dPhiCount     = 100;
        HoughParams_dRoCount      = 10 ;

        PPA_PolynomPower      =  2;
        PPA_ApproximationArea = 10;

        SplInt_DataSetNULL ();
    }

   ~TMathMethods ()
    {
        DataArrayDelete ();
    }

    void SetRangeX (double argX0, double argXK) {X0=argX0; XK=argXK;}
    void SetFuncY  (double (*argFuncY)(double)) {FuncY = argFuncY;  }
    void MaxYByX   (double &Xmax, double &Ymax, double epsX = 1.0e-6, double epsY = 1.0e-8, int IterMaxCnt = 10000, int Method = 0);
    void MaxZByXY  (double &Xmax, double &Ymax, double &Zmax, 
                                                double epsX = 1.0e-6, double epsY = 1.0e-6, double epsZ = 1.0e-8, 
                                                                                            int IterMaxCnt = 10000, int Method = 0);
    void SetRangeY (double argY0, double argYK) {Y0=argY0; YK=argYK;}
    void SetFuncZ  (double (*argFuncZ)(double, double)) {FuncZ = argFuncZ;}
    void FindXByY  (double &X, double Y, double epsX = 1.0e-6, double epsY = 1.0e-8, int IterMaxCnt = 10000, int Method = 0);

    static double FindInVectorsYByX (QVector <double> x, QVector <double> y, double x_val);
    static double FindInVectorsYByXWithY2 (QVector <double> x, QVector <double> y, QVector <double> y2, double x_val, double y2_val);

    int  LinearEquationSystemGauss (int N, double *A, double *B, double *X);
    /**
     * @brief TMathMethods::PolynomApproximation - аппроксимация набора
     *        данных полиномом заданной степени.
     * @details Алгоритм создан с использованием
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
    int  PolynomApproximation      (int N, double *X, double *Y, int K, double *A);
    /**
     * @brief Polynom - значение полинома в точке ArgX
     * @param ArgX - аргумент (координата X)
     * @param PolynomPower - степень полинома
     * @param CoeffArray - массив коэффициентов полинома (размерность
     *     массива PolynomPower+1: от 0 до PolynomPower)
     * @return значение полинома
     */
    double Polynom           (double ArgX, int PolynomPower, double * CoeffArray);
    /**
     * @brief PolynomDeriv - аналогично @ref Polynom, но возвращает производную в точке ArgX
     */
    double PolynomDeriv      (double ArgX, int PolynomPower, double * CoeffArray);
    /**
     * @brief PolynomDeriv - аналогично @ref Polynom, но возвращает вторую производную в точке ArgX
     */
    double PolynomDerivDeriv (double ArgX, int PolynomPower, double * CoeffArray);

    double GaussRand           (double MO, double SKO);
    double GaussRandWithRange  (double X0, double XK , bool StrongFlag = true);

    void SetDataPointArray (double *argX, double *argY, int argN)
    {
        DataArrayDelete ();

        DataArraySize = argN;
        DataArrayX       = new double [DataArraySize];
        DataArrayY       = new double [DataArraySize];
        DataArrayUseFlag = new bool   [DataArraySize];

        for (int i=0; i<DataArraySize; i++)
        {
            DataArrayX [i] = argX [i];
            DataArrayY [i] = argY [i];
            DataArrayUseFlag [i] = true;
        }
    }
    int  FindLongestLinePartOfDataPointArray (double *pP1X, double *pP1Y, double *pP2X, double *pP2Y);
    /**
     * @brief LongestLinePartOfDataPointArray - поиск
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
    int  LongestLinePartOfDataPointArray           (double *pA, double *pB);
    int  LongestLinePartOfDataPointArrayWithPoints (double *pA, double *pB, int *pIdxFirst, int *pIdxLast);
//  int  DeleteLinePartOfDataPointArray  (double *pA, double *pB);
    double KbForLongestLinePartOfDataPointArray (double argA);

    int /*bool*/ GetPointOfDataPointArrayByIdx (int argIndex, double *argpX, double *argpY)
    {
        if (argIndex <  0            ) return 0; /*false;*/
        if (argIndex >= DataArraySize) return 0; /*false;*/
        *argpX = DataArrayX [argIndex];
        *argpY = DataArrayY [argIndex];
        return 1; /*true ;*/
    }

    /// \brief FindPointLeftOfXInDataPointArray поиск индекса точки в
    ///     массиве DataPointArray, у которой X находится сразу слева
    ///     от заданной точки или совпадает с ней
    ///     Предполагается, что массив точек DataPointArray отсортирован
    ///     по абсциссе (по X)
    /// \param x - X заданной точки
    /// \param argpIndex - индекс точки, лежащей левее x (или совпадающнй с ней)
    /// \return 1 (true ) если точка найденв, иначе, если левее x нет точек,
    ///     возвращается 0 (false)
    int /*bool*/ FindPointLeftOfXInDataPointArray  (double x, int *argpIndex);
    /// \brief FindPointRightOfXInDataPointArray поиск индекса точки в
    ///     массиве DataPointArray, у которой X находится сразу справа
    ///     от заданной точки (и не совпадает с ней)
    ///     Предполагается, что массив точек DataPointArray отсортирован
    ///     по абсциссе (по X)
    /// \param x - X заданной точки
    /// \param argpIndex - индекс точки, лежащей правее x
    /// \return 1 (true)  если точка найденв, иначе, если правее x нет точек,
    ///     возвращается 0 (false)
    int /*bool*/ FindPointRightOfXInDataPointArray (double x, int *argpIndex);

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
    int /*bool*/ IntervalForPieceApproxDataPointArray (double x, int N, int *argpIdxBegin, int *argpIdxEnd);

    /** @defgroup PPA - PIECEWISE-POLYNOMINAL APPROXIMATION OF FUNCTION -
     *      методы работы с таблично-заданными функциями, использующие
     *      кусочно-полиномиальную аппроксимацию.
     *  @brief Методы работают с функцией одной переменной, задаваемой таблично
     *      с помощью метода @ref SetDataPointArray . Методы используют
     *      представление функции в окрестности интересующей точки как
     *      полинома, аппроксимирующего несколько близлежащих точек.
     *  @details Методы дают возможность найти значение функции, а также
     *      её производных в любой точке. Значения функции - это тот же
     *      массив точек DataPointArray, который используют методы
     *      @ref FindLongestLinePartOfDataPointArray , @ref LongestLinePartOfDataPointArray
     *      и др. Для табличного задания функции используется @ref SetDataPointArray
     *      Чтобы задать параметры аппроксимации используются @ref PPA_SetPolynomPower ,
     *      и @ref PPA_SetApproximationArea
     *  @{
     */

    /// \brief PPA_SetPolynomPower - задаёт степень аппроксимирующего полинома для PPA-методов
    /// \details Если общее число точек, задающих функцию, меньше степени полинома,
    ///     то будет использоваться полином меньшей степени. Если число точек аппроксимации
    ///     меньше степени полинома, будет использован полином меньшей степени
    /// \param argPower - степень полинома (1..20)
    void PPA_SetPolynomPower      (int argPower) {PPA_PolynomPower = argPower;}

    /// \brief PPA_SetApproximationArea - задаёт число точек в окрестности интересующей
    ///     нас точки, по которым будет строиться аппроксимирующий полином
    /// \details Если общее число точек, задающих функцию, меньше числа точек аппроксимации,
    ///     то будет использоваться меньшее значение. Если число точек меньше степени
    ///     полинома, будет использован полином меньшей степени.
    ///     Если точка находится возле границы интервала табличного задания функции, то
    ///     для аппроксимации используются точки, прилегающие к границе. Если точка
    ///     находится в середине интервала, то половина точек аппроксимации будет
    ///     взята слева, а половина справа от интересующей нас точки
    /// \param argPointsCount - число точек, используемое для кусочной аппроксимации
    void PPA_SetApproximationArea (int argPointsCount) {PPA_ApproximationArea = argPointsCount;}

    double PPA_CalcFunction   (double Argument);
    double PPA_CalcDerivation (double Argument);
    double PPA_CalcDerivDeriv (double Argument);

    /** @} */

    /** @defgroup SplInt - SplineInterpolation -
     *      методы работы с таблично-заданными функциями, использующие
     *      кусочную интерполяцию сплайнами
     *  @brief Методы работают с функцией одной переменной, задаваемой таблично
     *      с помощью метода @ref SetDataPointArray . Методы используют
     *      представление функции в окрестности интересующей точки как
     *      полинома, аппроксимирующего несколько близлежащих точек.
     *  @details Методы дают возможность найти значение функции, а также
     *      её производных в любой точке (внутри диапазона заданных значений).
     *      Значения функции - это тот же
     *      массив точек DataPointArray, который используют методы
     *      @ref FindLongestLinePartOfDataPointArray , @ref LongestLinePartOfDataPointArray
     *      и др. Для табличного задания функции используется @ref SetDataPointArray
     *      Чтобы задать параметры аппроксимации используются @ref PPA_SetPolynomPower ,
     *      и @ref PPA_SetApproximationArea
     *  @{
     */

    /// \brief SplInt_Recalc - производит расчёт коэффициентов для сплайнов.
    /// Функция вызывается после того, как заданы наборы точек аргумента и
    /// результата
    void SplInt_Recalc ();

    /// \brief SplInt_CalcFunction - расчёт интерполированного сплайнами значения
    /// функции. Перед вызовом данного метода должны быть заданы табличные
    /// значения - наборы точек аргумента и результата, после чего должен быть
    /// вызван метод SplInt_Recalc.
    /// \param Argument - значение аргумента, для которого рассчитывается
    /// интерполированное значение функции. Если аргумент выходит за
    /// пределы таблично заданного диапазона значений, то значение
    /// будет неопределено
    /// \return
    double SplInt_CalcFunction   (double Argument);
    double SplInt_CalcDerivation (double Argument);
    double SplInt_CalcDerivDeriv (double Argument);

    /** @} */

    /// \brief LinInt_CalcFunction - расчёт линейно интерполированного значения
    /// функции. Перед вызовом данного метода должны быть заданы табличные
    /// значения - наборы точек аргумента и результата.
    /// \param Argument - значение аргумента, для которого рассчитывается
    /// интерполированное значение функции. Если аргумент выходит за
    /// пределы таблично заданного диапазона значений, то значение
    /// будет неопределено
    /// \return
    double LinInt_CalcFunction   (double Argument);
    double LinInt_CalcDerivation (double Argument);
    double LinInt_CalcDerivDeriv (double Argument);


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
    static void FindNearestPointInVectorsXY (QVector <double> X, QVector <double> Y,
                                             double x_min, double x_max, double y_min, double y_max,
                                             double x_target, double y_target,
                                             int &idx_result, double &x_result, double &y_result);

  private:

    double X0;
    double XK;
    double (*FuncY)(double);
    double  MFuncY (double);

    double Y0;
    double YK;
    double (*FuncZ)(double, double);

    double Xfixed;
    double Yfixed;
    TOptimtype Optimtype;

    double *DataArrayX;
    double *DataArrayY;
    int     DataArraySize;
    bool   *DataArrayUseFlag;
    void    DataArrayDelete ()
    {
        DataArraySize = 0;

        if (DataArrayX       != NULL) {delete [] DataArrayX      ; DataArrayX       = NULL;}
        if (DataArrayY       != NULL) {delete [] DataArrayY      ; DataArrayY       = NULL;}
        if (DataArrayUseFlag != NULL) {delete [] DataArrayUseFlag; DataArrayUseFlag = NULL;}
    }

    int    HoughParams_MinArraySize;
    double HoughParams_RoWidthExit ;
    double HoughParams_PhiWidthExit;
    double HoughParams_IterCountExit;
    int    HoughParams_dPhiCount;
    int    HoughParams_dRoCount ;

    friend double EfficiencyOfKb (double argKb);

    int PPA_PolynomPower;
    int PPA_ApproximationArea;

    double *SplInt_h;
    double *SplInt_l;
    double *SplInt_delta;
    double *SplInt_lambda;
    double *SplInt_c;
    double *SplInt_d;
    double *SplInt_b;

    void SplInt_DataSetNULL ();
    void SplInt_DataClear   ();
};

#endif // MATH_METHODS_H
