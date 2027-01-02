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

// FILE: ModelConditionSpecialAbilityUpdate.cpp ///////////////////////////////////////////////////
// Desc:   Plays an animation, such as blowing a horn, and may frighten others
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ModelConditionSpecialAbilityUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModelConditionSpecialAbilityUpdateModuleData::ModelConditionSpecialAbilityUpdateModuleData()
{
	m_whichSpecialPower = 1;
	m_generateTerror = FALSE;
	m_generateUncontrollableFear = FALSE;
	m_emotionPulseRadius = 50.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ModelConditionSpecialAbilityUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "WhichSpecialPower", INI::parseInt, NULL, offsetof( ModelConditionSpecialAbilityUpdateModuleData, m_whichSpecialPower ) },
		{ "GenerateTerror", INI::parseBool, NULL, offsetof( ModelConditionSpecialAbilityUpdateModuleData, m_generateTerror ) },
		{ "GenerateUncontrollableFear", INI::parseBool, NULL, offsetof( ModelConditionSpecialAbilityUpdateModuleData, m_generateUncontrollableFear ) },
		{ "EmotionPulseRadius", INI::parseReal, NULL, offsetof( ModelConditionSpecialAbilityUpdateModuleData, m_emotionPulseRadius ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModelConditionSpecialAbilityUpdate::ModelConditionSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModelConditionSpecialAbilityUpdate::~ModelConditionSpecialAbilityUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ModelConditionSpecialAbilityUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ModelConditionSpecialAbilityUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ModelConditionSpecialAbilityUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
