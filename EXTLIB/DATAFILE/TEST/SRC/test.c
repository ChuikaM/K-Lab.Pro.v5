#include <malloc.h>
#include <setjmp.h>
#ifndef _WIN32
#include <signal.h>
#endif // !_WIN32
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif // _WIN32

#include <stdio.h>

#include <cmockery.h>
#include "datafile.h"

/*==================================================================*/
/*                test for memory allocation                        */
/*==================================================================*/
static int imit_alloc_error_counter = 0;

int imit_alloc_error_on_attempt_1 (void)
{
    imit_alloc_error_counter ++;

    if (imit_alloc_error_counter == 1) return 1;
    else                               return 0;
}
int imit_alloc_error_on_attempt_2 (void)
{
    imit_alloc_error_counter ++;

    if (imit_alloc_error_counter == 2) return 1;
    else                               return 0;
}
int imit_alloc_error_on_attempt_3 (void)
{
    imit_alloc_error_counter ++;

    if (imit_alloc_error_counter == 3) return 1;
    else                               return 0;
}
int imit_alloc_error_on_attempt_4 (void)
{
    imit_alloc_error_counter ++;

    if (imit_alloc_error_counter == 4) return 1;
    else                               return 0;
}

void datafile_create_test_0 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:
    /* test for DataFile structure create and destroy */
    /* it must be no error (LastErrCode must be       */
    /* dferr.NOERR), and structure pointer must be    */
    /* not NULL                                       */
    df = DataFile_New (300, 50);
    assert_int_not_equal ((long)NULL, (long)df);
    assert_int_equal (dferr.NOERR, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_create_test_1 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:
    /* test for DataFile structure create and destroy */
    /* with imitation of fail when allocation memory  */
    /* for structure main data                        */
    /* it must be error (LastErrCode must be          */
    /* dferr.MEM_ALLOC), and structure pointer must   */
    /* be NULL                                        */
    condition_alloc_error_set (imit_alloc_error_on_attempt_1);
    df = DataFile_New (300, 50);
    assert_int_equal ((long)NULL, (long)df);
    assert_int_equal (dferr.MEM_ALLOC, DataFile_LastErrCode (df));
END:
    condition_alloc_error_del ();
    imit_alloc_error_counter = 0;
    DataFile_Destroy (df);
    return;
}

void datafile_create_test_2 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:
    /* test for DataFile structure create and destroy */
    /* with imitation of fail when allocation memory  */
    /* for readed line data                           */
    /* it must be error (LastErrCode must be          */
    /* dferr.MEM_ALLOC_LINE), and structure pointer   */
    /* must be NULL                                   */
    condition_alloc_error_set (imit_alloc_error_on_attempt_2);
    df = DataFile_New (300, 50);
    assert_int_equal ((long)NULL, (long)df);
    assert_int_equal (dferr.MEM_ALLOC_LINE, DataFile_LastErrCode (df));
END:
    condition_alloc_error_del ();
    imit_alloc_error_counter = 0;
    DataFile_Destroy (df);
    return;
}

void datafile_create_test_3 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:
    /* test for DataFile structure create and destroy */
    /* with imitation of fail when allocation memory  */
    /* for temporary string, used by parce procedure. */
    /* it must be error (LastErrCode must be          */
    /* dferr.MEM_ALLOC_LINE), and structure pointer   */
    /* must be NULL                                   */
    condition_alloc_error_set (imit_alloc_error_on_attempt_3);
    df = DataFile_New (300, 50);
    assert_int_equal ((long)NULL, (long)df);
    assert_int_equal (dferr.MEM_ALLOC_LINE, DataFile_LastErrCode (df));
END:
    condition_alloc_error_del ();
    imit_alloc_error_counter = 0;
    DataFile_Destroy (df);
    return;
}

