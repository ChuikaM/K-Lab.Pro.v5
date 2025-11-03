#ifndef __DATAFILE_C__
#define __DATAFILE_C__
/********************************************************************/
/* File:       datafile.c                                           */
/* Decription: Library for reading data from simple text files,     */
/*             which contains a set of number-values (integer or    */
/*             floatpoint)                                          */
/********************************************************************/

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "datafile.h"

#define DATAFILE_ERR_TEXT_MAX_SIZE 255
/** default value for max size one token in the line of file */
#define DEFAULT_MAX_ONE_TOKEN_SIZE 100


#ifdef UNIT_TESTING
extern void* _test_malloc(const size_t size, const char* file, const int line);
extern void* _test_calloc(const size_t number_of_elements, const size_t size,
                          const char* file, const int line);
extern void _test_free(void* const ptr, const char* file, const int line);

#define malloc(size) _test_malloc(size, __FILE__, __LINE__)
#define calloc(num, size) _test_calloc(num, size, __FILE__, __LINE__)
#define free(ptr) _test_free(ptr, __FILE__, __LINE__)
#endif /* UNIT_TESTING */

#ifdef UNIT_TESTING
extern int _test_fseek (FILE *stream, long offset, int origin);
#define fseek(stream, offset, origin) _test_fseek (stream, offset, origin)
#endif /* UNIT_TESTING */


/*      ***GVD************************************************      */
/*      *        GLOBAL (INTERFACE) VARS DEFINITION          *      */
/*      ******************************************************      */
TDataFileErrCode dferr =
{
    1,/* MEM_ALLOC         - can't create DataFile structure, because  */
                          /* error of allocation of the memory for it  */
    2,/* MEM_ALLOC_LINE    - can't create DataFile structure, because  */
                          /* error of allocation of the memory for the */
                          /* reading line                              */
    3,/* MEM_ALLOC_VALS    - can't create DataFile structure, because  */
                          /* error of allocation of the memory for the */
                          /* number-values array                       */
    4,/* NOEXIST           - DataFile structure is not exist (pointer  */
                          /* to it is NULL)                            */
    5,/* NOEXIST_LINE      - reading line in the DataFile structure is */
                          /* not exist (pointer to it is NULL)         */
    6,/* NOEXIST_VALS      - number-values array in the DataFile       */
                          /* structure is not exist (pointer to it is  */
                          /* NULL)                                     */
    7,/* CANT_OPEN_FILE    - can't open file with data                 */
    8,/* NO_OPENED_FILE    - there is no opened file with data         */
    9,/* CANT_GO_BOF       - error when attempt to go to the begin of  */
                          /* the file with data                        */
    10,/*RDLINE_IS_VOID    - line, what was readed, is void (has zero  */
                          /* size)                                     */
    11,/*RDLINE_CANT_COPY  - can't allocate memory for work copy of    */
                          /* the readed line                           */
    12,/*WRONG_VAL_IDX     - requested index (in readed line) of the   */
                          /* number-value is wrong                     */
    13,/*WRONG_SYMBOL      - wrong symbol in readed line               */
    14,/*MEM_ALLOC_MSG     - can't make text message of the last error */
                          /* because of error of memory allocation     */
	15,/* MEM_ALLOC_TOKENS - can't create DataFile structure, because  */
                          /* error of allocation of the memory for the */
                          /* tokens-descriptors array                  */
	16,/* NOEXIST_TOKENS   - tokens-descriptors array in the DataFile  */
                          /* structure is not exist (pointer to it is  */
                          /* NULL)                                     */
    0  /*NOERR             - no errors in the last operation           */


};


/*      ***LVD************************************************      */
/*      *     STATIC (GLOBAL IN MODULE) VARS DEFINITION      *      */
/*      ******************************************************      */
static int  globLastErrCode = 0; /* dferr.NOERR; */
static char globLastErrText [(DATAFILE_ERR_TEXT_MAX_SIZE + 1)];

/*      ***LFP************************************************      */
/*      *    STATIC  (GLOBAL IN MODULE) FUNCS PROTOTYPES     *      */
/*      ******************************************************      */
static int locDataFileExist (TDataFile * df);
static int locDataFileClear (TDataFile * df);

static void locSetLastErrCode (TDataFile * df, int argErrCode);
static void locDelLastErrCode (TDataFile * df);
static int  locGetLastErrCode (TDataFile * df);

static void locDataFileMemFree (TDataFile * df);

/*      ***GFI************************************************      */
/*      *      GLOBAL (INTERFACE) FUNCS IMPLEMENTATION       *      */
/*      ******************************************************      */

/*------------------------------------------------------------------*/
/* Function:    DataFile_New                                        */
/* Description: Makes new void DataFile structure                   */
/*------------------------------------------------------------------*/
TDataFile * DataFile_New
(
    int argMaxLineSize,   /* max count of char in one line of file  */
    int argMaxValPerLine  /* max count of number-values in one line */
                          /* of the file                            */
)
{   /*
VAR: */
    TDataFile * df = NULL;
BEGIN:

    /* firstly clear error */
    locDelLastErrCode (df);

    /* allocate memory for structure data */
    df = (TDataFile *) malloc (sizeof(TDataFile));
    if (df == NULL)
    {
        locSetLastErrCode (df, dferr.MEM_ALLOC);
        goto END;
    }

    /* first clear pointers to internal dynamicaly allocated data blocks */
    df->locCurLine             = NULL;
    df->locTmpStringForParcing = NULL;
    df->locCurValArray         = NULL;

    /* save create-parameters in internal data of the DataFile structure */
    df->cfgMaxLineSize   = argMaxLineSize  ;
    df->cfgMaxValPerLine = argMaxValPerLine;
    df->cfgOneTokenSize  = DEFAULT_MAX_ONE_TOKEN_SIZE;

    /* allocate memory for current readed line */
    df->locCurLine = (char *) malloc (sizeof(char) * (df->cfgMaxLineSize+1));
    if (df->locCurLine == NULL)
    {
        locSetLastErrCode (df, dferr.MEM_ALLOC_LINE);
        goto END;
    }

    /* allocate memory for temporary string, used by parce procedure */
    df->locTmpStringForParcing = (char *) malloc (sizeof(char) * (df->cfgMaxLineSize+1));
    if (df->locTmpStringForParcing == NULL)
    {
        locSetLastErrCode (df, dferr.MEM_ALLOC_LINE);
        goto END;
    }

    /* allocate memory for number-values of current readed line */
    df->locCurValArray = (float *) malloc (sizeof(float) * (df->cfgMaxValPerLine));
    if (df->locCurValArray == NULL)
    {
        locSetLastErrCode (df, dferr.MEM_ALLOC_VALS);
        goto END;
    }

    /* allocate memory for token descriptors of current readed line */
    df->locTokens = (TDataFile_Token *) malloc (sizeof(TDataFile_Token) * (df->cfgMaxValPerLine));
    if (df->locTokens == NULL)
    {
        locSetLastErrCode (df, dferr.MEM_ALLOC_TOKENS);
        goto END;
    }

    /* reset flag "do not treat invalid characters as errors" */
    df->cfgWrongCharTolerance = 0;

    /* fill the structure identificator */
    strcpy (df->ID, "DataFile");

    /* clear data of the structure (initialization by default) */
    locDataFileClear (df);

END:
    /* destroy DataFile structure if there is an error when create */
    if (locGetLastErrCode (df) != 0) {locDataFileMemFree (df); df = NULL;}

    return df;
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_Destroy                                    */
/* Description: Correctly destroy DataFile structure                */
/*------------------------------------------------------------------*/
void DataFile_Destroy (TDataFile * pDataFile)
{   /*
VAR: */
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) goto END;

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* close the file with data */
    DataFile_FileClose (pDataFile);

    /* clear the structure identificator and free all dynamicaly */
    /* allocated memory, related to DataFile structure           */
    locDataFileMemFree (pDataFile);
END:
    return;
}


