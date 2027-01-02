/*
**	The Battle for Middle-earth(tm)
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

// FILE: PorcupineFormationBodyModule.cpp /////////////////////////////////////////////////////////
// Desc:   The body of a pikeman, whose formation hurts those who attack or trample it
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "PorcupineFormationBodyModule.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PorcupineFormationBodyModuleModuleData::PorcupineFormationBodyModuleModuleData()
{
	m_damageWeaponTemplate = NULL;
	m_crushDamageWeaponTemplate = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void PorcupineFormationBodyModuleModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ActiveBodyModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "DamageWeaponTemplate", INI::parseWeaponTemplate, NULL, offsetof( PorcupineFormationBodyModuleModuleData, m_damageWeaponTemplate ) },
		{ "CrushDamageWeaponTemplate", INI::parseWeaponTemplate, NULL, offsetof( PorcupineFormationBodyModuleModuleData, m_crushDamageWeaponTemplate ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PorcupineFormationBodyModule::PorcupineFormationBodyModule( Thing *thing, const ModuleData* moduleData ) :
	ActiveBody( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PorcupineFormationBodyModule::~PorcupineFormationBodyModule( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void PorcupineFormationBodyModule::crc( Xfer *xfer )
{
	ActiveBody::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void PorcupineFormationBodyModule::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	ActiveBody::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void PorcupineFormationBodyModule::loadPostProcess( void )
{
	ActiveBody::loadPostProcess();
}
