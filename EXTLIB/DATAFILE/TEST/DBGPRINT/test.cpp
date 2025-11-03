/********************************************************************/
/*            Test/Demo program for Debug Print library             */
/* 2012, 2013                                                 jasha */
/********************************************************************/

#include "dbgprint.h"

/*------------------------------------------------------------------*/
/*                 prototypes of internal functions                 */
/*------------------------------------------------------------------*/
int FuncA (void);
int FuncB (void);


/*------------------------------------------------------------------*/
/*                               main                               */
/*------------------------------------------------------------------*/
/* list of parameters of main-function is needed to initialize Debug Print */
int main (int argc, char *argv[])
{
    /* ----- initialize Debug Print ----- */

    /* debug-flag, which will be searched in command-line is "-d" */
    /* for example, command line "test.exe -d=dbg_log.txt" will   */
    /* start to run test.exe with activated Debug Print, and all  */
    /* debug messages will be printed to file dbg_log.txt         */
    DBG_Init ("-d", argc, argv);

    /* ----- main work of program ----- */

    FuncA ();
    FuncB ();

    /* ----- deinitialize Debug Print ----- */

    /* after this operator, Debug Print will be desactivated */
    DBG_Deinit ();
}

/*------------------------------------------------------------------*/
/*                             FuncA                                */
/*------------------------------------------------------------------*/
int FuncA (void)
{
    /* Begin Step */
    int  i;
    long l;
    DBG_Print (dbgmsgBEGIN, "FuncA");

    /* Step1 */
    DBG_Print (dbgmsgNORMAL, "Step1");
    for (i=0; i<5; i++)
    {
        DBG_Print (dbgmsgNORMAL, "i=%d", i);
    }

    /* Step2 */
    DBG_Print (dbgmsgNORMAL, "Step2");
    for (i=1, l=1; i<5; i++)
    {
        l = l * 2;
        DBG_Print (dbgmsgNORMAL, "2^%d = %d", i, l);
    }

    /* End Step */
    DBG_Print (dbgmsgEND  , "FuncA");
    return 0;
}
/*------------------------------------------------------------------*/
/*                             FuncB                                */
/*------------------------------------------------------------------*/
int FuncB (void)
{
    /* Begin Step */
    float f = 0.75;
    DBG_Print (dbgmsgBEGIN, "FuncB");

    /* Step1 */
    DBG_Print (dbgmsgNORMAL, "Step1");
    DBG_Print (dbgmsgNORMAL, "f=%f", f);

    /* Step2 - call FuncA */
    DBG_Print (dbgmsgNORMAL, "Step2");
    FuncA ();

    /* Step3 */
    DBG_Print (dbgmsgNORMAL, "Step3");
    f = f * 10.0;
    DBG_Print (dbgmsgNORMAL, "f=%f", f);

    /* End Step */
    DBG_Print (dbgmsgEND  , "FuncB");
    return 0;
}

