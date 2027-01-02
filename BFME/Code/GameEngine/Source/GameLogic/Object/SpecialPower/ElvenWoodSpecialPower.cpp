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

// FILE: ElvenWoodSpecialPower.cpp ////////////////////////////////////////////////////////////////
// Desc:   Turns a part of the map into elven wood
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ElvenWoodSpecialPower.h"

//-------------------------------------------------------------------------------------------------
/** <object> <number>. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseElvenWoodObject( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	ElvenWoodObject object;
	object.m_object = ini->getNextToken();
	INI::parseReal( ini, instance, &object.m_value, NULL );
	((std::vector<ElvenWoodObject> *)store)->push_back( object );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ElvenWoodSpecialPowerModuleData::ElvenWoodSpecialPowerModuleData()
{
	m_elvenNumObjects = 0;
	m_elvenWoodRadius = 10.0f;
	m_elvenWoodFX = NULL;
	m_elvenWoodOCL = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ElvenWoodSpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ElvenGroveObject", INI::parseAsciiString, NULL, offsetof( ElvenWoodSpecialPowerModuleData, m_elvenGroveObject ) },
		{ "ElvenNumObjects", INI::parseInt, NULL, offsetof( ElvenWoodSpecialPowerModuleData, m_elvenNumObjects ) },
		{ "ElvenWoodRadius", INI::parseReal, NULL, offsetof( ElvenWoodSpecialPowerModuleData, m_elvenWoodRadius ) },
		{ "ElvenWoodFX", INI::parseFXList, NULL, offsetof( ElvenWoodSpecialPowerModuleData, m_elvenWoodFX ) },
		{ "ElvenWoodOCL", INI::parseObjectCreationList, NULL, offsetof( ElvenWoodSpecialPowerModuleData, m_elvenWoodOCL ) },
		{ "ElvenWoodObject", parseElvenWoodObject, NULL, offsetof( ElvenWoodSpecialPowerModuleData, m_elvenWoodObjects ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ElvenWoodSpecialPower::ElvenWoodSpecialPower( Thing *thing, const ModuleData* moduleData ) :
	SpecialPowerModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ElvenWoodSpecialPower::~ElvenWoodSpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ElvenWoodSpecialPower::crc( Xfer *xfer )
{
	SpecialPowerModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ElvenWoodSpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialPowerModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ElvenWoodSpecialPower::loadPostProcess( void )
{
	SpecialPowerModule::loadPostProcess();
}
