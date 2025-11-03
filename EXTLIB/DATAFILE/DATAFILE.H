#ifndef __DATAFILE_H__
#define __DATAFILE_H__

/**
 * @todo
 *      - Version
 *      - enum's instead struct for errors etc
 *      - #define for arrays size instead constants like 251, 100 etc
 *      - codepages, unicode and autodefine of codepage
 *      - comments in doxygen style and files title comments (descriptions)
 */




/********************************************************************/
/* File:       datafile.h                                           */
/* Decription: Include file for datafile.c                          */
/*             Library for reading data from simple text files,     */
/*             which contains a set of number-values (integer or    */
/*             floatpoint)                                          */
/********************************************************************/

#include <stdio.h> /* for include description of type FILE */



/*      ***TD*************************************************      */
/*      *        GLOBAL (INTERFACE) TYPES DEFINITION         *      */
/*      ******************************************************      */

/**
 * @struct TDataFile_Token - struct for internal data of the TDataFile
 *  structure. It contents data, which descripts separate token in the
 *  one line of the DataFile
 */
typedef struct DataFile_Token_tag
{
    int BeginIdx; /** index in line-string of begin character of this 
                      token                                         */
    int EndIdx  ; /** index in line-string of last character of this 
                      token (exclude 0-terminator, if it is)        */
    int Length  ; /** size of this token (without 0-terminator)     */

    char *pBegin; /** pointer to the begin character of this token  */
    char *pEnd  ; /** pointer to the last  character of this token   
                      (exclude 0-terminator, if it is)              */
}
TDataFile_Token;


/*------------------------------------------------------------------*/
/* Function:    TDataFile                                           */
/* Description: Main type of the library -                          */
/*              structure, which contains all data for one DataFile */
/*------------------------------------------------------------------*/
typedef struct DataFile_tag
{
    /* structure identificator */
    char ID [9];          /* when structure is created, this field  */
                          /* always contains string "DataFile"      */

    /* configuration data of structure */

    int cfgMaxLineSize  ; /* max count of char in one line of file  */
    int cfgOneTokenSize ; /* max size one token in the line of file */
    int cfgMaxValPerLine; /* max count of number-values in one line */
                          /* of the file                            */
    char cfgDecimalPoint; /* symbol of decimal point, used in file  */
                          /* (usually, it is a '.' or ',' symbol)   */
    char cfgCharOfNumb [20];  /* c-string, which contains all the   */
                          /* characters of which the number may     */
                          /* consist (it's a digits, '-', '+', etc) */
    char cfgCharOfDelim [20]; /* c-string, which contains all the   */
                          /* characters, which are the delimiters   */
    char cfgCharOfVoid [20];  /* c-string, which contains all the   */
                          /* characters, which are void space       */
    char cfgComment [20]; /* c-string, which is a sign of the       */
                          /* beginning of the comment, which        */
                          /* continues to the end of the line       */
    int cfgCountCRLFOnce; /* a sign that the pair of characters     */
                          /* CR/LF ('\n' and '\r') is one new line. */
                          /* It's needed to correctly display line  */
                          /* number (for example, in error messa-   */
                          /* ges) on different platforms            */
    char cfgCharOfOther [251];  /* c-string, which contains all the */
                          /* characters, which are no member of     */
						  /* number text, but they aren't incorrect */
                          /* (for example, some text data)          */
    int cfgWrongCharTolerance; /* flag "do not treat invalid        */
                          /* characters as errors"                  */

    /* private data of structure */

    char  *locCurLine;    /* pointer to current readed line         */
    char  *locTmpStringForParcing; /* pointer to temporary string,  */
                          /* used by parce procedure                */
    float *locCurValArray;/* array of number-values of the current  */
                          /* line (array fills after parcing of the */
                          /* line)                                  */
    char locLastReadedSymbol; /* last symbol what was read          */

    int locLastErrCode;   /* code of last error by this datafile    */
                          /* instance (local error)                 */
    int locCurLineIdx;    /* Index of the current readed line       */
                          /* (LineNo), including indexes of void    */
                          /* lines                                  */
    int locReqValIdx;     /* Current (last) index of the requested  */
                          /* number-value in the readed line        */
    int locReqTokenIdx;   /* Current (last) index of the requested  */
                          /* token (substring) in the readed line   */

    FILE * locPFile;      /* pointer to opened file with data       */
    char locFileName [255]; /* name of file with data               */
    
    TDataFile_Token *locTokens; /* array descriptors of the separa- */
                          /* te tokens of the current readed line   */

} TDataFile;