void datafile_create_test_4 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:
    /* test for DataFile structure create and destroy */
    /* with imitation of fail when allocation memory  */
    /* for number-values of current readed line.      */
    /* it must be error (LastErrCode must be          */
    /* dferr.MEM_ALLOC_VALS), and structure pointer   */
    /* must be NULL                                   */
    condition_alloc_error_set (imit_alloc_error_on_attempt_4);
    df = DataFile_New (300, 50);
    assert_int_equal ((long)NULL, (long)df);
    assert_int_equal (dferr.MEM_ALLOC_VALS, DataFile_LastErrCode (df));
END:
    condition_alloc_error_del ();
    imit_alloc_error_counter = 0;
    DataFile_Destroy (df);
    return;
}

/*==================================================================*/
/*             test for no-existing datafile structure              */
/*==================================================================*/
void datafile_noexist_test_01 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to file opening (without create DataFile structure):     */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_FileOpen                                   */
    /* Description: Open file with data and go to begin of them         */
    /*              Returns error code if error, or 0 if all is right   */
    /*              Index of the current readed line will be set to 0   */
    res = DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_02 (void **state)
{   /*
VAR: */
    TDataFile *df;
    char *res;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to read line (without create DataFile structure):        */
    /* res must be NULL, LastErrCode must be dferr.NOEXIST              */
    /* Function:    DataFile_ReadNextNoVoidLine                         */
    /* Description: Read next non void line from current position in    */
    /*              file to the string in DataFile structure            */
    /*              Returns pointer to current readed line, or NULL if  */
    /*              there are no non-void lines                         */
    /*              If error (i.e. if file isn't opened) then returns   */
    /*              NULL and the error code will be set (see descrip-   */
    /*              tion for function DataFile_LastErrCode)             */
    res = DataFile_ReadNextNoVoidLine (df);
    assert_int_equal (NULL, (int)res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_03 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to parce line (without create DataFile structure):       */
    /* res must be NULL, LastErrCode must be dferr.NOEXIST              */
    /* Function:    DataFile_ParceReadedLine                            */
    /* Description: Parces last readed (non void) line - get from line  */
    /*              number-values and store to the float array in       */
    /*              DataFile structure                                  */
    /*              Returns count of detected number-values of this     */
    /*              line, or 0 if there are no number-values  or if     */
    /*              there is an error                                   */
    res = DataFile_ParceReadedLine (df);
    assert_int_equal (0, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_04 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to get number value (without create DataFile structure): */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_GetNumberValue                             */
    /* Description: Get one number-value from last readed and parced    */
    /*              line by index                                       */
    /*              argIdx - index from 1 to count of detected number-  */
    /*                       values in parced line (see description for */
    /*                       function DataFile_ParceReadedLine)         */
    /*              argPVal - pointer to variable for getting the value */
    /*              Returns error code if error, or 0 if all is right   */
    res = DataFile_GetNumberValue (df, 1, &val);
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_05 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to check for EOF (without create DataFile structure):    */
    /* res must be 1, LastErrCode must be dferr.NOEXIST                 */
    /* Function:    DataFile_IsEOF                                      */
    /* Description: Check - is the end of file reached                  */
    /*              if the current position of opened file is the end   */
    /*              of file (EOF), then returns 1, else returns 0       */
    /*              If error (i.e. if file isn't opened) then returns 1 */
    /*              and the error code will be set (see description for */
    /*              function DataFile_LastErrCode)                      */
    res = DataFile_IsEOF (df);
    assert_int_equal (1, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_06 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to go to the BOF (without create DataFile structure):    */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_GoBOF                                      */
    /* Description: Set the current position in opened file to begin of */
    /*              file (BOF)                                          */
    /*              Returns error code if error (i.e. if file isn't     */
    /*              opened), or 0 if all is right                       */
    /*              Index of the current readed line will be set to 0   */
    res = DataFile_GoBOF (df);
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_07 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the max count of char in one line of file         */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetMaxLineSize                             */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetMaxLineSize (df, 1000);
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_08 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the max count of number-values in one line of     */
    /* the file                                                         */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetMaxValPerLine                           */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetMaxValPerLine (df, 100);
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_09 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the symbol of decimal point, used in file         */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetDecimalPoint                            */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetDecimalPoint (df, '.');
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_10 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the c-string, which contains all the              */
    /* characters of which the number may consist                       */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetCharOfNumb                              */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetCharOfNumb (df, "+-1234567890");
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_11 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the c-string, which contains all the              */
    /* characters, which are the delimiters                             */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetCharOfDelim                             */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetCharOfDelim (df, "\t ;");
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_12 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the c-string, which contains all the              */
    /* characters, which are void space                                 */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetCharOfVoid                              */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetCharOfVoid (df, "\t ");
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_13 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the c-string, which is a sign of the              */
    /* beginning of the comment                                         */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetComment                                 */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetComment (df, "#");
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_test_14 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    float val;
BEGIN:
    /* test for attempt to operate with DataFile structure, which was   */
    /* not created                                                      */

    /* attempt to set the sign that the pair of characters              */
    /* CR/LF ('\n' and '\r') is one new line                            */
    /* (without create DataFile structure):                             */
    /* res must be dferr.NOEXIST, LastErrCode must be dferr.NOEXIST     */
    /* Function:    DataFile_SetCountCRLFOnce                           */
    /* Description:                                                     */
    /*              DataFile_SetXXX -                                   */
    /*              Functions for setting values to different config    */
    /*              parameters                                          */
    /*              All these functions returns error code if error     */
    /*              (i.e. if value is incorrect), or 0 if all is right  */
    /*              Normal using offf these functions is call after     */
    /*              creating DataFile structure and before opening the  */
    /*              file with data                                      */
    res = DataFile_SetCountCRLFOnce (df, 1);
    assert_int_equal (dferr.NOEXIST, res);
    assert_int_equal (dferr.NOEXIST, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}


/*==================================================================*/
/*             test for no-existing current readed line             */
/*==================================================================*/
void datafile_noexist_line_test_01 (void **state)
{   /*
VAR: */
    TDataFile *df;
    char *res;
    char *save_cur_line;    /* save pointer to current readed line */
BEGIN:
    /* test for attempt to operate with current readed line, which was  */
    /* not created                                                      */

    /* attempt to read next non void line (when memory for the line was */
    /* not be allocated):                                               */
    /* res must be NULL, LastErrCode must be dferr.NOEXIST_LINE         */
    /* Function:    DataFile_ReadNextNoVoidLine                         */
    /* Description: Read next non void line from current position in    */
    /*              file to the string in DataFile structure            */
    /*              Returns pointer to current readed line, or NULL if  */
    /*              there are no non-void lines                         */
    /*              If error (i.e. if file isn't opened) then returns   */
    /*              NULL and the error code will be set (see descrip-   */
    /*              tion for function DataFile_LastErrCode)             */
    df = DataFile_New (300, 50);
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");

    save_cur_line = df->locCurLine;
    df->locCurLine = (char *)NULL;
    res = DataFile_ReadNextNoVoidLine (df);
    df->locCurLine = save_cur_line;

    assert_int_equal ((int)NULL, (int)res);
    assert_int_equal (dferr.NOEXIST_LINE, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_line_test_02 (void **state)
{   /*
VAR: */
    TDataFile *df;
    char *res1;
    int   res2;
    char *save_cur_line;    /* save pointer to current readed line */
BEGIN:
    /* test for attempt to operate with current readed line, which was  */
    /* not created                                                      */

    /* attempt to parce readed line (when memory for the line was       */
    /* not be allocated):                                               */
    /* res must be 0, LastErrCode must be dferr.NOEXIST_LINE            */
    /* Function:    DataFile_ParceReadedLine                            */
    /* Description: Parces last readed (non void) line - get from line  */
    /*              number-values and store to the float array in       */
    /*              DataFile structure                                  */
    /*              Returns count of detected number-values of this     */
    /*              line, or 0 if there are no number-values  or if     */
    /*              there is an error                                   */
    df = DataFile_New (300, 50);
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    res1 = DataFile_ReadNextNoVoidLine (df);

    save_cur_line = df->locCurLine;
    df->locCurLine = (char *)NULL;
    res2 = DataFile_ParceReadedLine (df);
    df->locCurLine = save_cur_line;

    assert_int_equal (0, (int)res2);
    assert_int_equal (dferr.NOEXIST_LINE, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}


/*==================================================================*/
/*            test for no-existing array of number-values           */
/*==================================================================*/
void datafile_noexist_vals_test_01 (void **state)
{   /*
VAR: */
    TDataFile *df;
    char *res1;
    int   res2;
    float *save_val_array;    /* save pointer to current readed line */
BEGIN:
    /* attempt to parce readed line (when memory for the array of       */
    /* number-values was not be allocated):                             */
    /* res must be 0, LastErrCode must be dferr.NOEXIST_VALS            */
    /* Function:    DataFile_ParceReadedLine                            */
    /* Description: Parces last readed (non void) line - get from line  */
    /*              number-values and store to the float array in       */
    /*              DataFile structure                                  */
    /*              Returns count of detected number-values of this     */
    /*              line, or 0 if there are no number-values  or if     */
    /*              there is an error                                   */
    df = DataFile_New (300, 50);
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    res1 = DataFile_ReadNextNoVoidLine (df);

    save_val_array = df->locCurValArray;
    df->locCurValArray = (char *)NULL;
    res2 = DataFile_ParceReadedLine (df);
    df->locCurValArray = save_val_array;

    assert_int_equal (0, (int)res2);
    assert_int_equal (dferr.NOEXIST_VALS, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}

void datafile_noexist_vals_test_02 (void **state)
{   /*
VAR: */
    TDataFile *df;
    char *res1;
    int   res2;
    int   res3;
    float  val;
    float *save_val_array;    /* save pointer to current readed line */
BEGIN:
    /* attempt to get number value from parced readed line (when memory */
    /* for the array of number-values was not be allocated):            */
    /* res must be dferr.NOEXIST_VALS, LastErrCode must be              */
    /* dferr.NOEXIST_VALS                                               */
    /* Function:    DataFile_GetNumberValue                             */
    /* Description: Get one number-value from last readed and parced    */
    /*              line by index                                       */
    /*              argIdx - index from 1 to count of detected number-  */
    /*                       values in parced line (see description for */
    /*                       function DataFile_ParceReadedLine)         */
    /*              argPVal - pointer to variable for getting the value */
    /*              Returns error code if error, or 0 if all is right   */
    df = DataFile_New (300, 50);
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    res1 = DataFile_ReadNextNoVoidLine (df);
    res2 = DataFile_ParceReadedLine (df);

    save_val_array = df->locCurValArray;
    df->locCurValArray = (char *)NULL;
    res3 = DataFile_GetNumberValue (df, 1, &val);
    df->locCurValArray = save_val_array;

    assert_int_equal (dferr.NOEXIST_VALS, res3);
    assert_int_equal (dferr.NOEXIST_VALS, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
    return;
}



/*==================================================================*/
/*                test for file opening/no opening                  */
/*==================================================================*/
void datafile_fileopen_test (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
BEGIN:

    df = DataFile_New (300, 50);

    /* test for file open */
    /* Function:    DataFile_FileOpen                                   */
    /* Description: Open file with data and go to begin of them         */
    /*              Returns error code if error, or 0 if all is right   */
    /*              Index of the current readed line will be set to 0   */

    /* normal file opening: res must be 0, LastErrCode must be dferr.NOERR */
    res = DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    assert_int_equal (0, res);
    assert_int_equal (dferr.NOERR, DataFile_LastErrCode (df));

    /* cannot file opening: res must be not 0, and must be equal dferr.CANT_OPEN_FILE,
       LastErrCode must be dferr.CANT_OPEN_FILE */
    res = DataFile_FileOpen (df, "..\\DATA\\noexist_file.txt");
    assert_int_not_equal (0, res);
    assert_int_equal (dferr.CANT_OPEN_FILE, res);
    assert_int_equal (dferr.CANT_OPEN_FILE, DataFile_LastErrCode (df));

END:
    DataFile_Destroy (df);
}

/*==================================================================*/
/*                test for opened file unavailability               */
/*==================================================================*/
void datafile_no_opened_file_test_01 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    char *resc;
BEGIN:

    df = DataFile_New (300, 50);

    /* attempt to read line from file, when file isn't opened           */
    /* res must be NULL, LastErrCode must be dferr.NO_OPENED_FILE       */
    /* Function:    DataFile_ReadNextNoVoidLine                         */
    /* Description: Read next non void line from current position in    */
    /*              file to the string in DataFile structure            */
    /*              Returns pointer to current readed line, or NULL if  */
    /*              there are no non-void lines                         */
    /*              If error (i.e. if file isn't opened) then returns   */
    /*              NULL and the error code will be set (see descrip-   */
    /*              tion for function DataFile_LastErrCode)             */
    resc = DataFile_ReadNextNoVoidLine (df);
    assert_int_equal (NULL, (int)resc);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));

    /* attempt to read line from file, when file is opened              */
    /* res must be not NULL, LastErrCode must be dferr.NOERR            */
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    resc = DataFile_ReadNextNoVoidLine (df);
    assert_int_not_equal (NULL, (int)resc);
    assert_int_equal (dferr.NOERR, DataFile_LastErrCode (df));

    /* attempt to read line from file, when file firstly was opened and */
    /* then closed                                                      */
    /* res must be NULL, LastErrCode must be dferr.NO_OPENED_FILE       */
    DataFile_FileClose (df);
    resc = DataFile_ReadNextNoVoidLine (df);
    assert_int_equal (NULL, (int)resc);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));

    /* attempt to read line from file, when file opening was failed     */
    /* res must be NULL, LastErrCode must be dferr.NO_OPENED_FILE       */
    res = DataFile_FileOpen (df, "..\\DATA\\noexist_file.txt");
    resc = DataFile_ReadNextNoVoidLine (df);
    assert_int_equal (NULL, (int)resc);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
}

void datafile_no_opened_file_test_02 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    char *resc;
BEGIN:

    df = DataFile_New (300, 50);

    /* attempt to check the end of file, when file isn't opened         */
    /* res must be 1, LastErrCode must be dferr.NO_OPENED_FILE          */
    /* Function:    DataFile_IsEOF                                      */
    /* Description: Check - is the end of file reached                  */
    /*              if the current position of opened file is the end   */
    /*              of file (EOF), then returns 1, else returns 0       */
    /*              If error (i.e. if file isn't opened) then returns 1 */
    /*              and the error code will be set (see description for */
    /*              function DataFile_LastErrCode)                      */
    res = DataFile_IsEOF (df);
    assert_int_equal (1, res);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));

    /* attempt to check the end of file, when file is opened            */
    /* res must be 0, LastErrCode must be dferr.NOERR                   */
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    res = DataFile_IsEOF (df);
    assert_int_equal (0, res);
    assert_int_equal (dferr.NOERR, DataFile_LastErrCode (df));

    /* attempt to check the end of file, when file firstly was opened   */
    /* and then closed                                                  */
    /* res must be 1, LastErrCode must be dferr.NO_OPENED_FILE          */
    DataFile_FileClose (df);
    res = DataFile_IsEOF (df);
    assert_int_equal (1, res);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));

    /* attempt to check the end of file, when file opening was failed   */
    /* res must be 1, LastErrCode must be dferr.NO_OPENED_FILE          */
    res = DataFile_FileOpen (df, "..\\DATA\\noexist_file.txt");
    res = DataFile_IsEOF (df);
    assert_int_equal (1, res);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
}

