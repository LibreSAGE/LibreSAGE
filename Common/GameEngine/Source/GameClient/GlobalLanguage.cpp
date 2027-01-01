/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: GlobalLanguage.cpp /////////////////////////////////////////////////
//-----------------------------------------------------------------------------
//                                                                          
//                       Electronic Arts Pacific.                          
//                                                                          
//                       Confidential Information                           
//                Copyright (C) 2002 - All Rights Reserved                  
//                                                                          
//-----------------------------------------------------------------------------
//
//	created:	Aug 2002
//
//	Filename: 	GlobalLanguage.cpp
//
//	author:		Chris Huybregts
//	
//	purpose:	Contains the member functions for the language munkee
//
//-----------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
// SYSTEM INCLUDES ////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// USER INCLUDES //////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------
#include "PreRTS.h"

#include "Common/INI.h"
#include "Common/Registry.h"
#include "GameClient/GlobalLanguage.h"
#include "Common/FileSystem.h"
#include "Common/File.h"

//-----------------------------------------------------------------------------
// DEFINES ////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------
GlobalLanguage *TheGlobalLanguageData = NULL;				///< The global language singalton

static const FieldParse TheGlobalLanguageDataFieldParseTable[] = 
{
	{ "UnicodeFontName",									INI::parseAsciiString,NULL,									offsetof( GlobalLanguage, m_unicodeFontName ) },
	//{	"UnicodeFontFileName",							INI::parseAsciiString,NULL,									offsetof( GlobalLanguage, m_unicodeFontFileName ) },
	{ "LocalFontFile",										GlobalLanguage::parseFontFileName,					NULL,			0},
	{ "MilitaryCaptionSpeed",						INI::parseInt,					NULL,		offsetof( GlobalLanguage, m_militaryCaptionSpeed ) },
	{ "UseHardWordWrap",						INI::parseBool,					NULL,		offsetof( GlobalLanguage, m_useHardWrap) },
	{ "ResolutionFontAdjustment",						INI::parseReal,					NULL,		offsetof( GlobalLanguage, m_resolutionFontSizeAdjustment) },
	
	{ "CopyrightFont",					GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_copyrightFont ) },
	{ "MessageFont",					GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_messageFont) },					
	{ "MilitaryCaptionTitleFont",		GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_militaryCaptionTitleFont) },
	{ "MilitaryCaptionDelayMS",					INI::parseInt,					NULL,		offsetof( GlobalLanguage, m_militaryCaptionDelayMS ) },
	{ "MilitaryCaptionFont",			GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_militaryCaptionFont) },
	{ "SuperweaponCountdownNormalFont",	GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_superweaponCountdownNormalFont) },
	{ "SuperweaponCountdownReadyFont",	GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_superweaponCountdownReadyFont) },
	{ "NamedTimerCountdownNormalFont",	GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_namedTimerCountdownNormalFont) },
	{ "NamedTimerCountdownReadyFont",	GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_namedTimerCountdownReadyFont) },
	{ "DrawableCaptionFont",			GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_drawableCaptionFont) },
	{ "DefaultWindowFont",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_defaultWindowFont) },
	{ "DefaultDisplayStringFont",		GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_defaultDisplayStringFont) },
	{ "TooltipFontName",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_tooltipFontName) },
	{ "NativeDebugDisplay",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_nativeDebugDisplay) },
	{ "DrawGroupInfoFont",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_drawGroupInfoFont) },
	{ "CreditsTitleFont",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_creditsTitleFont) },
	{ "CreditsMinorTitleFont",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_creditsPositionFont) },
	{ "CreditsNormalFont",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_creditsNormalFont) },

	// The Battle for Middle-earth
	{ "DecimalSeparator",			INI::parseAsciiString,	NULL,	offsetof( GlobalLanguage, m_decimalSeparator ) },
	{ "ThousandSeparator",			INI::parseAsciiString,	NULL,	offsetof( GlobalLanguage, m_thousandSeparator ) },
	{ "TimeMinuteToSecondSeparator",	INI::parseAsciiString,	NULL,	offsetof( GlobalLanguage, m_timeMinuteToSecondSeparator ) },
	{ "AudioLanguage",				INI::parseAsciiString,	NULL,	offsetof( GlobalLanguage, m_audioLanguage ) },
	{ "AudioSubtitleFont",			GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_audioSubtitleFont ) },
	{ "HelpBoxNameFont",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_helpBoxNameFont ) },
	{ "HelpBoxCostFont",				GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_helpBoxCostFont ) },
	{ "HelpBoxShortcutFont",			GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_helpBoxShortcutFont ) },
	{ "HelpBoxDescriptionFont",		GlobalLanguage::parseFontDesc,	NULL,	offsetof( GlobalLanguage, m_helpBoxDescriptionFont ) },

	{ NULL,					NULL,						NULL,						0 }  // keep this last
};

