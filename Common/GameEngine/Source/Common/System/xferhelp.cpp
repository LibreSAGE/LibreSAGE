/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
**	Copyright 2025 Electronic Arts Inc.
**	Copyright 2026 Stephan Vedder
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

// FILE: xferhelp.cpp /////////////////////////////////////////////////////////////////////////////
// Desc:   The Xfer functions that need the game: they save its types by name or path, so that
//         saves stay valid when the values change. The functions for plain values are in Xfer.cpp.
///////////////////////////////////////////////////////////////////////////////////////////////////

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/BitFlagsIO.h"
#include "Common/GameState.h"
#include "Common/KindOf.h"
#include "Common/Science.h"
#include "Common/Upgrade.h"
#include "Common/Xfer.h"
#include <xfer/XferLoad.h>
#include "Common/xferhelp.h"

// ------------------------------------------------------------------------------------------------
/** Each snapshot that was loaded is processed again when the whole savegame is there */
// ------------------------------------------------------------------------------------------------
void XferLoad::addPostProcessSnapshot( Snapshot *snapshot )
{
	TheGameState->addPostProcessSnapshot( snapshot );
}

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
void xferMapName( Xfer *xfer, AsciiString *mapNameData )
{
	if (xfer->getXferMode() == XFER_SAVE)
	{
		AsciiString tmp = TheGameState->realMapPathToPortableMapPath(*mapNameData);
		xfer->xferAsciiString(&tmp);
	}
	else if (xfer->getXferMode() == XFER_LOAD)
	{
		xfer->xferAsciiString(mapNameData);
		*mapNameData = TheGameState->portableMapPathToRealMapPath(*mapNameData);
	}
}  // end xferAsciiString

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
void xferScienceType( Xfer *xfer, ScienceType *science )
{

	// sanity
	DEBUG_ASSERTCRASH( science != NULL, ("xferScienceType - Invalid parameters\n") );

	AsciiString scienceName;

	if( xfer->getXferMode() == XFER_SAVE )
	{
		// translate to string
		scienceName = TheScienceStore->getInternalNameForScience( *science );

		// write the string
		xfer->xferAsciiString( &scienceName );

	}  // end if, save
	else if( xfer->getXferMode() == XFER_LOAD )
	{
		xfer->xferAsciiString( &scienceName );

		// translate to science
		*science = TheScienceStore->getScienceFromInternalName( scienceName );
		if( *science == SCIENCE_INVALID )
		{

			DEBUG_CRASH(( "xferScienceType - Unknown science '%s'\n", scienceName.str() ));
			throw XFER_UNKNOWN_STRING;

		}  // end if
			
	}  // end else if, load
	else if( xfer->getXferMode() == XFER_CRC )
	{
			xfer->xferUser( science, sizeof( *science ) );

	}  // end else if, crc
	else
	{

		DEBUG_CRASH(( "xferScienceType - Unknown xfer mode '%d'\n", xfer->getXferMode() ));
		throw XFER_MODE_UNKNOWN;

	}  // end else

}  // end xferScienceType

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
void xferScienceVec( Xfer *xfer, ScienceVec *scienceVec )
{

	// sanity
	DEBUG_ASSERTCRASH( scienceVec != NULL, ("xferScienceVec - Invalid parameters\n") );

	// this deserves a version number
	const XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	// count of vector
	UnsignedShort count = scienceVec->size();
	xfer->xferUnsignedShort( &count );

	if( xfer->getXferMode() == XFER_SAVE )
	{
		for( ScienceVec::const_iterator it = scienceVec->begin(); it != scienceVec->end(); ++it )
		{
			ScienceType science = *it;
			xferScienceType( xfer, &science);
		}
	}
	else if( xfer->getXferMode() == XFER_LOAD )
	{
		// vector should be empty at this point
		if( scienceVec->empty() == FALSE )
		{
			// Not worth an assert, since things can give you Sciences on creation.  Just handle it and load.
			scienceVec->clear();

			// Homework for today.  Write 2000 words reconciling "Your code must never crash" with "Intentionally putting crashes in the code".  Fucktard.
//			DEBUG_CRASH(( "xferScienceVec - vector is not empty, but should be\n" ));
//			throw XFER_LIST_NOT_EMPTY;
		}

		for( UnsignedShort i = 0; i < count; ++i )
		{
			ScienceType science;
			xferScienceType( xfer, &science);
			scienceVec->push_back( science );				
		}
			
	}
	else if( xfer->getXferMode() == XFER_CRC )
	{
		for( ScienceVec::const_iterator it = scienceVec->begin(); it != scienceVec->end(); ++it )
		{
			ScienceType science = *it;
			xfer->xferUser( &science, sizeof( ScienceType ) );
		}  // end for, it
	}  // end else if, crc
	else
	{

		DEBUG_CRASH(( "xferScienceVec - Unknown xfer mode '%d'\n", xfer->getXferMode() ));
		throw XFER_MODE_UNKNOWN;

	}  // end else

}  // end xferScienceVec