/*------------------------------------------------------------------*/
/* Function:    DataFile_FileOpen                                   */
/* Description: Open file with data and go to begin of them         */
/*              Returns error code if error, or 0 if all is right   */
/*              Index of the current readed line will be set to 0   */
/*------------------------------------------------------------------*/
int DataFile_FileOpen (TDataFile * pDataFile, char * FileName)
{   /*
VAR: */
    int ErrCode = dferr.NOERR;
    int i;
//BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* close other file if it already was opened */
    DataFile_FileClose (pDataFile);

    /* first clear internal data */
    pDataFile->locPFile = NULL;
    for (i=0; i<255; i++) pDataFile->locFileName [i] = '\0';
    pDataFile->locLastReadedSymbol = '\0';
    pDataFile->locCurLineIdx  = 0;
    pDataFile->locReqValIdx   = 0;
    pDataFile->locReqTokenIdx = 0;

    /* save name of the file */
    strncpy (pDataFile->locFileName, FileName, 254);

    /* open the file */
    pDataFile->locPFile = (FILE *) fopen (FileName, "rb");
    if (pDataFile->locPFile == NULL)
    {
        ErrCode = dferr.CANT_OPEN_FILE;
        goto END;
    }
END:
    locSetLastErrCode (pDataFile, ErrCode);
    return ErrCode;
}


/*------------------------------------------------------------------*/
/* Function:    DataFile_FileClose                                  */
/* Description: Close currently opened file with data               */
/*              Index of the current readed line will be set to 0   */
/*------------------------------------------------------------------*/
void DataFile_FileClose (TDataFile * pDataFile)
{   /*
VAR: */
    int i = 0;
//BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) goto END;

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* close file by pointer (if it isn't NULL) */
    if (pDataFile->locPFile != NULL)
    {
        fclose (pDataFile->locPFile);
        pDataFile->locPFile = NULL;
    }

    /* name of file with data */
    for (i=0; i<255; i++) pDataFile->locFileName [i] = '\0';

    /* clear internal data, related to opened file */
    pDataFile->locLastReadedSymbol = '\0';
    pDataFile->locCurLineIdx  = 0;
    pDataFile->locReqValIdx   = 0;
    pDataFile->locReqTokenIdx = 0;
END:
    return;
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_ReadNextNoVoidLine                         */
/* Description: Read next non void line from current position in    */
/*              file to the string in DataFile structure            */
/*              Returns pointer to current readed line, or NULL if  */
/*              there are no non-void lines                         */
/*              If error (i.e. if file isn't opened) then returns   */
/*              NULL and the error code will be set (see descrip-   */
/*              tion for function DataFile_LastErrCode)             */
/*------------------------------------------------------------------*/
char * DataFile_ReadNextNoVoidLine (TDataFile * pDataFile)
{   /*
VAR: */
    int ErrCode = dferr.NOERR;
    int i = 0, j = 0;
    int State = 0;
    int ExitFlag = 0;
    int  ic = 0;
    char c = '\0';
    char c_prev = '\0';
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* check what file with data is opened */
    if (pDataFile->locPFile == NULL) {ErrCode = dferr.NO_OPENED_FILE; goto END;}

    /* check for unexisting place for current readed line */
    if (pDataFile->locCurLine == NULL) {ErrCode = dferr.NOEXIST_LINE; goto END;}

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* first clear current readed line */
    if (pDataFile->cfgMaxLineSize > 0)
    {
        for (i=0; i<=pDataFile->cfgMaxLineSize; i++) pDataFile->locCurLine [i] = '\0';
    }

    /* first clear array of number-values of the current  */
    /* line (array fills after parcing of the line)       */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }
    /* clear index of the requested value */
    pDataFile->locReqValIdx  = 0;

    /* first clear array of tokens-descriptors of the current  */
    /* line (array fills after parcing of the line)            */
    if (pDataFile->cfgMaxValPerLine > 0)
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) 
		{
		    pDataFile->locTokens[i].BeginIdx = -1;
		    pDataFile->locTokens[i].EndIdx   = -1;
		    pDataFile->locTokens[i].Length   =  0;

		    pDataFile->locTokens[i].pBegin = (char *) NULL;
		    pDataFile->locTokens[i].pEnd   = (char *) NULL;
	    }
    }
    /* clear index of the requested token */
    pDataFile->locReqTokenIdx  = 0;

    /* initial clear cycle data */
    j = 0;
    State = 1;
    ExitFlag = 0;
    ic = 0;
    c = '\0';

    /* cycle of reading the symbols of the one line from file */
    while (!ExitFlag)
    {
        /* end of cycle if that's the EOF */
        if (feof (pDataFile->locPFile)) {ExitFlag = 1; continue; }

        /* reading next symbol */
        ic = fgetc (pDataFile->locPFile);
        c = (char)ic;

        /* remember previous readed symbol and save current readed symbol for use in next cycle */
        c_prev = pDataFile->locLastReadedSymbol;
        pDataFile->locLastReadedSymbol = c;

        /* State-machine - processing the current readed symbol */

        if (State == 1) /* state 1: read symbols to first non void and no \r or \n */
        {
            /* if current symbol is CR or LF (\n or \r) */
            if ((c == '\n') || (c == '\r'))
            {
                State = 1;                                       /* stay in the state 1 */

                if ( (pDataFile->cfgCountCRLFOnce)          &&    /* if CR/LF or LF/CR and it's one new line */
                     ( ((c == '\n') && (c_prev == '\r')) ||
                       ((c == '\r') && (c_prev == '\n'))  )  )
                {
                    ;                                            /* then nothing */
                    pDataFile->locLastReadedSymbol = '\0';       /* reset the previous readed symbol */
                }
                else
                {
                    pDataFile->locCurLineIdx ++ ;                /* else increment index of line */
                }
            }
            /* else, if current symbol is void */
            else if (strchr (pDataFile->cfgCharOfVoid, ic) != NULL)
            {
                State = 1;                                       /* stay in the state 1 */
            }
            /* else it's non void symbol, so we save it and go to the state 2 */
            else
            {
                State = 2;                                       /* go to the state 2 */

                pDataFile->locCurLine [j] = c;                   /* save symbol to the string */
                j ++ ;
            }
        }

        else if (State == 2) /* state 2: read symbols and save it in the string while not end of line */
        {
            /* if current symbol is CR or LF (\n or \r) */
            if ((c == '\n') || (c == '\r'))
            {
                ExitFlag = 1;                                    /* line is readed - end of cycle */
                pDataFile->locCurLineIdx ++ ;                    /* `increment index of line */
            }
            /* else, if no end of line then read and save */
            else
            {
                if (j < pDataFile->cfgMaxLineSize)
                {
                    pDataFile->locCurLine [j] = c;               /* save symbol to the string */
                    j ++ ;
                }
            }
        }
        else /* unexpected state: exit from cycle */
        {
            ExitFlag = 1;
        }

    }
    /* terminate string with readed line data */
    pDataFile->locCurLine [j] = '\0';
