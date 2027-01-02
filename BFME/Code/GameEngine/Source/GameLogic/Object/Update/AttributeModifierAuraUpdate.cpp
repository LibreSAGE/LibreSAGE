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

// FILE: AttributeModifierAuraUpdate.cpp //////////////////////////////////////////////////////////
// Desc:   Gives an attribute modifier to the objects around an object, such as the leadership of a hero
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "AttributeModifierAuraUpdate.h"

// The names of the arrays are guessed.
static const char *TheRequiredConditionNames[] =
{
	"MOUNTED",
	"TAINT",
	"ELVEN_WOOD",

	NULL
};

static const char *TheModifierCategoryNames[] =
{
	"NONE",
	"LEADERSHIP",
	"FORMATION",
	"SPELL",
	"WEAPON",
	"STRUCTURE",
	"LEVEL",

	NULL
};

//-------------------------------------------------------------------------------------------------
/** Replaced by ObjectFilter. The original only prints a warning, too. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseAffectsKindOf( INI *ini, void * /*instance*/, void * /*store*/, const void * /*userData*/ )
{
	DEBUG_LOG(( "[LINE: %d - FILE: '%s'] AffectsKindOf is obsolete, use ObjectFilter\n", ini->getLineNum(), ini->getFilename().str() ));
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AttributeModifierAuraUpdateModuleData::AttributeModifierAuraUpdateModuleData()
{
	m_refreshDelay = 0;
	m_range = 0.0f;
	m_targetEnemy = FALSE;
	m_allowPowerWhenAttacking = TRUE;
	m_startsActive = FALSE;
	m_antiFX = NULL;
	m_affectGood = FALSE;
	m_affectEvil = FALSE;
	m_runWhileDead = FALSE;
	m_allowSelf = FALSE;
	m_maxActiveRank = 0;
	m_requiredConditions = 0;
	m_antiCategory = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AttributeModifierAuraUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "BonusName", INI::parseAsciiString, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_bonusName ) },
		{ "RefreshDelay", INI::parseDurationUnsignedInt, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_refreshDelay ) },
		{ "Range", INI::parseReal, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_range ) },
		{ "TargetEnemy", INI::parseBool, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_targetEnemy ) },
		{ "AllowPowerWhenAttacking", INI::parseBool, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_allowPowerWhenAttacking ) },
		{ "ObjectFilter", INI::parseAsciiStringVector, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_objectFilter ) },
		{ "StartsActive", INI::parseBool, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_startsActive ) },
		{ "AntiFX", INI::parseFXList, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_antiFX ) },
		{ "AffectGood", INI::parseBool, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_affectGood ) },
		{ "AffectEvil", INI::parseBool, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_affectEvil ) },
		{ "RunWhileDead", INI::parseBool, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_runWhileDead ) },
		{ "AllowSelf", INI::parseBool, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_allowSelf ) },
		{ "MaxActiveRank", INI::parseInt, NULL, offsetof( AttributeModifierAuraUpdateModuleData, m_maxActiveRank ) },
		{ "RequiredConditions", INI::parseBitString32, TheRequiredConditionNames, offsetof( AttributeModifierAuraUpdateModuleData, m_requiredConditions ) },
		{ "AntiCategory", INI::parseBitString32, TheModifierCategoryNames, offsetof( AttributeModifierAuraUpdateModuleData, m_antiCategory ) },
		{ "AffectsKindOf", parseAffectsKindOf, NULL, 0 },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( UpgradeMuxData::getFieldParse(), offsetof( AttributeModifierAuraUpdateModuleData, m_upgradeMuxData ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AttributeModifierAuraUpdate::AttributeModifierAuraUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AttributeModifierAuraUpdate::~AttributeModifierAuraUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime AttributeModifierAuraUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AttributeModifierAuraUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AttributeModifierAuraUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AttributeModifierAuraUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