void datafile_no_opened_file_test_03 (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    char *resc;
BEGIN:

    df = DataFile_New (300, 50);

    /* attempt to go to the begin of file, when file isn't opened       */
    /* res must be dferr.NO_OPENED_FILE, LastErrCode must be            */
    /* dferr.NO_OPENED_FILE                                             */
    /* Function:    DataFile_GoBOF                                      */
    /* Description: Set the current position in opened file to begin of */
    /*              file (BOF)                                          */
    /*              Returns error code if error (i.e. if file isn't     */
    /*              opened), or 0 if all is right                       */
    /*              Index of the current readed line will be set to 0   */
    res = DataFile_GoBOF (df);
    assert_int_equal (dferr.NO_OPENED_FILE, res);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));

    /* attempt to go to the begin of file, when file is opened          */
    /* res must be 0, LastErrCode must be dferr.NOERR                   */
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    res = DataFile_GoBOF (df);
    assert_int_equal (0, res);
    assert_int_equal (dferr.NOERR, DataFile_LastErrCode (df));

    /* attempt to go to the begin of file, when file firstly was opened */
    /* and then closed                                                  */
    /* res must be dferr.NO_OPENED_FILE, LastErrCode must be            */
    /* dferr.NO_OPENED_FILE                                             */
    DataFile_FileClose (df);
    res = DataFile_GoBOF (df);
    assert_int_equal (dferr.NO_OPENED_FILE, res);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));

    /* attempt to go to the begin of file, when file opening was failed */
    /* res must be dferr.NO_OPENED_FILE, LastErrCode must be            */
    /* dferr.NO_OPENED_FILE                                             */
    res = DataFile_FileOpen (df, "..\\DATA\\noexist_file.txt");
    res = DataFile_GoBOF (df);
    assert_int_equal (dferr.NO_OPENED_FILE, res);
    assert_int_equal (dferr.NO_OPENED_FILE, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
}