//-----------------------------------------------------------------------------
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------
void INI::parseLanguageDefinition( INI *ini )
{
	if( !TheGlobalLanguageData )
	{
		DEBUG_ASSERTCRASH(TheGlobalLanguageData, ("INI::parseLanguageDefinition - TheGlobalLanguage Data is not around, please create it before trying to parse the ini file."));
		return;
	}  // end if
	// parse the ini weapon definition
	ini->initFromINI( TheGlobalLanguageData, TheGlobalLanguageDataFieldParseTable );
}

GlobalLanguage::GlobalLanguage()
{
	m_unicodeFontName.clear();
	//Added By Sadullah Nader
	//Initializations missing and needed
	m_unicodeFontFileName.clear();
	m_unicodeFontName.clear();
	m_militaryCaptionSpeed = 0;
	m_useHardWrap = FALSE;
	m_resolutionFontSizeAdjustment = 0.7f;
	m_militaryCaptionDelayMS = 750;
	//End Add
}

// Windows only loads fonts from files, but they can also be in an archive, as in The Battle for
// Middle-earth. Like that game, this writes them to temporary files in a folder of their own, which
// has the same name. Only this program can use the fonts.

static const char *const TEMPORARY_FONT_FOLDER = "{70FF7DF1-E69E-47df-9AA6-F062FADD6146}";
static const DWORD PRIVATE_FONT = 0x30;		// FR_PRIVATE | FR_NOT_ENUM

#ifndef AddFontResourceEx
// The headers of Visual C++ 6 only declare these for programs that need Windows 2000 or later
extern "C" __declspec(dllimport) int WINAPI AddFontResourceExA( LPCSTR, DWORD, void * );
extern "C" __declspec(dllimport) BOOL WINAPI RemoveFontResourceExA( LPCSTR, DWORD, void * );
#define AddFontResourceEx AddFontResourceExA
#define RemoveFontResourceEx RemoveFontResourceExA
#endif

static AsciiString getTemporaryFontFolder( void )
{
	char tempPath[ MAX_PATH ];
	AsciiString folder;
	if (GetTempPath( MAX_PATH, tempPath ))
		folder.format( "%s%s", tempPath, TEMPORARY_FONT_FOLDER );
	return folder;
}

/// Write a font file of the game to a temporary file. Returns its path, empty if that fails.
static AsciiString extractFont( const AsciiString& font )
{
	AsciiString folder = getTemporaryFontFolder();
	File *file = folder.isEmpty() ? NULL : TheFileSystem->openFile( font.str(), File::READ | File::BINARY );
	if (file == NULL)
		return AsciiString::TheEmptyString;

	size_t size = file->size();
	char *data = file->readEntireAndClose();

	CreateDirectory( folder.str(), NULL );		// it may exist
	char path[ MAX_PATH ];
	Bool written = FALSE;
	if (data && GetTempFileName( folder.str(), "lrf", 0, path ))
	{
		FILE *output = fopen( path, "wb" );
		if (output)
		{
			written = fwrite( data, 1, size, output ) == size;
			if (fclose( output ) != 0)
				written = FALSE;
		}
		if (!written)
			DeleteFile( path );
	}
	delete [] data;
	return written ? AsciiString( path ) : AsciiString::TheEmptyString;
}

