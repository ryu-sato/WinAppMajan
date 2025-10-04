# Microsoft Developer Studio Generated NMAKE File, Format Version 4.00
# ** 編集しないでください **

# TARGTYPE "Win32 (x86) Application" 0x0101

!IF "$(CFG)" == ""
CFG=majan - Win32 Debug
!MESSAGE 構成が指定されていません。ﾃﾞﾌｫﾙﾄの majan - Win32 Debug を設定します。
!ENDIF 

!IF "$(CFG)" != "majan - Win32 Release" && "$(CFG)" != "majan - Win32 Debug"
!MESSAGE 指定された ﾋﾞﾙﾄﾞ ﾓｰﾄﾞ "$(CFG)" は正しくありません。
!MESSAGE ｺﾏﾝﾄﾞ ﾗｲﾝ上でﾏｸﾛ 'CFG' を定義することによって
!MESSAGE NMAKE 実行時にﾋﾞﾙﾄﾞ ﾓｰﾄﾞを指定できます。例えば:
!MESSAGE 
!MESSAGE NMAKE /f "majan.mak" CFG="majan - Win32 Debug"
!MESSAGE 
!MESSAGE 選択可能なﾋﾞﾙﾄﾞ ﾓｰﾄﾞ:
!MESSAGE 
!MESSAGE "majan - Win32 Release" ("Win32 (x86) Application" 用)
!MESSAGE "majan - Win32 Debug" ("Win32 (x86) Application" 用)
!MESSAGE 
!ERROR 無効な構成が指定されています。
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 
################################################################################
# Begin Project
# PROP Target_Last_Scanned "majan - Win32 Debug"
RSC=rc.exe
CPP=cl.exe
MTL=mktyplib.exe

!IF  "$(CFG)" == "majan - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
OUTDIR=.\Release
INTDIR=.\Release

ALL : "$(OUTDIR)\majan.exe"

CLEAN : 
	-@erase ".\Release\majan.exe"
	-@erase ".\Release\majan.obj"
	-@erase ".\Release\majan.res"
	-@erase ".\Release\combo_gauge.obj"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /GX /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /W3 /GX /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
CPP_PROJ=/nologo /ML /W3 /GX /D "WIN32" /D "NDEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)/majan.pch" /YX /Fo"$(INTDIR)/" /c 
CPP_OBJS=.\Release/
CPP_SBRS=
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /win32
MTL_PROJ=/nologo /D "NDEBUG" /win32 
# ADD BASE RSC /l 0x411 /d "NDEBUG"
# ADD RSC /l 0x411 /d "NDEBUG"
RSC_PROJ=/l 0x411 /fo"$(INTDIR)/majan.res" /d "NDEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/majan.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:windows /incremental:no\
 /pdb:"$(OUTDIR)/majan.pdb" /machine:I386 /out:"$(OUTDIR)/majan.exe" 
LINK32_OBJS= \
	"$(INTDIR)/majan.obj" \
	"$(INTDIR)/combo_gauge.obj" \
	"$(INTDIR)/majan.res"

"$(OUTDIR)\majan.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "majan - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
OUTDIR=.\Debug
INTDIR=.\Debug

ALL : "$(OUTDIR)\majan.exe"

CLEAN : 
	-@erase ".\Debug\vc40.pdb"
	-@erase ".\Debug\vc40.idb"
	-@erase ".\Debug\majan.exe"
	-@erase ".\Debug\majan.obj"
	-@erase ".\Debug\majan.res"
	-@erase ".\Debug\combo_gauge.obj"
	-@erase ".\Debug\majan.ilk"
	-@erase ".\Debug\majan.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
CPP_PROJ=/nologo /MLd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)/majan.pch" /YX /Fo"$(INTDIR)/" /Fd"$(INTDIR)/" /c 
CPP_OBJS=.\Debug/
CPP_SBRS=
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /win32
MTL_PROJ=/nologo /D "_DEBUG" /win32 
# ADD BASE RSC /l 0x411 /d "_DEBUG"
# ADD RSC /l 0x411 /d "_DEBUG"
RSC_PROJ=/l 0x411 /fo"$(INTDIR)/majan.res" /d "_DEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/majan.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:windows /incremental:yes\
 /pdb:"$(OUTDIR)/majan.pdb" /debug /machine:I386 /out:"$(OUTDIR)/majan.exe" 
LINK32_OBJS= \
	"$(INTDIR)/majan.obj" \
	"$(INTDIR)/combo_gauge.obj" \
	"$(INTDIR)/majan.res"

"$(OUTDIR)\majan.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.c{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "majan - Win32 Release"
# Name "majan - Win32 Debug"

!IF  "$(CFG)" == "majan - Win32 Release"

!ELSEIF  "$(CFG)" == "majan - Win32 Debug"

!ENDIF 

################################################################################
# Begin Source File

SOURCE=.\majan.rc
DEP_RSC_MAJAN=\
	".\chun.bmp"\
	".\hatsu.bmp"\
	".\nan.bmp"\
	".\pe.bmp"\
	".\pinzu1.bmp"\
	".\pinzu2.bmp"\
	".\pinzu3.bmp"\
	".\pinzu4.bmp"\
	".\pinzu5.bmp"\
	".\pinzu6.bmp"\
	".\pinzu7.bmp"\
	".\pinzu8.bmp"\
	".\pinzu9.bmp"\
	".\sha.bmp"\
	".\souzu1.bmp"\
	".\souzu2.bmp"\
	".\souzu3.bmp"\
	".\souzu4.bmp"\
	".\souzu5.bmp"\
	".\souzu6.bmp"\
	".\souzu7.bmp"\
	".\souzu8.bmp"\
	".\souzu9.bmp"\
	".\ton.bmp"\
	".\wanzu1.bmp"\
	".\wanzu2.bmp"\
	".\wanzu3.bmp"\
	".\wanzu4.bmp"\
	".\wanzu5.bmp"\
	".\wanzu6.bmp"\
	".\wanzu7.bmp"\
	".\wanzu8.bmp"\
	".\wanzu9.bmp"\
	".\haku.bmp"\
	".\point_1.bmp"\
	".\bitmap1.bmp"\
	".\bmp00001.bmp"\
	".\bmp00002.bmp"\
	".\bmp00003.bmp"\
	".\bmp00004.bmp"\
	".\bmp00005.bmp"\
	".\bmp00006.bmp"\
	".\bmp00007.bmp"\
	".\bmp00008.bmp"\
	

"$(INTDIR)\majan.res" : $(SOURCE) $(DEP_RSC_MAJAN) "$(INTDIR)"
   $(RSC) $(RSC_PROJ) $(SOURCE)


# End Source File
################################################################################
# Begin Source File

SOURCE=.\resource.h

!IF  "$(CFG)" == "majan - Win32 Release"

!ELSEIF  "$(CFG)" == "majan - Win32 Debug"

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\majan.c
DEP_CPP_MAJAN_=\
	".\general.h"\
	

"$(INTDIR)\majan.obj" : $(SOURCE) $(DEP_CPP_MAJAN_) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\combo_gauge.c
DEP_CPP_COMBO=\
	".\general.h"\
	

"$(INTDIR)\combo_gauge.obj" : $(SOURCE) $(DEP_CPP_COMBO) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\general.h

!IF  "$(CFG)" == "majan - Win32 Release"

!ELSEIF  "$(CFG)" == "majan - Win32 Debug"

!ENDIF 

# End Source File
# End Target
# End Project
################################################################################
