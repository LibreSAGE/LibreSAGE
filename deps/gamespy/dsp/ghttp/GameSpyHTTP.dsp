# Microsoft Developer Studio Project File - Name="GameSpyHTTP" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=GameSpyHTTP - Win32 Debug
!MESSAGE This is not a valid makefile.
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "GameSpyHTTP - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "GameSpyHTTP - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "GameSpyHTTP - Win32 Internal" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "GameSpyHTTP - Win32 Release"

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
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyHTTP.lib"

!ELSEIF  "$(CFG)" == "GameSpyHTTP - Win32 Debug"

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
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyHTTPDebug.lib"

!ELSEIF  "$(CFG)" == "GameSpyHTTP - Win32 Internal"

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
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyHTTPInternal.lib"

!ENDIF 

# Begin Target

# Name "GameSpyHTTP - Win32 Release"
# Name "GameSpyHTTP - Win32 Debug"
# Name "GameSpyHTTP - Win32 Internal"
# Begin Group "Source Files"

# PROP Default_Filter "c"
# Begin Source File

SOURCE=..\..\src\common\darray.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsassert.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsavailable.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gscore.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gscrypt.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsdebug.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gslargeint.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsmemory.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsplatform.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsplatformsocket.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsplatformthread.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsplatformutil.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsrc4.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gssha1.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsssl.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsstringutil.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\gsxml.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\hashtable.c
# End Source File
# Begin Source File

SOURCE=..\..\src\common\md5c.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttpbuffer.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttpcallbacks.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttpcommon.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttpconnection.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttpencryption.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttpmain.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttppost.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\ghttpprocess.c
# End Source File
# Begin Source File

SOURCE=..\..\src\ghttp\gssoap.c
# End Source File
# End Group
# End Target
# End Project