// ------------------------------------------------------------------------------------------------
/** kind of type, for load/save it is xfered as a string so we can reorder the 
	* kindofs if we like
	* Version Info:
	* 1: Initial version */
// ------------------------------------------------------------------------------------------------
void xferKindOf( Xfer *xfer, KindOfType *kindOfData )
{

	// this deserves a version number
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	// check which type of xfer we're doing
	if( xfer->getXferMode() == XFER_SAVE )
	{

		// save as an ascii string
		AsciiString kindOfName = KindOfMaskType::getNameFromSingleBit(*kindOfData);
		xfer->xferAsciiString( &kindOfName );

	}  // end if, save
	else if( xfer->getXferMode() == XFER_LOAD )
	{
		
		// read ascii string from file
		AsciiString kindOfName;
		xfer->xferAsciiString( &kindOfName );

		// turn kind of name into an enum value
		Int bit = KindOfMaskType::getSingleBitFromName(kindOfName.str());
		if (bit != -1)
			*kindOfData = (KindOfType)bit;
				
	}  // end else if, load
	else if( xfer->getXferMode() == XFER_CRC )
	{

		// just call the xfer implementation on the data values
		xfer->xferUser( kindOfData, sizeof( KindOfType ) );

	}  // end else if, crc
	else
	{

		DEBUG_CRASH(( "xferKindOf - Unknown xfer mode '%d'\n", xfer->getXferMode() ));
		throw XFER_MODE_UNKNOWN;

	}  // end else

}  // end xferKindOf

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
void xferUpgradeMask( Xfer *xfer, UpgradeMaskType *upgradeMaskData )
{

	// this deserves a version number
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	//Kris: The Upgrade system has been converted from Int64 to BitFlags. However because the 
	//names of upgrades are saved to preserve order reassignments (inserting a new upgrade in
	//the INI file will skew the bit values), we must continue saving the names of the upgrades
	//in order to recalculate the actual bit value of said upgrade.
	//---------------------------------------------------------------------------------------------
	//NOTE: The xfer code didn't have to change with the bitset upgrades, because either way, we're 
	//converting data <-> Ascii, so the minor syntax works with the before and after code!

	// check which type of xfer we're doing
	if( xfer->getXferMode() == XFER_SAVE )
	{
		AsciiString upgradeName;

		// count how many bits are set in the mask
		UnsignedShort count = 0;
		UpgradeTemplate *upgradeTemplate;
		for( upgradeTemplate = TheUpgradeCenter->firstUpgradeTemplate(); upgradeTemplate; upgradeTemplate = upgradeTemplate->friend_getNext() )
		{
			// if the mask of this upgrade is set, it counts
			if( upgradeMaskData->testForAll( upgradeTemplate->getUpgradeMask() ) )
			{
				count++;
			}
		}  // end for, upgradeTemplate

		// write the count
		xfer->xferUnsignedShort( &count );

		// write out the upgrades as strings
		for( upgradeTemplate = TheUpgradeCenter->firstUpgradeTemplate(); upgradeTemplate; upgradeTemplate = upgradeTemplate->friend_getNext() )
		{
			// if the mask of this upgrade is set, it counts
			if( upgradeMaskData->testForAll( upgradeTemplate->getUpgradeMask() ) )
			{
				upgradeName = upgradeTemplate->getUpgradeName();
				xfer->xferAsciiString( &upgradeName );
			}  // end if
		}  // end for, upgradeTemplate
	}  // end if, save
	else if( xfer->getXferMode() == XFER_LOAD )
	{
		AsciiString upgradeName;
		const UpgradeTemplate *upgradeTemplate;

		// how many strings are we going to read from the file
		UnsignedShort count;
		xfer->xferUnsignedShort( &count );

		// zero the mask data
		upgradeMaskData->clear();

		// read all the strings and set the mask vaules
		for( UnsignedShort i = 0; i < count; ++i )
		{

			// read the string
			xfer->xferAsciiString( &upgradeName );

			// find this upgrade template
			upgradeTemplate = TheUpgradeCenter->findUpgrade( upgradeName );
			if( upgradeTemplate == NULL )
			{

				DEBUG_CRASH(( "Xfer::xferUpgradeMask - Unknown upgrade '%s'\n", upgradeName.str() ));
				throw XFER_UNKNOWN_STRING;

			}  // end if

			// set the mask data
			upgradeMaskData->set( upgradeTemplate->getUpgradeMask() );

		}  // end for i

	}  // end else if, load
	else if( xfer->getXferMode() == XFER_CRC )
	{

		// just xfer implementation the data itself
		xfer->xferUser( upgradeMaskData, sizeof( UpgradeMaskType ) );

	}  // end else if, crc
	else
	{

		DEBUG_CRASH(( "xferUpgradeMask - Unknown xfer mode '%d'\n", xfer->getXferMode() ));
		throw XFER_MODE_UNKNOWN;

	}  // end else
	
}  // end xferUpgradeMask