/*------------------------------------------------------------------*/
/* Function:    TDataFileErrCode                                    */
/* Description: structure, that contains all possible error codes,  */
/*              that can be generated when using the library        */
/*------------------------------------------------------------------*/
typedef struct DataFileErrCode_tag
{
    int MEM_ALLOC       ; /* can't create DataFile structure, because  */
                          /* error of allocation of the memory for it  */
    int MEM_ALLOC_LINE  ; /* can't create DataFile structure, because  */
                          /* error of allocation of the memory for the */
                          /* reading line                              */
    int MEM_ALLOC_VALS  ; /* can't create DataFile structure, because  */
                          /* error of allocation of the memory for the */
                          /* number-values array                       */
    int NOEXIST         ; /* DataFile structure is not exist (pointer  */
                          /* to it is NULL)                            */
    int NOEXIST_LINE    ; /* reading line in the DataFile structure is */
                          /* not exist (pointer to it is NULL)         */
    int NOEXIST_VALS    ; /* number-values array in the DataFile       */
                          /* structure is not exist (pointer to it is  */
                          /* NULL)                                     */
    int CANT_OPEN_FILE  ; /* can't open file with data                 */
    int NO_OPENED_FILE  ; /* there is no opened file with data         */
    int CANT_GO_BOF     ; /* error when attempt to go to the begin of  */
                          /* the file with data                        */
    int RDLINE_IS_VOID  ; /* line, what was readed, is void (has zero  */
                          /* size)                                     */
    int RDLINE_CANT_COPY; /* can't allocate memory for work copy of    */
                          /* the readed line                           */
    int WRONG_VAL_IDX   ; /* requested index (in readed line) of the   */
                          /* number-value is wrong                     */
    int WRONG_SYMBOL    ; /* wrong symbol in readed line               */
    int MEM_ALLOC_MSG   ; /* can't make text message of the last error */
	int MEM_ALLOC_TOKENS; /* can't create DataFile structure, because  */
                          /* error of allocation of the memory for the */
                          /* tokens-descriptors array                  */
                          /* because of error of memory allocation     */
	int NOEXIST_TOKENS  ; /* tokens-descriptors array in the DataFile  */
                          /* structure is not exist (pointer to it is  */
                          /* NULL)                                     */
    int NOERR           ; /* no errors in the last operation           */

} TDataFileErrCode;




/*      ***GVP************************************************      */
/*      *        GLOBAL (INTERFACE) VARS PROTOTYPES          *      */
/*      ******************************************************      */
#ifndef __DATAFILE_C__

/* ----- variables are defined in datafile.c file ----- */
extern TDataFileErrCode dferr;

#endif/*__DATAFILE_C__*/

/*      ***GFP************************************************      */
/*      *        GLOBAL (INTERFACE) FUNCS PROTOTYPES         *      */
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
);

/*------------------------------------------------------------------*/
/* Function:    DataFile_Destroy                                    */
/* Description: Correctly destroy DataFile structure                */
/*------------------------------------------------------------------*/
void DataFile_Destroy (TDataFile * pDataFile);

/*------------------------------------------------------------------*/
/* Function:    DataFile_FileOpen                                   */
/* Description: Open file with data and go to begin of them         */
/*              Returns error code if error, or 0 if all is right   */
/*              Index of the current readed line will be set to 0   */
/*------------------------------------------------------------------*/
int DataFile_FileOpen (TDataFile * pDataFile, char * FileName);

/*------------------------------------------------------------------*/
/* Function:    DataFile_FileClose                                  */
/* Description: Close currently opened file with data               */
/*              Index of the current readed line will be set to 0   */
/*------------------------------------------------------------------*/
void DataFile_FileClose (TDataFile * pDataFile);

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
char * DataFile_ReadNextNoVoidLine (TDataFile * pDataFile);

/*------------------------------------------------------------------*/
/* Function:    DataFile_ParceReadedLine                            */
/* Description: Parces last readed (non void) line - get from line  */
/*              number-values and store to the float array in       */
/*              DataFile structure                                  */
/*              Returns count of detected number-values of this     */
/*              line, or 0 if there are no number-values  or if     */
/*              there is an error                                   */
/*------------------------------------------------------------------*/
int DataFile_ParceReadedLine (TDataFile * pDataFile);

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
int DataFile_GetNumberValue (TDataFile * pDataFile, int argIdx, float *argPVal);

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
int DataFile_GetToken (TDataFile * pDataFile, int argIdx, char *argPVal);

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
int DataFile_IsEOF (TDataFile * pDataFile);

