# Makefile for building obj-file of SNPRINTF for library
# with Borland C++ 5.5

# Borland C++
CC       = bcc
LD       = bcc
CXX      = $(CC)

OBJ_PRJ_DIR = ..\..\..\BIN\BCPP31

!ifdef DEBUG
CDEBUGFLAGS = -v -y -Od
!else
CDEBUGFLAGS = -O2 -DNDEBUG
!endif

!ifdef DYNRTL
DYNRTLDFLAGS =
!endif

#CFLAGS   = -D_BCPP -w-aus -w-ccc -a8 $(DYNRTLDFLAGS) -WC -X -q $(CDEBUGFLAGS)
CFLAGS   = -D__OLD_VERSION_CPP__ -D_BCPP $(DYNRTLDFLAGS) $(CDEBUGFLAGS)
#!!!ATT!!! to use SNPRINTF lib, can be defined some macros
#CXXFLAGS = -j1 -DHAVE_SNPRINTF
#CXXFLAGS = -j1 -DHAVE_SNPRINTF -DPREFER_PORTABLE_SNPRINTF
#CXXFLAGS = -ml -P -DHAVE_SNPRINTF -DPREFER_PORTABLE_SNPRINTF
CXXFLAGS = -ml -P -DPREFER_PORTABLE_SNPRINTF
#LDFLAGS   = $(DYNRTLDFLAGS) -WC
LDFLAGS = 

all: $(OBJ_PRJ_DIR)\snprintf.obj test.exe

# ----- OBJ-file for library -----
$(OBJ_PRJ_DIR)\snprintf.obj : ..\snprintf.c ..\snprintf.h
	$(CXX) -c $(CXXFLAGS) -P -I.. -o$(OBJ_PRJ_DIR)\snprintf.obj ..\snprintf.c

# ----- Test/Demo program -----
test.exe : $(OBJ_PRJ_DIR)\snprintf.obj test.obj
	$(CXX) $(LDFLAGS) -etest.exe test.obj $(OBJ_PRJ_DIR)\snprintf.obj
test.obj : ..\test.cpp
	$(CXX) -c $(CXXFLAGS) -I.. -otest.obj ..\test.cpp

# ----- CLEAN -----
clean:
	-del $(OBJ_PRJ_DIR)\snprintf.*
	-del *.obj
	-del *.exe
	-del *.tds

