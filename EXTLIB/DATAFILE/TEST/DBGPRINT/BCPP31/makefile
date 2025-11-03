# Makefile for building obj-file of Debug Print for library
# with Borland C++ 3.1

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
#CXXFLAGS = -j1
CXXFLAGS = -ml -P
#LDFLAGS   = $(DYNRTLDFLAGS) -WC
LDFLAGS = 

all: $(OBJ_PRJ_DIR)\dbgprint.obj test.exe

# ----- OBJ-file for library -----
$(OBJ_PRJ_DIR)\dbgprint.obj : ..\dbgprint.c ..\dbgprint.h
	$(CXX) -c $(CXXFLAGS) -P -I.. -o$(OBJ_PRJ_DIR)\dbgprint.obj ..\dbgprint.c

# ----- Test/Demo program -----
test.exe : $(OBJ_PRJ_DIR)\dbgprint.obj test.obj
	$(CXX) $(LDFLAGS) -etest.exe test.obj $(OBJ_PRJ_DIR)\dbgprint.obj
test.obj : ..\test.cpp
	$(CXX) -c $(CXXFLAGS) -I.. -otest.obj ..\test.cpp

# ----- CLEAN -----
clean:
	-del $(OBJ_PRJ_DIR)\dbgprint.*
	-del *.obj
	-del *.exe
	-del *.tds