/*------------------------------------------------------------------*/
/* Function:    DataFile_GoBOF                                      */
/* Description: Set the current position in opened file to begin of */
/*              file (BOF)                                          */
/*              Returns error code if error (i.e. if file isn't     */
/*              opened), or 0 if all is right                       */
/*              Index of the current readed line will be set to 0   */
/*------------------------------------------------------------------*/
int DataFile_GoBOF (TDataFile * pDataFile);

/*------------------------------------------------------------------*/
/* Function:    DataFile_LastErrCode                                */
/* Description: Returns error code of last operation if there was   */
/*              an error, or 0 if all is right                      */
/*              Returns error, which is related to DataFile,        */
/*              pointed by pDataFile. If pDataFile is NULL, then    */
/*              return error of create DataFile                     */
/*------------------------------------------------------------------*/
int DataFile_LastErrCode (TDataFile * pDataFile);

/*------------------------------------------------------------------*/
/* Function:    DataFile_LastErrText                                */
/* Description: Returns text message of error code of last          */
/*              operation (see description for DataFile_LastErrCode */
/*              function)                                           */
/*------------------------------------------------------------------*/
char * DataFile_LastErrText (TDataFile * pDataFile);

/*------------------------------------------------------------------*/
/* Function:    DataFile_ErrTextMaxSize                             */
/* Description: Returns the maximal possibe length of the text      */
/*              message of error code of last operation (see        */
/*              description for DataFile_LastErrCode function)      */
/*              Result is the size without 0-terminator             */
/*------------------------------------------------------------------*/
int DataFile_ErrTextMaxSize (TDataFile * pDataFile);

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
int DataFile_SetMaxLineSize (TDataFile * pDataFile, int argVal);
/* Show current value of this configuration prameter */
int DataFile_ShowMaxLineSize (TDataFile * pDataFile);

/* Setting the max count of number-values in one     */
/* line of the file                                  */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
/* - index of the current readed line will be set    */
/*   to 0                                            */
int DataFile_SetMaxValPerLine (TDataFile * pDataFile, int argVal);
/* Show current value of this configuration prameter */
int DataFile_ShowMaxValPerLine (TDataFile * pDataFile);

/* Setting the symbol of decimal point, used in file */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetDecimalPoint (TDataFile * pDataFile, char argVal);
/* Show current value of this configuration prameter */
char DataFile_ShowDecimalPoint (TDataFile * pDataFile);

/* Setting the c-string, which contains all the      */
/* characters of which the number may consist (it's  */
/* a digits, '-', '+' etc)                           */
/* Argument argVal must be c-string with 19 symbols  */
/* maximum and null-terminator (char argVal[20])     */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetCharOfNumb (TDataFile * pDataFile, char *argVal);
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfNumb (TDataFile * pDataFile);

/* Setting the c-string, which contains all the      */
/* characters, which are the delimiters              */
/* Argument argVal must be c-string with 19 symbols  */
/* maximum and null-terminator (char argVal[20])     */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetCharOfDelim (TDataFile * pDataFile, char *argVal);
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfDelim (TDataFile * pDataFile);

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
int DataFile_SetCharOfVoid (TDataFile * pDataFile, char *argVal);
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfVoid (TDataFile * pDataFile);

/* Setting the c-string, which is a sign of the      */
/* beginning of the comment, which                   */
/* continues to the end of the line                  */
/* Argument argVal must be c-string with 19 symbols  */
/* maximum and null-terminator (char argVal[20])     */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetComment (TDataFile * pDataFile, char *argVal);
/* Show current value of this configuration prameter */
char * DataFile_ShowComment (TDataFile * pDataFile);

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
int DataFile_SetCountCRLFOnce (TDataFile * pDataFile, int argVal);
/* Show current value of this configuration prameter */
int DataFile_ShowCountCRLFOnce (TDataFile * pDataFile);

/* Setting the c-string, which contains all the      */
/* characters, which are no member of number text,   */
/* but they aren't incorrect (for example, some text */
/* data)                                             */
/* Argument argVal must be c-string with 249 symbols */
/* maximum and null-terminator (char argVal[250])    */
/* Function call leads to the following:             */
/* - parced number-values of the current readed line */
/*   will be cleared                                 */
int DataFile_SetCharOfOther (TDataFile * pDataFile, char *argVal);
/* Show current value of this configuration prameter */
char * DataFile_ShowCharOfOther (TDataFile * pDataFile);

/* Setting the value of the flag "do not treat       */
/* invalid characters as errors"                     */
int DataFile_SetWrongCharTolerance (TDataFile * pDataFile, int argVal);
/* Show current value of flag "do not treat          */
/* invalid characters as errors"                     */
int DataFile_ShowWrongCharTolerance (TDataFile * pDataFile);

/********************************************************************/
#endif/*__DATAFILE_H__*/
