#ifndef __DBG_PRINT_C__
#define __DBG_PRINT_C__
/********************************************************************/
/*                      Debug Print library                         */
/* 2012                                                       jasha */
/********************************************************************/

/* ATTENTION! All explanations about using this library see in head */
/*            file dbgprint.h                                       */

#include <stdio.h>
#include <string.h>
#include "dbgprint.h"

/*------------------------------------------------------------------*/
/*             internal (static) data of the library                */
/*------------------------------------------------------------------*/
static int Inited = 0;
static int IsOn   = 0;
static int Paused = 0;
static FILE *fp = (FILE *)NULL;
static int Shift = 0;


/*------------------------------------------------------------------*/
/*                           functions                              */
/*------------------------------------------------------------------*/

/* ----- DBG_Init - initialization of Debug Print ----- */

/* DBG_Init need to initialize parameters of Debug Print. */
/* These parameters are:                                  */
/* - flag "use or not use debug printing"                 */
/* - file to output debug messages                        */
/* For setting this parameters, we need transmit to fun-  */
/* ction string with debug-flag description and real      */
/* command-line.                                          */
/* Prototype:                                             */
/* int DBG_Init (char *dbg_flag, int argc, char *argv[]); */
/* where                                                  */
/*     dbg_flag - C-string, contained debug-flag, which   */
/*                will be searched in real command line.  */
/*                If it will be found, then debug print   */
/*                will work. Else no debug messages will  */
/*                be outed. For example, dbg_flag parame- */
/*                ter may be "-d"                         */
/*     argc, argv - data of real command line, getted by  */
/*                "main" function.                        */
/*                DBG_Init searches in command line the   */
/*                debug_flag and, if it found, sign "="   */
/*                and file-name after flag. File-name is  */
/*                name of file (stream), to which will be */
/*                outed all debug messages. If there is   */
/*                no file-name, then all messages will be */
/*                printed into stderr.                    */
/* Function returns 0 if debug printing is off (if there  */
/* is not debug-flag in command line or if the output fi- */
/* le can't be opened for writing). Else returns 1.       */
/* Usage example:                                         */
/* DBG_Init ("-d", argc, argv);                           */
/* In this case, command lines will be interpreted as:    */
/* command line                            effect         */
/* program.exe                      no debug printing     */
/* program.exe -a                   no debug printing     */
/* program.exe -D                   no debug printing     */
/* program.exe /d                   no debug printing     */
/* program.exe -d              debug printing into stderr */
/* program.exe -d=             debug printing into stderr */
/* program.exe -d=log.txt     debug printing into log.txt */
/*                                                        */
/* If DBG_Init will not be called, then instead all debug */
/* messages will be outed "Debug printing not initiali-   */
/* zed, please, make call DBG_Init". It will be outed to  */
/* stderr.                                                */
/* !!!ATT!!! - this behavior now it changed! Now if Init  */
/*             will not be called, then no debug messages */
/*             will be printed.                           */
/* 2013.06.08                                       jasha */

int DBG_Init (char *dbg_flag, int argc, char *argv[])
{   /*
VAR: */
    int dbg_flag_len = 0;
    int i = 1;
    int found = 0;
    int end_search = 0;
    int curr_cmp_len = 0;
    char filename [DBG_FILENAME_MAX_SIZE];
BEGIN:
    IsOn   = 0;
    Inited = 0;
    Shift  = 0;

    /* check for non-void dbg_flag */
    dbg_flag_len = strlen(dbg_flag);
    if (dbg_flag_len <= 0) goto END;

    /* check for argc > 1 */
    if (argc <= 1) goto END;
    
    /* searching dbg_flag in command line */
    i = 1;
    found = 0;
    while ( !end_search )
    {
        curr_cmp_len = strlen (argv[i]);
        if (curr_cmp_len > dbg_flag_len) curr_cmp_len = dbg_flag_len;
        if (strncmp (dbg_flag, argv[i], curr_cmp_len) == 0)
        {
            found = i;
            end_search = 1;
        }
        else
        {
            i++;
            if (i>=argc) end_search = 1;
        }
    }
    if (!found) goto END;
    else        IsOn = 1;

    /* get the name of debug-file and open it */
    strcpy (filename, "");
    if (strlen (argv[found]) <= (dbg_flag_len+1)) {fp = stderr; goto END;}
    if (*(argv[found]+dbg_flag_len) != '=')       {fp = stderr; goto END;}
    strcpy (filename, (argv[found]+dbg_flag_len+1));
    fp = fopen (filename, "w");
    if (fp == (FILE *)NULL) {IsOn = 0; goto END;}

END:
    /* set "Inited" flag */
    Inited = 1;
    /* reset "Paused" flag */
    Paused = 0;

    return IsOn;
}


/* ----- DBG_Deinit - deinitialization of Debug Print ----- */

/* DBG_Deinit closes opened debug file if it is needed    */