/*==================================================================*/
/*       test for error handling when go to begin of the file       */
/*==================================================================*/
static int make_fseek_error_flag = 0;

int _test_fseek (FILE *stream, long offset, int origin)
{   /*
VAR: */
    int res = 0;
BEGIN:
    if (make_fseek_error_flag) res = 1;
    else                       res = fseek (stream, offset, origin);
END:
    return res;
}

void datafile_go_BOF_error_test (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    char *resc;
BEGIN:

    df = DataFile_New (300, 50);

    /* attempt to go to the beginning of the file, when fseek fails and */
    /* generates an error                                               */
    /* res must be dferr.NO_OPENED_FILE, LastErrCode must be            */
    /* dferr.NO_OPENED_FILE                                             */
    /* Function:    DataFile_GoBOF                                      */
    /* Description: Set the current position in opened file to begin of */
    /*              file (BOF)                                          */
    /*              Returns error code if error (i.e. if file isn't     */
    /*              opened), or 0 if all is right                       */
    /*              Index of the current readed line will be set to 0   */
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    make_fseek_error_flag = 1;
    res = DataFile_GoBOF (df);
    make_fseek_error_flag = 0;
    assert_int_equal (dferr.CANT_GO_BOF, res);
    assert_int_equal (dferr.CANT_GO_BOF, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
}

/*==================================================================*/
/*                 test for error of void readed line               */
/*==================================================================*/
void datafile_rdline_is_void_error_test (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    char *resc;
BEGIN:

    df = DataFile_New (300, 50);

    /* attempt to parce readed line, when it is void (not existed)      */
    /* res must be 0, LastErrCode must be RDLINE_IS_VOID                */
    /* Function:    DataFile_ParceReadedLine                            */
    /* Description: Parces last readed (non void) line - get from line  */
    /*              number-values and store to the float array in       */
    /*              DataFile structure                                  */
    /*              Returns count of detected number-values of this     */
    /*              line, or 0 if there are no number-values  or if     */
    /*              there is an error                                   */

    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    res = DataFile_ParceReadedLine (df);
    assert_int_equal (0, res);
    assert_int_equal (dferr.RDLINE_IS_VOID, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
}

/*==================================================================*/
/*   test for error when copy readed line to the temporary string   */
/*==================================================================*/
void datafile_rdline_cant_copy_error_test (void **state)
{   /*
VAR: */
    TDataFile *df;
    int res;
    char *resc;
    char *save_tmp_string;    /* save pointer to temporary copy of the readed line */
BEGIN:

    df = DataFile_New (300, 50);

    /* attempt to parce readed line, when there is no temporary string  */
    /* for copy of the readed line                                      */
    /* res must be 0, LastErrCode must be RDLINE_CANT_COPY              */
    /* Function:    DataFile_ParceReadedLine                            */
    /* Description: Parces last readed (non void) line - get from line  */
    /*              number-values and store to the float array in       */
    /*              DataFile structure                                  */
    /*              Returns count of detected number-values of this     */
    /*              line, or 0 if there are no number-values  or if     */
    /*              there is an error                                   */
    DataFile_FileOpen (df, "..\\DATA\\test1.txt");
    resc = DataFile_ReadNextNoVoidLine (df);

    save_tmp_string = df->locTmpStringForParcing;
    df->locTmpStringForParcing = (char *)NULL;
    res = DataFile_ParceReadedLine (df);
    df->locTmpStringForParcing = save_tmp_string;

    assert_int_equal (0, res);
    assert_int_equal (dferr.RDLINE_CANT_COPY, DataFile_LastErrCode (df));
END:
    DataFile_Destroy (df);
}

/*==================================================================*/
/*                               main                               */
/*==================================================================*/
int main (int argc, char **argv)
{   /*
VAR: */
    char c;
/*  UnitTest tests [1];*/
    UnitTest tests [] = {
                             unit_test (datafile_create_test_0),
                             unit_test (datafile_create_test_1),
                             unit_test (datafile_create_test_2),
                             unit_test (datafile_create_test_3),
                             unit_test (datafile_create_test_4),
                             unit_test (datafile_noexist_test_01),
                             unit_test (datafile_noexist_test_02),
                             unit_test (datafile_noexist_test_03),
                             unit_test (datafile_noexist_test_04),
                             unit_test (datafile_noexist_test_05),
                             unit_test (datafile_noexist_test_06),
                             unit_test (datafile_noexist_test_07),
                             unit_test (datafile_noexist_test_08),
                             unit_test (datafile_noexist_test_09),
                             unit_test (datafile_noexist_test_10),
                             unit_test (datafile_noexist_test_11),
                             unit_test (datafile_noexist_test_12),
                             unit_test (datafile_noexist_test_13),
                             unit_test (datafile_noexist_test_14),
                             unit_test (datafile_noexist_line_test_01),
                             unit_test (datafile_noexist_line_test_02),
                             unit_test (datafile_noexist_vals_test_01),
                             unit_test (datafile_noexist_vals_test_02),
                             unit_test (datafile_fileopen_test),
                             unit_test (datafile_no_opened_file_test_01),
                             unit_test (datafile_no_opened_file_test_02),
                             unit_test (datafile_no_opened_file_test_03),
                             unit_test (datafile_go_BOF_error_test),
                             unit_test (datafile_rdline_is_void_error_test),
                             unit_test (datafile_rdline_cant_copy_error_test)
                        };
BEGIN:
    printf ("test for DataFile\n");
    fflush (stdin);
    c = getc (stdin);


/*  tests [0] = unit_test (datafile_fileopen_test); */
    run_tests (tests);
END:
    printf ("----------------------------------------------\n");
    return 0;
}