GlobalLanguage::~GlobalLanguage()
{
	for (StringListIt extracted = m_extractedFonts.begin(); extracted != m_extractedFonts.end(); ++extracted)
	{
		RemoveFontResourceEx( extracted->str(), PRIVATE_FONT, NULL );
		DeleteFile( extracted->str() );
	}
	// The Battle for Middle-earth and its sequels use the same folder. It stays if one of them has files there.
	if (!m_extractedFonts.empty())
		RemoveDirectory( getTemporaryFontFolder().str() );

	StringListIt it = m_localFonts.begin();
	while( it != m_localFonts.end())
	{
		AsciiString font = *it;
		RemoveFontResource(font.str());
		//SendMessage( HWND_BROADCAST, WM_FONTCHANGE, 0, 0);
		++it;
	}
}

void GlobalLanguage::init( void ) 
{

	INI ini;
	AsciiString fname;
	fname.format(LANGUAGE_FOLDER "Language.ini", GetRegistryLanguage().str());

	OSVERSIONINFO	osvi;
	osvi.dwOSVersionInfoSize=sizeof(OSVERSIONINFO);

	//GS NOTE: Must call doesFileExist in either case so that NameKeyGenerator will stay in sync
	AsciiString tempName;
	tempName.format(LANGUAGE_FOLDER "Language9x.ini", GetRegistryLanguage().str());
	bool isExist = TheFileSystem->doesFileExist(tempName.str());
	if (GetVersionEx(&osvi)  &&  osvi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS  && isExist)
	{	//check if we're running Win9x variant since they may need different fonts
		fname = tempName;
	}


	ini.load( fname, INI_LOAD_OVERWRITE, NULL );
	StringListIt it = m_localFonts.begin();
	while( it != m_localFonts.end())
	{
		AsciiString font = *it;
		AsciiString extracted = extractFont(font);
		Int added = extracted.isEmpty() ? 0 : AddFontResourceEx(extracted.str(), PRIVATE_FONT, NULL);
		if(added)
			m_extractedFonts.push_back(extracted);
		else
		{
			if(!extracted.isEmpty())
				DeleteFile(extracted.str());
			// Windows also looks outside of the game
			added = AddFontResource(font.str());
		}
		if(added == 0)
		{
			DEBUG_ASSERTCRASH(FALSE,("GlobalLanguage::init Failed to add font %s", font.str()));
		}
		else
		{
			//SendMessage( HWND_BROADCAST, WM_FONTCHANGE, 0, 0);
		}
		++it;
	}

	
}
void GlobalLanguage::reset( void ) {}


void GlobalLanguage::parseFontDesc(INI *ini, void *instance, void *store, const void* userData)
{
	FontDesc *fontDesc = (FontDesc *)store;
	fontDesc->name = ini->getNextQuotedAsciiString();
	fontDesc->size = ini->scanInt(ini->getNextToken());
	fontDesc->bold = ini->scanBool(ini->getNextToken());
}

void GlobalLanguage::parseFontFileName( INI *ini, void * instance, void *store, const void* userData )
{
	GlobalLanguage *monkey = (GlobalLanguage *)instance;
	AsciiString asciiString = ini->getNextAsciiString();
	monkey->m_localFonts.push_front(asciiString);
}	 

Int GlobalLanguage::adjustFontSize(Int theFontSize) 
{
	Real adjustFactor = TheGlobalData->m_xResolution/800.0f;
	adjustFactor = 1.0f + (adjustFactor-1.0f) * m_resolutionFontSizeAdjustment;
	if (adjustFactor<1.0f) adjustFactor = 1.0f;
	if (adjustFactor>2.0f) adjustFactor = 2.0f;
	Int pointSize = REAL_TO_INT_FLOOR(theFontSize*adjustFactor);
	return pointSize;
}

FontDesc::FontDesc(void)
{
	name = "Arial Unicode MS";	///<name of font
	size = 12;			///<point size
	bold = FALSE;			///<is bold?
}
//-----------------------------------------------------------------------------
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