END:
    locSetLastErrCode (pDataFile, ErrCode);

    if      (ErrCode != dferr.NOERR) return (char *)NULL;
    else if (j == 0)                 return (char *)NULL;
    else                             return pDataFile->locCurLine;
}


/*------------------------------------------------------------------*/
/* Function:    DataFile_ParceReadedLine                            */
/* Description: Parces last readed (non void) line - get from line  */
/*              number-values and store to the float array in       */
/*              DataFile structure                                  */
/*              Returns count of detected number-values of this     */
/*              line, or 0 if there are no number-values  or if     */
/*              there is an error                                   */
/*------------------------------------------------------------------*/
int DataFile_ParceReadedLine (TDataFile * pDataFile)
{   /*
VAR: */
    int ErrCode = 0;
    int ValuesCount = 0;
    int i, j, k;
    char c = '\0';
    int SymbolType = 0;
    char *CommentBegin = NULL;
    int TmpStringLength = 0;
    char OneValueSubstring [DEFAULT_MAX_ONE_TOKEN_SIZE]; /* !!!ATT!!! todo - change to pDataFile->cfgOneTokenSize */
    int State = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* check for unexisting place for current readed line */
    if (pDataFile->locCurLine == NULL) {ErrCode = dferr.NOEXIST_LINE; goto END;}

    /* check for unexisting place for array of number-values */
    if (pDataFile->locCurValArray == NULL) {ErrCode = dferr.NOEXIST_VALS; goto END;}

    /* check for unexisting place for array of number-values */
    if (pDataFile->locTokens == NULL) {ErrCode = dferr.NOEXIST_TOKENS; goto END;}

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* first clear array of number-values of the current  */
    /* line (array fills after parcing of the line)       */
    if (pDataFile->cfgMaxValPerLine > 0)
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }
    /* clear index of the requested value */
    pDataFile->locReqValIdx  = 0;

    /* first clear array of tokens-descriptors of the current  */
    /* line (array fills after parcing of the line)            */
    if (pDataFile->cfgMaxValPerLine > 0)
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) 
		{
		    pDataFile->locTokens[i].BeginIdx = -1;
		    pDataFile->locTokens[i].EndIdx   = -1;
		    pDataFile->locTokens[i].Length   =  0;

		    pDataFile->locTokens[i].pBegin = (char *) NULL;
		    pDataFile->locTokens[i].pEnd   = (char *) NULL;
	    }
    }
    /* clear index of the requested token */
    pDataFile->locReqTokenIdx  = 0;

    /* check for non-zero size of readed line */
    if (strlen (pDataFile->locCurLine) <= 0)  {ErrCode = dferr.RDLINE_IS_VOID; goto END;}

    /* copy readed line to temporary line */
    if (pDataFile->locTmpStringForParcing == NULL) {ErrCode = dferr.RDLINE_CANT_COPY; goto END;}
    strncpy (pDataFile->locTmpStringForParcing, pDataFile->locCurLine, pDataFile->cfgMaxLineSize);

    /* find and cut comment part of the line */
    if      (pDataFile->cfgComment == NULL      );                          /* if comment string is void, then nothing */
    else if (strlen (pDataFile->cfgComment) <= 0);                          /* if comment string is void, then nothing */
    else                                                                    /* else */
    {
        CommentBegin = strstr (pDataFile->locTmpStringForParcing, pDataFile->cfgComment); /*     find sign of comment in the line */
        if (CommentBegin != NULL) *CommentBegin = '\0';                     /*     cut the line at the comment's begin */
        TmpStringLength = strlen (pDataFile->locTmpStringForParcing);
        if (TmpStringLength <= 0) {ValuesCount = 0; goto END;}              /*     if after cutting of comment part, line */
                                                                            /*     size is 0, then there is no to parce   */
    }

    /* if decimalpoint symbols are not '.', then replace all of it by '.' */
    if (pDataFile->cfgDecimalPoint != '.')
    {
        for (i=0; i<TmpStringLength; i++)
        {
            if (pDataFile->locTmpStringForParcing [i] == pDataFile->cfgDecimalPoint)
            {
                pDataFile->locTmpStringForParcing [i] = '.';
            }
        }
    }

    /* initial clear cycle data */
