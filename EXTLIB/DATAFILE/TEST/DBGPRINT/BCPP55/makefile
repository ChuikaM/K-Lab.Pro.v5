# Makefile for building obj-file of Debug Print for library
# with Borland C++ 5.5

# Borland C++
CC       = bcc32
LD       = bcc32
CXX      = $(CC)

OBJ_PRJ_DIR = ..\..\..\BIN\BCPP55

!ifdef DEBUG
CDEBUGFLAGS = -v -vi -y -6 -Od
!else
CDEBUGFLAGS = -O2 -6 -T -DNDEBUG
!endif

!ifdef DYNRTL
DYNRTLDFLAGS = -WR
!endif

CFLAGS   = -D_BCPP -w-aus -w-ccc -a8 $(DYNRTLDFLAGS) -WC -X -q $(CDEBUGFLAGS)
CXXFLAGS = -j1
LDFLAGS   = $(DYNRTLDFLAGS) -WC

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

