# Microsoft Developer Studio Project File - Name="GameSpyPeer" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=GameSpyPeer - Win32 Debug
!MESSAGE This is not a valid makefile.
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "GameSpyPeer - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "GameSpyPeer - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "GameSpyPeer - Win32 Internal" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "GameSpyPeer - Win32 Release"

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
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyPeer.lib"

!ELSEIF  "$(CFG)" == "GameSpyPeer - Win32 Debug"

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
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyPeerDebug.lib"

!ELSEIF  "$(CFG)" == "GameSpyPeer - Win32 Internal"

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
# ADD LIB32 /nologo /out:"..\..\..\..\Lib\GameSpyPeerInternal.lib"

!ENDIF 

# Begin Target

# Name "GameSpyPeer - Win32 Release"
# Name "GameSpyPeer - Win32 Debug"
# Name "GameSpyPeer - Win32 Internal"
# Begin Group "Source Files"

# PROP Default_Filter "c"
# Begin Source File

SOURCE=..\..\src\peer\peerautomatch.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peercallbacks.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peerglobalcallbacks.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peerhost.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peerkeys.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peermain.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peermangle.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peeroperations.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peerping.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peerplayers.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peerqr.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peerrooms.c
# End Source File
# Begin Source File

SOURCE=..\..\src\peer\peersb.c
# End Source File
# Begin Source File

SOURCE=..\..\src\chat\chatcallbacks.c
# End Source File
# Begin Source File

SOURCE=..\..\src\chat\chatchannel.c
# End Source File
# Begin Source File

SOURCE=..\..\src\chat\chatcrypt.c
# End Source File
# Begin Source File

SOURCE=..\..\src\chat\chathandlers.c
# End Source File
# Begin Source File

SOURCE=..\..\src\chat\chatmain.c
# End Source File
# Begin Source File

SOURCE=..\..\src\chat\chatsocket.c
# End Source File
# Begin Source File

SOURCE=..\..\src\qr2\qr2.c
# End Source File
# Begin Source File

SOURCE=..\..\src\qr2\qr2regkeys.c
# End Source File
# Begin Source File

SOURCE=..\..\src\serverbrowsing\sb_crypt.c
# End Source File
# Begin Source File

SOURCE=..\..\src\serverbrowsing\sb_queryengine.c
# End Source File
# Begin Source File

SOURCE=..\..\src\serverbrowsing\sb_server.c
# End Source File
# Begin Source File

SOURCE=..\..\src\serverbrowsing\sb_serverbrowsing.c
# End Source File
# Begin Source File

SOURCE=..\..\src\serverbrowsing\sb_serverlist.c
# End Source File
# Begin Source File

SOURCE=..\..\src\natneg\natify.c
# End Source File
# Begin Source File

SOURCE=..\..\src\natneg\natneg.c
# End Source File
# Begin Source File

SOURCE=..\..\src\pinger\pingermain.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gsudpengine.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2auth.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2buffer.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2callback.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2connection.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2encode.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2filter.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2main.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2message.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2socket.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gt2\gt2utility.c
# End Source File
# Begin Source File

SOURCE=..\..\src\qr\gqueryreporting.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gcdkey\gcdkeyc.c
# End Source File
# Begin Source File

SOURCE=..\..\src\gcdkey\gcdkeys.c
# End Source File
# End Group
# End Target
# End Project