/*  for (j=0; j<100; j++) OneValueSubstring [j] = '\0'; */
    for (j=0; j<DEFAULT_MAX_ONE_TOKEN_SIZE; j++) OneValueSubstring [j] = '\0'; /* !!!ATT!!! todo - change to pDataFile->cfgOneTokenSize */
    i = 0; /* counter by symbols in the string TmpStringForParcing */
    j = 0; /* counter by symbols in the current value-substring */
    k = 0; /* counter of number-values and other tokens */
    ValuesCount = 0;
    c = '\0';
    State = 0;

    /* cycle of parcing the string */
    for (i=0; i<=TmpStringLength; i++)
    {
        int break_flag = 0;
        enum
		{
		    symbtypeEOL    =  0, /* 0-terminator - end of string */
		    symbtypeVOID   =  2, /* void symbol */
		    symbtypeDELIM  = 20, /* delimiter symbol */
		    symbtypeNUMB   =  1, /* symbol of number */
		    symbtypeDATA   = 10, /* other correct symbol */
		    symbtypeWRONG  =  3, /* incorrect symbol */

		    symbtypeStub   = -1  /* just the stub for better enum formatting */
		}
        /* SymbolTypes */;


        /* if maximal count of number-values in one line is already parced */
        if (k > pDataFile->cfgMaxValPerLine)
        {
            break;
        }

        c = pDataFile->locTmpStringForParcing [i];
        if      (c == '\0'                                           ) SymbolType = symbtypeEOL  ; /* 0-terminator - end of string */
        else if (strchr (pDataFile->cfgCharOfDelim, ((int)c)) != NULL) SymbolType = symbtypeDELIM; /* delimiter symbol */
        else if (strchr (pDataFile->cfgCharOfVoid , ((int)c)) != NULL) SymbolType = symbtypeVOID ; /* void symbol */
        else if (strchr (pDataFile->cfgCharOfNumb , ((int)c)) != NULL) SymbolType = symbtypeNUMB ; /* symbol of number */
        else if (strchr (pDataFile->cfgCharOfOther, ((int)c)) != NULL) SymbolType = symbtypeDATA ; /* other correct symbol */
        else if (pDataFile->cfgWrongCharTolerance                    ) SymbolType = symbtypeDATA ; /* other correct symbol (if there is tolerance mode on) */
        else                                                           SymbolType = symbtypeWRONG; /* incorrect symbol */

        /* State-machine - processing the current readed symbol */

        if (State == 0) /* state 0: wait for begin of new token */
		{
            if      (SymbolType == symbtypeEOL  ) break;         /* if it is an end of string, then finish the parcing */
			else if (SymbolType == symbtypeVOID ) ;              /* if it is a void (ignored) symbol, then nothing to do */
			else if (SymbolType == symbtypeDELIM)                /* if it is a delimiter, then there are one void token */
            {
                pDataFile->locTokens[k].BeginIdx = i;            /*     begin of void token will be position of the delimiter */
                pDataFile->locTokens[k].pBegin   = &(pDataFile->locCurLine [i]);
                pDataFile->locTokens[k].EndIdx   = i;            /*     end of void token is the same as its begin */
                pDataFile->locTokens[k].pEnd     = &(pDataFile->locCurLine [i]);
                pDataFile->locTokens[k].Length   = 0;            /*     it is a void token, so its size = 0 */
                k ++ ;                                           /*     increase counter of tokens */
            }
			else if (SymbolType == symbtypeWRONG)                /* else if current symbol is wrong, then */
			{                                                    /*     break the parcing with error and clear readed data */
                ValuesCount = 0;
                ErrCode = dferr.WRONG_SYMBOL;
			    break;
			}
            else  /* SymbType == symbtypeDATA || symbtypeNUMB */ /* if it is a begin of new token, so if it is a some data (number and other), then */
			{
                pDataFile->locTokens[k].BeginIdx = i;            /*     save begin of new token */
                pDataFile->locTokens[k].pBegin   = &(pDataFile->locCurLine [i]);
                pDataFile->locTokens[k].EndIdx   = i;            /*     save current symbol as end of new token */
                pDataFile->locTokens[k].pEnd     = &(pDataFile->locCurLine [i]);
                pDataFile->locTokens[k].Length   = 1;            /*     new token has one character at least */

                if  (SymbolType == symbtypeNUMB )                /*     if new token is a numb, then */
				{
				    OneValueSubstring [j] = c;                   /*         store symbol in substring for number parcing */
				}
                else /* SymbType == symbtypeDATA  */             /*     else, if new token is not a number, then */
				{
                    OneValueSubstring [j] = '\0';                /*         store symbol '\0' in substring for number parcing */
				}
                j ++ ;

                State = 1;                                       /*     go to the state 1 - reading of the token */
			}
		}
        else if (State == 1) /* state 1: reading of the token */
		{
            if (    (SymbolType == symbtypeEOL  ) ||             /* if it is an end of string        or   */
			        (SymbolType == symbtypeVOID ) ||             /* if it is a void (ignored) symbol or   */
			        (SymbolType == symbtypeDELIM)  )             /* if it is a delimiter           , then */
					                                             /*     data of current token is finished */
            {
                char   *endptr;                                  /*     getting number value of the token (if it is a number) */
                double cur_val;
                OneValueSubstring [j] = '\0';                    /*     terminate the substring before parcing */
                cur_val = strtod (OneValueSubstring, &endptr);   /*     parcing the substring (getting the number-value) */
                pDataFile->locCurValArray [k] = (float) cur_val; /*     save parced number-value */
                ValuesCount ++ ;
                                                                 /*     preparing to reading next tokens */
/*              for (j=0; j<100; j++) OneValueSubstring [j] = '\0'; */
                for (j=0; j<DEFAULT_MAX_ONE_TOKEN_SIZE; j++) OneValueSubstring [j] = '\0'; /* !!!ATT!!! todo - change to pDataFile->cfgOneTokenSize */
                j = 0;
                k ++ ;

                if (SymbolType == symbtypeEOL  ) break;          /*     if it is an end of string, then finish the parcing */
                if (SymbolType == symbtypeDELIM) State = 0;      /*     if it is a delimiter, then token is clearly finished, so */
                                                                 /*         go to the state 0 - wait for begin of new token */
                else                             State = 2;      /*     else go to the state 2 - finishing of the reading of the token */
			}
			else if (SymbolType == symbtypeWRONG)                /* else if current symbol is wrong, then */
			{                                                    /*     break the parcing with error and clear readed data */
                ValuesCount = 0;
                ErrCode = dferr.WRONG_SYMBOL;
			    break;
			}
            else  /* SymbType == symbtypeDATA || symbtypeNUMB */ /* else if current symbol is symbol of number or some correct text data (number and other), then */
			{
                pDataFile->locTokens[k].EndIdx   = i;            /* save current symbol as end of new token */
                pDataFile->locTokens[k].pEnd     = &(pDataFile->locCurLine [i]);
                pDataFile->locTokens[k].Length ++   ;            /* increase token length */
                if  (SymbolType == symbtypeNUMB )                /*     if new token is a numb, then */
				{
				    OneValueSubstring [j] = c;                   /*         store symbol in substring for number parcing */
				}
                else /* SymbType == symbtypeDATA  */             /*     else, if new token is not a number, then */
				{
                    OneValueSubstring [j] = '\0';                /*         store symbol '\0' in substring for number parcing */
				}
                j ++ ;

                State = 1;                                       /* stay in current state */
            }
		}
		else if (State == 2) /* state 2: finishing of the reading of the token */
		{
            if      (SymbolType == symbtypeEOL  ) break;         /* if it is an end of string, then finish the parcing */
			else if (SymbolType == symbtypeVOID ) ;              /* if it is a void (ignored) symbol, then nothing to do */
			else if (SymbolType == symbtypeDELIM)                /* if it is a delimiter, then previous token is clearly finished */
            {
                State = 0;                                       /*     go to the state 0 - wait for begin of new token */
            }
			else if (SymbolType == symbtypeWRONG)                /* else if current symbol is wrong, then */
			{                                                    /*     break the parcing with error and clear readed data */
                ValuesCount = 0;
                ErrCode = dferr.WRONG_SYMBOL;
			    break;
			}
            else  /* SymbType == symbtypeDATA || symbtypeNUMB */ /* if it is a begin of new token, so if it is a some data (number and other), then */
			{
                pDataFile->locTokens[k].BeginIdx = i;            /*     save begin of new token */
                pDataFile->locTokens[k].pBegin   = &(pDataFile->locCurLine [i]);
                pDataFile->locTokens[k].EndIdx   = i;            /*     save current symbol as end of new token */
                pDataFile->locTokens[k].pEnd     = &(pDataFile->locCurLine [i]);
                pDataFile->locTokens[k].Length   = 1;            /*     new token has one character at least */

                if  (SymbolType == symbtypeNUMB )                /*     if new token is a numb, then */
				{
				    OneValueSubstring [j] = c;                   /*         store symbol in substring for number parcing */
				}
                else /* SymbType == symbtypeDATA  */             /*     else, if new token is not a number, then */
				{
                    OneValueSubstring [j] = '\0';                /*         store symbol '\0' in substring for number parcing */
				}
                j ++ ;

                State = 1;                                       /*     go to the state 1 - reading of the token */
			}
		}
        else /* unexpected state: exit from cycle */
        {
            break;
        }

        if (break_flag) break;
    }
    /* end cycle of parcing the string */