void DBG_Deinit ()
{
    Inited = 0;

    if (fp == stderr      ) return;
    if (fp == (FILE *)NULL) return;
    fclose (fp);
    fp = (FILE *) NULL;
    return;
}


/* ----- DBG_Print - printing the debug messages ----- */

/* Printing the debug message into file.                  */
/* Function has two parameters - message type and message */
/* text. Message type define is it a normal, begin or end */
/* message. Message text - just a text of a message.      */
/* Prototype:                                             */
/* void DBG_Print (TDbgMsgType type, char *msg);          */
/* where                                                  */
/*     type - one of enumeration TDbgMsgType.             */
/*            Description of type TDbgMsgType see above.  */
/*     msg - text of a debug message.                     */
/* Usage example:                                         */
/* int FuncA ()                                           */
/* {                                                      */
/*     DBG_Print (dbgmsgBEGIN, "FuncA");                  */
/*     ...                                                */
/*     DBG_Print (dbgmsgNORMAL, "Step1");                 */
/*     ...                                                */
/*     DBG_Print (dbgmsgNORMAL, "Step2");                 */
/*     ...                                                */
/*     DBG_Print (dbgmsgEND  , "FuncA");                  */
/* }                                                      */
/* int FuncB ()                                           */
/* {                                                      */
/*     DBG_Print (dbgmsgBEGIN, "FuncB");                  */
/*     ...                                                */
/*     DBG_Print (dbgmsgNORMAL, "Step1");                 */
/*     ...                                                */
/*     FuncA ();                                          */
/*     ...                                                */
/*     DBG_Print (dbgmsgNORMAL, "Step2");                 */
/*     ...                                                */
/*     DBG_Print (dbgmsgEND  , "FuncB");                  */
/* }                                                      */
/* int main (int argc, char *argv[])                      */
/* {                                                      */
/*     DBG_Init ("-d", argc, argv);                       */
/*     FuncB ();                                          */
/*     DBG_Deinit ();                                     */
/* }                                                      */
/* In this case, in debug output file will be printed     */
/* next lines (DBG_MSG_SHIFTING == 4):                    */
/* -- BEGIN -- FuncB                                      */
/*     Step1                                              */
/*     -- BEGIN -- FuncA                                  */
/*         Step1                                          */
/*         Step2                                          */
/*     -- END -- FuncA                                    */
/*     Step2                                              */
/* -- END -- FuncB                                        */
/*                                                        */
/* !!!ATT!!! - this behavior now it changed! Now if Init  */
/*             will not be called, then no debug messages */
/*             will be printed.                           */
/* 2013.06.08                                       jasha */

void DBG_Print (TDbgMsgType type, char *msg, ...)
{
    int i;
    va_list args;
    if (!IsOn) return;
    if (Paused) return;
    if (!Inited)
    {
/* !!!ATT!!! changed behavior
        fprintf (stderr, "Debug printing not initialized, please, make call DBG_Init");
*/      return;
    }

    fprintf (fp, "\n");

    if (type == dbgmsgEND)
    {
        Shift -= DBG_MSG_SHIFTING;
        if (Shift < 0) Shift = 0;
    }

    for (i=0; i<Shift; i++) fprintf (fp, " ");

    if (type == dbgmsgBEGIN)
    {
        fprintf (fp, "-- BEGIN -- ");
        Shift += DBG_MSG_SHIFTING;
    }
    else if (type == dbgmsgEND)
    {
        fprintf (fp, "-- END -- ");
    }

//  fprintf (fp, "%s", msg);
    va_start (args, msg);
    vfprintf (fp, msg, args);
    va_end (args);

    return;
}

/* DBG_Suspend and DBG_Resume - functions for suspending and */
/* resuming the printing of the debug messages.              */
/* DBG_Suspend - temporary setting off the printing of the   */
/* debug messages. If printing is suspended, then DBG_Print  */
/* function will don't work                                  */
/* DBG_Resume - setting on the printing of the debug messa-  */
/* ges. It can be use to resume debug printing after using   */
/* DBG_Suspend.                                              */
/* Typical use of DBG_Suspend and DBG_Resume:                */
/*                                                           */
/* int main (int argc, char *argv[])                         */
/* {                                                         */
/*     DBG_Init ("-d", argc, argv);                          */
/*     FuncA ();                                             */
/*     DBG_Suspend ();                                       */
/*     FuncB ();                                             */
/*     DBG_Resume ();                                        */
/*     FuncC ();                                             */
/*     FuncD ();                                             */
/*     DBG_Deinit ();                                        */
/* }                                                         */
/* In example above all debug messages from FuncA, FuncC and */
/* will be printed, but messages from FuncB will not be      */
/* printed.                                                  */

/* ----- DBG_Suspend - suspending (Set OFF) the printing of the debug messages ----- */

void DBG_Suspend () {Paused = 1;}

/* ----- DBG_Resume - resume (Set ON) the printing of the debug messages ----- */

void DBG_Resume () {Paused = 0;}

#endif/*__DBG_PRINT_C__*/
