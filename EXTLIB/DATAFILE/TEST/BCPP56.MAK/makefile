# Makefile for building test application for
# "DataFile" library (simple library for reading
# data from text-file)
# Compiler Borland C++ 5.6

# Borland C++
CC       = bcc32
LD       = bcc32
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

!ifdef DEBUG
CDEBUGFLAGS = -v -vi -y -6 -Od
!else
CDEBUGFLAGS = -O2 -6 -T -DNDEBUG
!endif

!ifdef DYNRTL
DYNRTLDFLAGS = -WR
!endif

# SET: I disabled the condition always true warning. BC++ should be more
#      cleaver about it, code like this: if (1) ... isn't wrong and is
#      obviously on purpose. GCC reports it for things like
#      if ((unsigned)a<0) which is always false and looks like an error ;-)
# Note: SAA disabled Asigned a value that is never used because BC++ is very
#       annoying about assigning a default value for a variable that is
#       assigned latter.
CFLAGS   = -D_BCPP -w-aus -w-ccc -a8 $(DYNRTLDFLAGS) -WC -X -q $(CDEBUGFLAGS)
# SET: I disabled the member x hides virtual member y because I don't
#      understand why it is reported if you know please explain me.
#remared by jasha
CXXFLAGS = -P -RT- -w-hid $(CFLAGS)
#CXXFLAGS = -j1
LDFLAGS   = $(DYNRTLDFLAGS) -WC

# ----- TEST -----
test: $(EXE_PRJ_DIR)\test.exe
$(EXE_PRJ_DIR)\test.exe : \
                             $(OBJ_PRJ_DIR)\test.obj \
                             $(OBJ_PRJ_DIR)\cmockery.obj \
                             $(OBJ_PRJ_DIR)\snprintf.obj \
                             $(OBJ_PRJ_DIR)\dbgprint.obj \
                             $(OBJ_PRJ_DIR)\datafile.obj

        $(CC) $(LDFLAGS) -e$(EXE_PRJ_DIR)\test.exe \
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