END:
    locSetLastErrCode (pDataFile, ErrCode);

    return ValuesCount;
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_GetNumberValue                             */
/* Description: Get one number-value from last readed and parced    */
/*              line by index                                       */
/*              argIdx - index from 1 to count of detected number-  */
/*                       values in parced line (see description for */
/*                       function DataFile_ParceReadedLine)         */
/*              argPVal - pointer to variable for getting the value */
/*              Returns error code if error, or 0 if all is right   */
/*------------------------------------------------------------------*/
int DataFile_GetNumberValue (TDataFile * pDataFile, int argIdx, float *argPVal)
{   /*
VAR: */
    int ErrCode = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* check for unexisting place for array of number-values */
    if (pDataFile->locCurValArray == NULL) {ErrCode = dferr.NOEXIST_VALS; goto END;}

    /* Current (last) index of the requested */
    /* number-value in the readed line       */
    pDataFile->locReqValIdx = argIdx;

    /* check for correct index */
    if ((argIdx <= 0) || (argIdx > pDataFile->cfgMaxValPerLine))
    {
        ErrCode = dferr.WRONG_VAL_IDX;
        goto END;
    }

    /* get data */
    *argPVal = pDataFile->locCurValArray [argIdx-1];
END:
    locSetLastErrCode (pDataFile, ErrCode);

    return ErrCode;
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_GetToken                                   */
/* Description: Get one number-value from last readed and parced    */
/*              line by index                                       */
/*              argIdx - index from 1 to count of detected token    */
/*                       in parced line (see description for        */
/*                       function DataFile_ParceReadedLine)         */
/*              argPVal - pointer to variable for getting the token */
/*              Returns error code if error, or 0 if all is right   */
/*------------------------------------------------------------------*/
int DataFile_GetToken (TDataFile * pDataFile, int argIdx, char *argPVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* check for unexisting place for array of number-values */
    if (pDataFile->locCurValArray == NULL) {ErrCode = dferr.NOEXIST_VALS; goto END;}

    /* Current (last) index of the requested */
    /* number-value in the readed line       */
    pDataFile->locReqValIdx = argIdx;

    /* check for correct index */
    if ((argIdx <= 0) || (argIdx > pDataFile->cfgMaxValPerLine))
    {
        ErrCode = dferr.WRONG_VAL_IDX;
        goto END;
    }

    /* get data */
    for (i=0; i<pDataFile->locTokens[argIdx-1].Length; i++)
	{
	    *(argPVal + i) = pDataFile->locCurLine [pDataFile->locTokens[argIdx-1].BeginIdx + i];
	}
	*(argPVal + pDataFile->locTokens[argIdx-1].Length) = '\0';
END:
    locSetLastErrCode (pDataFile, ErrCode);

    return ErrCode;
}
/*------------------------------------------------------------------*/
/* Function:    DataFile_GetDataFromLine                            */
/* Description: Parces last readed (non void) line - get from line  */
/*              number-variables and store to the float array in    */
/*              DataFile structure                                  */
/*              Returns pointer to the array of number-values, or   */
/*              NULL if error                                       */
/*------------------------------------------------------------------*/
/*float * DataFile_GetDataFromLine (TDataFile * pDataFile); */

/*------------------------------------------------------------------*/
/* Function:    DataFile_IsEOF                                      */
/* Description: Check - is the end of file reached                  */
/*              if the current position of opened file is the end   */
/*              of file (EOF), then returns 1, else returns 0       */
/*              If error (i.e. if file isn't opened) then returns 1 */
/*              and the error code will be set (see description for */
/*              function DataFile_LastErrCode)                      */
/*------------------------------------------------------------------*/
int DataFile_IsEOF (TDataFile * pDataFile)
{   /*
VAR: */
    int ErrCode = 0;
    int Result = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* check what file with data is opened */
    if (pDataFile->locPFile == NULL) {ErrCode = dferr.NO_OPENED_FILE; goto END;}

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* check for end of file */
    if (feof (pDataFile->locPFile)) Result = 1;
    else                            Result = 0;
END:
    locSetLastErrCode (pDataFile, ErrCode);

    if (ErrCode != dferr.NOERR) Result = 1;
    return Result;
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_GoBOF                                      */
/* Description: Set the current position in opened file to begin of */
/*              file (BOF)                                          */
/*              Returns error code if error (i.e. if file isn't     */
/*              opened), or 0 if all is right                       */
/*              Index of the current readed line will be set to 0   */
/*------------------------------------------------------------------*/
int DataFile_GoBOF (TDataFile * pDataFile)
{   /*
VAR: */
    int ErrCode = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* check what file with data is opened */
    if (pDataFile->locPFile == NULL) {ErrCode = dferr.NO_OPENED_FILE; goto END;}

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* go to the top of file */
    if (fseek (pDataFile->locPFile, 0, SEEK_SET) != 0)
    {
        ErrCode = dferr.CANT_GO_BOF;
        goto END;
    }

    /* clear internal data, related to opened file */
    pDataFile->locLastReadedSymbol = '\0';
    pDataFile->locCurLineIdx = 0;
    pDataFile->locReqValIdx  = 0;
END:
    locSetLastErrCode (pDataFile, ErrCode);

    return ErrCode;
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_LastErrCode                                */
/* Description: Returns error code of last operation if there was   */
/*              an error, or 0 if all is right                      */
/*              Returns error, which is related to DataFile,        */
/*              pointed by pDataFile. If pDataFile is NULL, then    */
/*              return error of create DataFile                     */
/*------------------------------------------------------------------*/
int DataFile_LastErrCode (TDataFile * pDataFile)
{   /*
VAR: */
BEGIN:
    goto END;
END:
    return locGetLastErrCode (pDataFile);
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_LastErrText                                */
/* Description: Returns text message of error code of last          */
/*              operation (see description for DataFile_LastErrCode */
/*              function)                                           */
/*------------------------------------------------------------------*/
char * DataFile_LastErrText (TDataFile * pDataFile)
{   /*
VAR: */
    int ErrCode = dferr.NOERR;
    int TmpLastErr = dferr.NOERR;
    char TmpString [DATAFILE_ERR_TEXT_MAX_SIZE+1];
BEGIN:

    /* make text message of the error code */
    TmpLastErr = locGetLastErrCode (pDataFile);
    if (TmpLastErr == dferr.MEM_ALLOC)
    {
        strncpy (globLastErrText, "can't create DataFile structure, because "
                                  "error of allocation of the memory for it"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.MEM_ALLOC_LINE)
    {
        sprintf (TmpString, "can't create DataFile structure, because "
                            "error of allocation of the memory for the "
                            "reading line: setting for maximal size of line is %d"
                          , pDataFile->cfgMaxLineSize);
        strncpy (globLastErrText, TmpString, DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.MEM_ALLOC_VALS)
    {
        sprintf (TmpString, "can't create DataFile structure, because "
                                  "error of allocation of the memory for the "
                                  "number-values array: setting for maximal count of the values is %d"
                          , pDataFile->cfgMaxValPerLine);
        strncpy (globLastErrText, TmpString, DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.NOEXIST)
    {
        strncpy (globLastErrText, "DataFile structure is not exist (i.e., pointer "
                                  "to it is NULL)"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.NOEXIST_LINE)
    {
        strncpy (globLastErrText, "reading line in the DataFile structure is "
                                  "not exist (pointer to it is NULL)"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.NOEXIST_VALS)
    {
        strncpy (globLastErrText, "number-values array in the DataFile "
                                  "structure is not exist (pointer to it is "
                                  "NULL)"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.CANT_OPEN_FILE)
    {
        sprintf (TmpString, "can't open file with data: "
                            "filename is \"%s\""
                          , pDataFile->locFileName);
        strncpy (globLastErrText, TmpString, DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.NO_OPENED_FILE)
    {
        strncpy (globLastErrText, "there is no opened file with data"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.CANT_GO_BOF)
    {
        strncpy (globLastErrText, "error when attempt to go to the begin of "
                                  "the file with data"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.RDLINE_IS_VOID)
    {
        sprintf (TmpString, "line, what was readed, is void (has zero "
                            "size): line no is %d"
                          , pDataFile->locCurLineIdx);
        strncpy (globLastErrText, TmpString, DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.RDLINE_CANT_COPY)
    {
        strncpy (globLastErrText, " can't allocate memory for work copy of "
                                  "the readed line"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.WRONG_VAL_IDX)
    {
        sprintf (TmpString, "requested index (in readed line) of the "
                            "number-value is wrong: requested idx is %d, max idx is %d"
                          , pDataFile->locReqValIdx, pDataFile->cfgMaxValPerLine);
        strncpy (globLastErrText, TmpString, DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.WRONG_SYMBOL)
    {
        sprintf (TmpString, "wrong symbol in readed line: "
                            "line No is %d, line text is \"%s\"",
                            pDataFile->locCurLineIdx, pDataFile->locCurLine);
        strncpy (globLastErrText, TmpString, DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.MEM_ALLOC_MSG)
    {
        strncpy (globLastErrText, "can't make text message of the last error "
                                  "because of error of memory allocation"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.MEM_ALLOC_TOKENS)
    {
        sprintf (TmpString, "can't create DataFile structure, because "
                                  "error of allocation of the memory for the "
                                  "tokens-descriptors array: setting for maximal count of the values is %d"
                          , pDataFile->cfgMaxValPerLine);
        strncpy (globLastErrText, TmpString, DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.NOEXIST_TOKENS)
    {
        strncpy (globLastErrText, "tokens-descriptors array in the DataFile "
                                  "structure is not exist (pointer to it is "
                                  "NULL)"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }
    else if (TmpLastErr == dferr.NOERR)
    {
        strncpy (globLastErrText, "no errors in the last operation"
                                , DATAFILE_ERR_TEXT_MAX_SIZE);
    }

    goto END;
END:
    locSetLastErrCode (pDataFile, ErrCode);

    return globLastErrText;
}

/*------------------------------------------------------------------*/
/* Function:    DataFile_ErrTextMaxSize                             */
/* Description: Returns the maximal possibe length of the text      */
/*              message of error code of last operation (see        */
/*              description for DataFile_LastErrCode function)      */
/*              Result is the size without 0-terminator             */
/*------------------------------------------------------------------*/
int DataFile_ErrTextMaxSize (TDataFile * pDataFile)
{
    (void) pDataFile; /* for escape UNUSED warnings */
    return DATAFILE_ERR_TEXT_MAX_SIZE;
}

/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* Functions:   DataFile_SetXXX and DataFile_ShowXXX                */
/* Description:                                                     */
/*              DataFile_SetXXX -                                   */
/*              Functions for setting values to different config    */
/*              parameters                                          */
/*              All these functions returns error code if error     */
/*              (i.e. if value is incorrect), or 0 if all is right  */
/*              Normal using offf these functions is call after     */
/*              creating DataFile structure and before opening the  */
/*              file with data                                      */
/*                                                                  */
/*              DataFile_ShowXXX -                                  */
/*              Functions for showing current values of the config  */
/*              parameters                                          */
/*              All these functions returns current values of the   */
/*              one config parameter                                */
/*------------------------------------------------------------------*/

/* Setting the max count of char in one line of file */
/* Function call leads to the following:             */
/* - data of the current readed line will be cleared */
/* - parced number-values of the current readed line */
/*   also will be cleared                            */
/* - index of the current readed line will be set    */
/*   to 0                                            */
int DataFile_SetMaxLineSize (TDataFile * pDataFile, int argVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear errors */
    locDelLastErrCode (pDataFile);

    /* free memory for number-values of current readed line */
/*  if (pDataFile->locCurValArray != NULL) {free (pDataFile->locCurValArray); pDataFile->locCurValArray = NULL;} */

    /* free memory for temporary string, used by parce procedure */
    if (pDataFile->locTmpStringForParcing != NULL) {free (pDataFile->locTmpStringForParcing); pDataFile->locTmpStringForParcing = NULL;}

    /* free memory for current readed line */
    if (pDataFile->locCurLine != NULL) {free (pDataFile->locCurLine); pDataFile->locCurLine = NULL;}

    /* save create-parameters in internal data of the DataFile structure */
    pDataFile->cfgMaxLineSize = argVal;
/*  df->cfgMaxValPerLine = argMaxValPerLine; */

    /* allocate memory for current readed line */
    pDataFile->locCurLine = (char *) malloc (sizeof(char) * (pDataFile->cfgMaxLineSize+1));
    if (pDataFile->locCurLine == NULL)
    {
        locSetLastErrCode (pDataFile, dferr.MEM_ALLOC_LINE);
        goto END;
    }

    /* allocate memory for temporary string, used by parce procedure */
    pDataFile->locTmpStringForParcing = (char *) malloc (sizeof(char) * (pDataFile->cfgMaxLineSize+1));
    if (pDataFile->locTmpStringForParcing == NULL)
    {
        locSetLastErrCode (pDataFile, dferr.MEM_ALLOC_LINE);
        goto END;
    }

    /* current readed line */
    if ((pDataFile->locCurLine != NULL) && (pDataFile->cfgMaxLineSize > 0))
    {
        for (i=0; i<=pDataFile->cfgMaxLineSize; i++) pDataFile->locCurLine [i] = '\0';
    }
    /* temporary string, used by parce procedure */
    if ((pDataFile->locTmpStringForParcing != NULL) && (pDataFile->cfgMaxLineSize > 0))
    {
        for (i=0; i<=pDataFile->cfgMaxLineSize; i++) pDataFile->locTmpStringForParcing [i] = '\0';
    }

    /* array of number-values of the current  */
    /* line (array fills after parcing of the */
    /* line)                                  */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }

    /* check what file with data is opened */
    if (pDataFile->locPFile == NULL)
    {
        /* clear internal data, related to opened file */
        pDataFile->locLastReadedSymbol = '\0';
        pDataFile->locCurLineIdx = 0;
        pDataFile->locReqValIdx  = 0;
    }
    else
    {
        ErrCode = DataFile_GoBOF (pDataFile);
        if (ErrCode != dferr.NOERR) goto END;
    }

    /* clear errors */
    locDelLastErrCode (pDataFile);
END:
    locSetLastErrCode (pDataFile, ErrCode);

    return ErrCode;
}
/* Show current value of this configuration prameter */
int DataFile_ShowMaxLineSize (TDataFile * pDataFile)
{
    return pDataFile->cfgMaxLineSize;
}

/* Setting the max count of number-values in one     */
/* line of the file                                  */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
/* - index of the current readed line will be set    */
/*   to 0                                            */
int DataFile_SetMaxValPerLine (TDataFile * pDataFile, int argVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    (void) argVal; /* for escape UNUSED warnings */

    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear parced number-values */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }

    /* clear internal data, related to reading lines from file */
/*  pDataFile->locLastReadedSymbol = '\0'; */

    /* clear index of the current readed line */
    pDataFile->locCurLineIdx = 0;

    /* clear internal data, related to the number-values array */
    pDataFile->locReqValIdx  = 0;
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
int DataFile_ShowMaxValPerLine (TDataFile * pDataFile)
{
    return pDataFile->cfgMaxValPerLine;
}

/* Setting the symbol of decimal point, used in file */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetDecimalPoint (TDataFile * pDataFile, char argVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* setting symbol of decimal point */
    pDataFile->cfgDecimalPoint = argVal;

    /* clear parced number-values */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }

    /* clear internal data, related to reading lines from file */
/*  pDataFile->locLastReadedSymbol = '\0'; */

    /* clear index of the current readed line */
/*  pDataFile->locCurLineIdx = 0; */

    /* clear internal data, related to the number-values array */
/*  pDataFile->locReqValIdx  = 0; */
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
char DataFile_ShowDecimalPoint (TDataFile * pDataFile)
{
    return pDataFile->cfgDecimalPoint;
}

/* Setting the c-string, which contains all the      */
/* characters of which the number may consist (it's  */
/* a digits, '-', '+' etc)                           */
/* Argument argVal must be c-string with 19 symbols  */
/* maximum and null-terminator (char argVal[20])     */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetCharOfNumb (TDataFile * pDataFile, char *argVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear parced number-values */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }

    /* clear internal data, related to reading lines from file */
/*  pDataFile->locLastReadedSymbol = '\0'; */

    /* clear index of the current readed line */
/*  pDataFile->locCurLineIdx = 0; */

    /* clear internal data, related to the number-values array */
/*  pDataFile->locReqValIdx  = 0; */
    strncpy (pDataFile->cfgCharOfNumb, argVal, 20);
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfNumb (TDataFile * pDataFile)
{
    return pDataFile->cfgCharOfNumb;
}

/* Setting the c-string, which contains all the      */
/* characters, which are the delimiters              */
/* Argument argVal must be c-string with 19 symbols  */
/* maximum and null-terminator (char argVal[20])     */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetCharOfDelim (TDataFile * pDataFile, char *argVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear parced number-values */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }

    /* clear internal data, related to reading lines from file */
/*  pDataFile->locLastReadedSymbol = '\0'; */

    /* clear index of the current readed line */
/*  pDataFile->locCurLineIdx = 0; */

    /* clear internal data, related to the number-values array */
/*  pDataFile->locReqValIdx  = 0; */
    strncpy (pDataFile->cfgCharOfDelim, argVal, 20);
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfDelim (TDataFile * pDataFile)
{
    return pDataFile->cfgCharOfDelim;
}

/* Setting the c-string, which contains all the      */
/* characters, which are void space                  */
/* Argument argVal must be c-string with 19 symbols  */
/* maximum and null-terminator (char argVal[20])     */
/* Function call leads to the following:             */
/* - data of the current readed line will be cleared */
/* - parced number-values of the current readed line */
/*   also will be cleared                            */
/* - index of the current readed line will be set    */
/*   to 0                                            */
int DataFile_SetCharOfVoid (TDataFile * pDataFile, char *argVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear current readed line */
    if ((pDataFile->locCurLine != NULL) && (pDataFile->cfgMaxLineSize > 0))
    {
        for (i=0; i<=pDataFile->cfgMaxLineSize; i++) pDataFile->locCurLine [i] = '\0';
    }
    /* clear temporary string, used by parce procedure */
    if ((pDataFile->locTmpStringForParcing != NULL) && (pDataFile->cfgMaxLineSize > 0))
    {
        for (i=0; i<=pDataFile->cfgMaxLineSize; i++) pDataFile->locTmpStringForParcing [i] = '\0';
    }

    /* clear parced number-values */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }

    /* clear internal data, related to reading lines from file */
    pDataFile->locLastReadedSymbol = '\0';

    /* clear index of the current readed line */
    pDataFile->locCurLineIdx = 0;

    /* clear internal data, related to the number-values array */
/*  pDataFile->locReqValIdx  = 0; */
    strncpy (pDataFile->cfgCharOfVoid, argVal, 20);
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfVoid (TDataFile * pDataFile)
{
    return pDataFile->cfgCharOfVoid;
}

/* Setting the c-string, which is a sign of the      */
/* beginning of the comment, which                   */
/* continues to the end of the line                  */
/* Argument argVal must be c-string with 19 symbols  */
/* maximum and null-terminator (char argVal[20])     */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetComment (TDataFile * pDataFile, char *argVal)
{   /*
VAR: */
    int ErrCode = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear internal data, related to reading lines from file */
/*  pDataFile->locLastReadedSymbol = '\0'; */

    /* clear index of the current readed line */
/*  pDataFile->locCurLineIdx = 0; */

    /* clear internal data, related to the number-values array */
/*  pDataFile->locReqValIdx  = 0; */
    strncpy (pDataFile->cfgComment, argVal, 20);
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
char * DataFile_ShowComment (TDataFile * pDataFile)
{
    return pDataFile->cfgComment;
}

/* Setting the sign that the pair of characters      */
/* CR/LF ('\n' and '\r') is one new line.            */
/* It's needed to correctly display line             */
/* number (for example, in error messa-              */
/* ges) on different platforms                       */
/* If argument argVal is 0, then CR/LF pair will be  */
/* counted as two new lines, else (if argVal is      */
/* not 0), then CR/LF pair will be counted as one    */
/* new line                                          */
/* Function call leads to the following:             */
/* - data of the current readed line will be cleared */
/* - parced number-values of the current readed line */
/*   also will be cleared                            */
/* - index of the current readed line will be set    */
/*   to 0                                            */
int DataFile_SetCountCRLFOnce (TDataFile * pDataFile, int argVal)
{   /*
VAR: */
    int ErrCode = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear internal data, related to reading lines from file */
    pDataFile->locLastReadedSymbol = '\0';

    /* clear index of the current readed line */
    pDataFile->locCurLineIdx = 0;

    /* clear internal data, related to the number-values array */
/*  pDataFile->locReqValIdx  = 0; */
    pDataFile->cfgCountCRLFOnce = argVal;
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
int DataFile_ShowCountCRLFOnce (TDataFile * pDataFile)
{
    return pDataFile->cfgCountCRLFOnce;
}

/* Setting the c-string, which contains all the      */
/* characters, which are no member of number text,   */
/* but they aren't incorrect (for example, some text */
/* data)                                             */
/* Argument argVal must be c-string with 99 symbols  */
/* maximum and null-terminator (char argVal[250])    */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetCharOfOther (TDataFile * pDataFile, char *argVal)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    /* check for unexisting DataFile structure */
    if (!locDataFileExist (pDataFile)) {ErrCode = dferr.NOEXIST; goto END;}

    /* clear parced number-values */
    if ((pDataFile->locCurValArray != NULL) && (pDataFile->cfgMaxValPerLine > 0))
    {
        for (i=0; i<pDataFile->cfgMaxValPerLine; i++) pDataFile->locCurValArray [i] = 0.0;
    }

    /* clear internal data, related to reading lines from file */
/*  pDataFile->locLastReadedSymbol = '\0'; */

    /* clear index of the current readed line */
/*  pDataFile->locCurLineIdx = 0; */

    /* clear internal data, related to the number-values array */
/*  pDataFile->locReqValIdx  = 0; */
    strncpy (pDataFile->cfgCharOfOther, argVal, 250);
END:
    return ErrCode;
}
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfOther (TDataFile * pDataFile)
{
    return pDataFile->cfgCharOfOther;
}

/* Setting the value of the flag "do not treat       */
/* invalid characters as errors"                     */
int DataFile_SetWrongCharTolerance (TDataFile * pDataFile, int argVal)
{   /*
VAR: */
    int ErrCode = 0;
BEGIN:
    pDataFile->cfgWrongCharTolerance = (argVal) ? 1 : 0;
    goto END;
END:
    return ErrCode;
}
/* Show current value of flag "do not treat          */
/* invalid characters as errors"                     */
int DataFile_ShowWrongCharTolerance (TDataFile * pDataFile)
{
    return pDataFile->cfgWrongCharTolerance;
}


/*      ***LFI************************************************      */
/*      *  STATIC  (GLOBAL IN MODULE) FUNCS IMPLEMENTATION   *      */
/*      ******************************************************      */

/*------------------------------------------------------------------*/
/* Function:    locDataFileExist                                    */
/* Description: returns 1 if DataFile structure is exist (was       */
/*              created) else returns 0                             */
/*------------------------------------------------------------------*/
static int locDataFileExist (TDataFile * df)
{
    if      (df == NULL                      ) return 0;
    else if (strcmp (df->ID, "DataFile") != 0) return 0;
    else                                       return 1;
}

/*------------------------------------------------------------------*/
/* Function:    locDataFileClear                                    */
/* Description: set all data of DataFile structure to default void  */
/*              values                                              */
/*------------------------------------------------------------------*/
static int locDataFileClear (TDataFile * df)
{   /*
VAR: */
    int ErrCode = 0;
    int i = 0;
BEGIN:
    if (!locDataFileExist (df)    ) {ErrCode = dferr.NOEXIST     ; goto END;}
    if (df->locCurLine     == NULL) {ErrCode = dferr.NOEXIST_LINE; goto END;}
    if (df->locCurValArray == NULL) {ErrCode = dferr.NOEXIST_VALS; goto END;}

    /*cfgMaxLineSize  ;*/     /* max count of char in one line of file  */
    /*cfgMaxValPerLine;*/     /* max count of number-values in one line */
                              /* of the file                            */

    /* symbol of decimal point, used in file  */
    /* (usually, it is a '.' or ',' symbol)   */
    df->cfgDecimalPoint = '.';

    /* c-string, which contains all the       */
    /* characters of which the number may     */
    /* consist (it's a digits, '-', '+', etc) */
    strcpy (df->cfgCharOfNumb, "1234567890-+.eE");

    /* c-string, which contains all the       */
    /* characters, which are the delimiters   */
    strcpy (df->cfgCharOfDelim, " ;\t");

    /* c-string, which contains all the   */
    /* characters, which are void space   */
    strcpy (df->cfgCharOfVoid, "\xff \t");

    /* c-string, which is a sign of the       */
    /* beginning of the comment, which        */
    /* continues to the end of the line       */
    strcpy (df->cfgComment, "#");

    /* a sign that the pair of characters     */
    /* CR/LF ('\n' and '\r') is one new line. */
    /* It's needed to correctly display line  */
    /* number (for example, in error messa-   */
    /* ges) on different platforms            */
    df->cfgCountCRLFOnce = 1;

    /* private data of structure */

    /* current readed line */
    if ((df->locCurLine != NULL) && (df->cfgMaxLineSize > 0))
    {
        for (i=0; i<=df->cfgMaxLineSize; i++) df->locCurLine [i] = '\0';
    }
    /* temporary string, used by parce procedure */
    if ((df->locTmpStringForParcing != NULL) && (df->cfgMaxLineSize > 0))
    {
        for (i=0; i<=df->cfgMaxLineSize; i++) df->locTmpStringForParcing [i] = '\0';
    }

    /* array of number-values of the current  */
    /* line (array fills after parcing of the */
    /* line)                                  */
    if ((df->locCurValArray != NULL) && (df->cfgMaxValPerLine > 0))
    {
        for (i=0; i<df->cfgMaxValPerLine; i++) df->locCurValArray [i] = 0.0;
    }

    /* last symbol what was read */
    df->locLastReadedSymbol = '\0';


    /*locLastErrCode;*/   /* code of last error by this datafile    */
                          /* instance (local error)                 */

    /* Index of the current readed line       */
    /* (LineNo), including indexes of void    */
    /* lines                                  */
    df->locCurLineIdx = 0;

    /* Current (last) index of the requested */
    /* number-value in the readed line       */
    df->locReqValIdx = 0;

    df->locPFile = NULL;      /* pointer to opened file with data       */

    /* name of file with data */
    for (i=0; i<255; i++) df->locFileName [i] = '\0';
    
END:
    locSetLastErrCode (df, ErrCode);
    return ErrCode;
}

/*------------------------------------------------------------------*/
/* Function:    locXXXLastErrCode                                   */
/* Description: functions for work with LastErrCode (set, get, del) */
/*------------------------------------------------------------------*/
static void locSetLastErrCode (TDataFile * df, int argErrCode)
{
    globLastErrCode = dferr.NOERR;
    if (locDataFileExist (df)) df->locLastErrCode = argErrCode;
    else                       globLastErrCode    = argErrCode;
    return;
}
static void locDelLastErrCode (TDataFile * df)
{
    globLastErrCode = dferr.NOERR;
    if (locDataFileExist (df)) df->locLastErrCode = dferr.NOERR;
    return;
}
static int  locGetLastErrCode (TDataFile * df)
{
    if (locDataFileExist (df)) return df->locLastErrCode;
    else                       return globLastErrCode   ;
}

/*------------------------------------------------------------------*/
/* Function:    locDataFileMemFree                                  */
/* Description: functions only frees the memory of the DataFile     */
/*              structure                                           */
/*------------------------------------------------------------------*/
void locDataFileMemFree (TDataFile * pDataFile)
{   /*
VAR: */
BEGIN:

    if (pDataFile == NULL) goto END;

    /* clear the structure identificator */
    strcpy (pDataFile->ID, "--void--");

    /* free memory for number-values of current readed line */
    if (pDataFile->locCurValArray != NULL) {free (pDataFile->locCurValArray); pDataFile->locCurValArray = NULL;}

    /* free memory for tokens-descriptors of current readed line */
    if (pDataFile->locTokens != NULL) {free (pDataFile->locTokens); pDataFile->locTokens = NULL;}

    /* free memory for temporary string, used by parce procedure */
    if (pDataFile->locTmpStringForParcing != NULL) {free (pDataFile->locTmpStringForParcing); pDataFile->locTmpStringForParcing = NULL;}

    /* free memory for current readed line */
    if (pDataFile->locCurLine != NULL) {free (pDataFile->locCurLine); pDataFile->locCurLine = NULL;}

    /* free memory for structure data */
    if (pDataFile != NULL) {free (pDataFile); pDataFile = NULL;}
END:
    return;
}


/********************************************************************/
#undef  __DATAFILE_C__
#endif/*__DATAFILE_C__*/
