# Makefile for building test application for
# "DataFile" library (simple library for reading
# data from text-file)
# Compiler MinGW C++ mingw48_32

# MinGW C++

#MINGW_DIR = C:\Qt\Tools\mingw48_32
#MINGW_DIR = C:\mingw\

#CC       = $(MINGW_DIR)\bin\gcc
#LD       = $(MINGW_DIR)\bin\gcc
CC       = C:\mingw\bin\gcc
LD       = C:\mingw\bin\gcc
CXX      = $(CC)

USER_LIB_DIR = ..\..\..\..

SRC_PRJ_DIR = ..\..
OBJ_PRJ_DIR = .\OBJ
EXE_PRJ_DIR = .\EXE
TST_SRC_DIR = ..\SRC

CMOCK_DIR    = ..\CMOCKERY
SNPRINTF_DIR = $(USER_LIB_DIR)\SRC\SNPRINTF
DBGPRINT_DIR = $(USER_LIB_DIR)\SRC\DBGPRINT

INC  = -I$(SRC_PRJ_DIR) -I$(TST_SRC_DIR) -I$(CMOCK_DIR) -I$(SNPRINTF_DIR)

CFLAGS   = -static
CXXFLAGS = $(CFLAGS)
LDFLAGS  =  

# ----- TEST -----
test: $(EXE_PRJ_DIR)\test.exe
$(EXE_PRJ_DIR)\test.exe : \
                             $(OBJ_PRJ_DIR)\test.obj \
                             $(OBJ_PRJ_DIR)\cmockery.obj \
                             $(OBJ_PRJ_DIR)\snprintf.obj \
                             $(OBJ_PRJ_DIR)\dbgprint.obj \
                             $(OBJ_PRJ_DIR)\datafile.obj

	$(CC) $(LDFLAGS) -o $(EXE_PRJ_DIR)\test.exe \
                             $(OBJ_PRJ_DIR)\test.obj \
                             $(OBJ_PRJ_DIR)\cmockery.obj \
                             $(OBJ_PRJ_DIR)\snprintf.obj \
                             $(OBJ_PRJ_DIR)\dbgprint.obj \
                             $(OBJ_PRJ_DIR)\datafile.obj


# ----- ALL -----
all: $(EXE_PRJ_DIR)\test.exe

$(OBJ_PRJ_DIR)\test.obj : $(TST_SRC_DIR)\test.c
	$(CXX) -c $(CXXFLAGS) $(INC) -o$(OBJ_PRJ_DIR)\test.obj $(TST_SRC_DIR)\test.c

$(OBJ_PRJ_DIR)\cmockery.obj : $(CMOCK_DIR)\cmockery.c $(CMOCK_DIR)\cmockery.h
	$(CXX) -c -DHAVE_SNPRINTF -DPREFER_PORTABLE_SNPRINTF $(CXXFLAGS) $(INC) -o$(OBJ_PRJ_DIR)\cmockery.obj $(CMOCK_DIR)\cmockery.c

$(OBJ_PRJ_DIR)\snprintf.obj : $(SNPRINTF_DIR)\snprintf.c $(SNPRINTF_DIR)\snprintf.h
	$(CXX) -c -DHAVE_SNPRINTF -DPREFER_PORTABLE_SNPRINTF $(CXXFLAGS) $(INC) -o$(OBJ_PRJ_DIR)\snprintf.obj $(SNPRINTF_DIR)\snprintf.c

$(OBJ_PRJ_DIR)\dbgprint.obj : $(DBGPRINT_DIR)\dbgprint.c $(DBGPRINT_DIR)\dbgprint.h
	$(CXX) -c -DHAVE_SNPRINTF -DPREFER_PORTABLE_SNPRINTF $(CXXFLAGS) $(INC) -o$(OBJ_PRJ_DIR)\dbgprint.obj $(DBGPRINT_DIR)\dbgprint.c

$(OBJ_PRJ_DIR)\datafile.obj : $(SRC_PRJ_DIR)\datafile.c $(SRC_PRJ_DIR)\datafile.h
	$(CXX) -c -DUNIT_TESTING $(CXXFLAGS)    $(INC) -o$(OBJ_PRJ_DIR)\datafile.obj $(SRC_PRJ_DIR)\datafile.c
#       $(CXX) -c $(CXXFLAGS) -P $(INC) -o$(OBJ_PRJ_DIR)\datafile.obj $(SRC_PRJ_DIR)\datafile.c

# ----- CLEAN -----
clean:
	-del *.obj
	-del *.exe
	-del *.tds
	-del *.lib

	-del $(OBJ_PRJ_DIR)\*.*
	-del $(EXE_PRJ_DIR)\*.*


