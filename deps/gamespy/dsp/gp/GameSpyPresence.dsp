# Microsoft Developer Studio Project File - Name="GameSpyPresence" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=GameSpyPresence - Win32 Debug
!MESSAGE This is not a valid makefile.
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "GameSpyPresence - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "GameSpyPresence - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "GameSpyPresence - Win32 Internal" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "GameSpyPresence - Win32 Release"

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
# ADD BASE CPP /nologo /G6 /MD /W3 /GX /O2 /I ".." /I "..\..\src\stdint" /D "WIN32" /D "_MBCS" /D "_LIB" /D "GS_PEER" /D "_CRT_SECURE_NO_DEPRECATE" /D "NDEBUG" /FD /c
# ADD CPP /nologo /G6 /MD /W3 /GX /O2 /I ".." /I "..\..\src\stdint" /D "WIN32" /D "_MBCS" /D "_LIB" /D "GS_PEER" /D "_CRT_SECURE_NO_DEPRECATE" /D "NDEBUG" /FD /c
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyPresence.lib"

!ELSEIF  "$(CFG)" == "GameSpyPresence - Win32 Debug"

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
# ADD BASE CPP /nologo /G6 /MDd /W3 /GX /Z7 /Od /I ".." /I "..\..\src\stdint" /D "WIN32" /D "_MBCS" /D "_LIB" /D "GS_PEER" /D "_CRT_SECURE_NO_DEPRECATE" /D "_DEBUG" /D "GSI_COMMON_DEBUG" /FD /GZ /c
# ADD CPP /nologo /G6 /MDd /W3 /GX /Z7 /Od /I ".." /I "..\..\src\stdint" /D "WIN32" /D "_MBCS" /D "_LIB" /D "GS_PEER" /D "_CRT_SECURE_NO_DEPRECATE" /D "_DEBUG" /D "GSI_COMMON_DEBUG" /FD /GZ /c
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyPresenceDebug.lib"

!ELSEIF  "$(CFG)" == "GameSpyPresence - Win32 Internal"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Internal"
# PROP BASE Intermediate_Dir "Internal"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Internal"
# PROP Intermediate_Dir "Internal"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /G6 /MD /W3 /GX /O2 /I ".." /I "..\..\src\stdint" /D "WIN32" /D "_MBCS" /D "_LIB" /D "GS_PEER" /D "_CRT_SECURE_NO_DEPRECATE" /D "NDEBUG" /FD /c
# ADD CPP /nologo /G6 /MD /W3 /GX /O2 /I ".." /I "..\..\src\stdint" /D "WIN32" /D "_MBCS" /D "_LIB" /D "GS_PEER" /D "_CRT_SECURE_NO_DEPRECATE" /D "NDEBUG" /FD /c
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyPresenceInternal.lib"

!ENDIF 

# Begin Target

# Name "GameSpyPresence - Win32 Release"
# Name "GameSpyPresence - Win32 Debug"
# Name "GameSpyPresence - Win32 Internal"
# Begin Group "Source Files"

# PROP Default_Filter "c"
# Begin Source File

SOURCE=..\..\src\gp\gp.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpi.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpibuddy.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpibuffer.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpicallback.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpiconnect.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpiinfo.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpikeys.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpioperation.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpipeer.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpiprofile.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpips3.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpisearch.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpitransfer.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpiunique.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gp\gpiutility.c
# End Source File
# End Group
# End Target
# End Project
