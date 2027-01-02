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

// FILE: GeometryUpgrade.h ////////////////////////////////////////////////////////////////////////
// Desc:   Changes the collision shapes of an object, such as those of a gate or a wall
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GEOMETRYUPGRADE_H_
#define _GEOMETRYUPGRADE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpgradeModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class GeometryUpgradeModuleData : public UpgradeModuleData
{
public:
	std::vector<AsciiString> m_showGeometry;	///< names of the shapes
	std::vector<AsciiString> m_hideGeometry;
	AsciiString m_wallBoundsMesh;
	AsciiString m_rampMesh1;
	AsciiString m_rampMesh2;

	GeometryUpgradeModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: the shapes stay as they are */
//-------------------------------------------------------------------------------------------------
class GeometryUpgrade : public UpgradeModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GeometryUpgrade, "GeometryUpgrade" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( GeometryUpgrade, GeometryUpgradeModuleData )

public:

	GeometryUpgrade( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

protected:

	virtual void upgradeImplementation( void );		///< Here's the actual work of Upgrading
	virtual Bool isSubObjectsUpgrade() { return false; }
};

#endif // _GEOMETRYUPGRADE_H_
