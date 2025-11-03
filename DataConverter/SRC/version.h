/***************************************************************************
**                                                                        **
**  Filename: version.h                                                   **
**  Last updated [dd/mm/yyyy]: 22/05/2023
**                                                                        **
**  This file is part of project LIGA                                     **
**  ( http://www.stabilometr.ru , http://Kamenika-lab.ru ).                **
**  It is a converter from one experiment-data format to other.           **
**                                                                        **
**  Copyright (C) 2021-2023 ProgressGeo                                   **
**                                                                        **
****************************************************************************/

#define STRINGIZE2(s) #s
#define STRINGIZE(s) STRINGIZE2(s)
 
#define VERSION_MAJOR               0
#define VERSION_MINOR               1
#define VERSION_REVISION            0
#define VERSION_BUILD               3
 
#define VER_FILE_DESCRIPTION_STR    "LIGA. Geotechnical experiment data converter"
#define VER_FILE_VERSION            VERSION_MAJOR, VERSION_MINOR, VERSION_REVISION, VERSION_BUILD
#define VER_FILE_VERSION_STR        STRINGIZE(VERSION_MAJOR)        \
                                    "." STRINGIZE(VERSION_MINOR)    \
                                    "." STRINGIZE(VERSION_REVISION) \
                                    "." STRINGIZE(VERSION_BUILD)    \
 
#define VER_PRODUCTNAME_STR         "Liga Experiment data converter"
#define VER_PRODUCT_VERSION         VER_FILE_VERSION
#define VER_PRODUCT_VERSION_STR     VER_FILE_VERSION_STR
#define VER_ORIGINAL_FILENAME_STR   "liga_data_convert.exe"
#define VER_INTERNAL_NAME_STR       VER_ORIGINAL_FILENAME_STR
#define VER_COPYRIGHT_STR           "Copyright (C) ProgressGeo"
 
#ifdef _DEBUG
  #define VER_VER_DEBUG             VS_FF_DEBUG
#else
  #define VER_VER_DEBUG             0
#endif
 
#define VER_FILEOS                  VOS_NT_WINDOWS32
#define VER_FILEFLAGS               VER_VER_DEBUG
#define VER_FILETYPE                VFT_APP
