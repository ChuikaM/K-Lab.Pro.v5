#ifndef __DBG_PRINT_H__
#define __DBG_PRINT_H__
/********************************************************************/
/*                Interface of Debug Print library                  */
/* 2012, 2013                                                 jasha */
/********************************************************************/

#include <stdarg.h>
/*------------------------------------------------------------------*/
/*                       constants definition                       */
/*------------------------------------------------------------------*/

/* ----- DBG_MSG_SHIFTING ----- */

/* DBG_MSG_SHIFTING defines for how much spaces will be   */
/* shifted printing after each dbgmsgBEGIN message (see   */
/* below for details)                                     */

#define DBG_MSG_SHIFTING 3

/* ----- DBG_FILENAME_MAX_SIZE ----- */

/* DBG_FILENAME_MAX_SIZE - is a maximal size of name of   */
/* file for debug printing                                */
#define DBG_FILENAME_MAX_SIZE 100

/*------------------------------------------------------------------*/
/*                         types definition                         */
/*------------------------------------------------------------------*/

/* ----- enumertion TDbgMsgType ----- */

/* type of debug message.                                 */
/* type == dbgmsgBEGIN - used, for example, in begin of   */
/* function. Before message, will be printed text         */
/* "-- BEGIN -- ", and all next messages will be shifted  */
/* from left on some spaces (number of spaces is          */
/* DBG_MSG_SHIFTING).                                     */
/* If one of next messages also will be type dbgmsgBEGIN, */
/* then shifting will be increased on DBG_MSG_SHIFTING.   */
/* If one of next messages is type dbgmsgEND, then shif-  */
/* ting will be decreased (see below).                    */
/* type == dbgmsgEND - used, for example, in the end of   */
/* function. Before message will be printed "-- END -- ", */
/* and shifting from left for all next messages will be   */
/* decreased on DBG_MSG_SHIFTING spaces (if it is possib- */
/* le).                                                   */
/* type == dbgmsgNORMAL - used for all normal messages.   */
/* Will be printed message's text only. If early was      */
/* messages of dbgmsgBEGIN type without dbgmsgEND, then   */
/* this message will be shifted from left (see above).    */
typedef enum tag_DbgMsgType
{
    dbgmsgNORMAL = 0,
    dbgmsgBEGIN  = 1,
    dbgmsgEND    = 2

} TDbgMsgType;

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
/* If DBG_Init will not be called, then instead all debug */
/* messages will be outed "Debug printing not initiali-   */
/* zed, please, make call DBG_Init". It will be outed to  */
/* stderr.                                                */

int DBG_Init (char *dbg_flag, int argc, char *argv[]);


/* ----- DBG_Deinit - deinitialization of Debug Print ----- */

/* DBG_Deinit closes opened debug file if it is needed    */

void DBG_Deinit ();


/* ----- DBG_Print - printing the debug messages ----- */

/* Printing the debug message into file.                  */
/* Function has two parameters - message type and message */
/* text. Message type define is it a normal, begin or end */
/* message. Message text - just a text of a message.      */
/* Prototype:                                             */
/* void DBG_Print (TDbgMsgType type, char *msg);          */
/* where                                                  */
/*     type - one of enumertion TDbgMsgType.              */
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

void DBG_Print (TDbgMsgType type, char *msg, ...);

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

void DBG_Suspend ();

/* ----- DBG_Resume - resume (Set ON) the printing of the debug messages ----- */

void DBG_Resume ();

#endif/*__DBG_PRINT_H__*/

