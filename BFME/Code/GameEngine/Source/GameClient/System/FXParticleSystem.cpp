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

// FILE: FXParticleSystem.cpp /////////////////////////////////////////////////////////////////////
// Desc:   The particle systems: FXParticleSystem.ini
//
// The modules that are here have no file of their own among the known files of the original.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "FXParticleSystem.h"

#include <ini/INI.h>
#include <ini/INIException.h>

FXParticleSystem::ParticleSystemManager *TheFXParticleSystemManager = NULL;

namespace FXParticleSystem
{

///////////////////////////////////////////////////////////////////////////////////////////////////
// VALUES /////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

static const char *const ParticlePriorityNames[] =
{
	"NONE", "WEAPON_EXPLOSION", "SCORCHMARK", "DUST_TRAIL", "BUILDUP", "DEBRIS_TRAIL", "UNIT_DAMAGE_FX",
	"DEATH_EXPLOSION", "SEMI_CONSTANT", "CONSTANT", "WEAPON_TRAIL", "AREA_EFFECT", "CRITICAL", "ALWAYS_RENDER", NULL
};

const char *const ParticleShaderTypeNames[] =
{
	"NONE", "ADDITIVE", "ADDITIVE_ALPHA_TEST", "ALPHA", "ALPHA_TEST", "MULTIPLY",
	"ADDITIVE_NO_DEPTH_TEST", "ALPHA_NO_DEPTH_TEST", "W3D_DIFFUSE", "W3D_ALPHA", "W3D_EMISSIVE", NULL
};

static const char *const ParticleTypeNames[] =
{
	"NONE", "PARTICLE", "DRAWABLE", "STREAK", "VOLUME_PARTICLE", "SMUDGE", "TERRAIN_PARTICLE", NULL
};

const char *const ParticleRotationTypeNames[] =
{
	"NONE", "ROTATION_OFF", "ROTATE_X", "ROTATE_Y", "ROTATE_Z", "ROTATE_V", NULL
};

///////////////////////////////////////////////////////////////////////////////////////////////////
// MODULES ////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DefaultColorModuleInfo::DefaultColorModuleInfo( void ) :
	m_colorKey(),
	m_colorScale()
{
}

static const FieldParse theDefaultColorModuleInfoFieldParseTable[] =
{
	{ "Color1",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 0 ] ) },
	{ "Color2",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 1 ] ) },
	{ "Color3",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 2 ] ) },
	{ "Color4",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 3 ] ) },
	{ "Color5",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 4 ] ) },
	{ "Color6",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 5 ] ) },
	{ "Color7",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 6 ] ) },
	{ "Color8",	DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe,	NULL,	offsetof( DefaultColorModuleInfo, m_colorKey[ 7 ] ) },
	{ "ColorScale",	INI::parseGameClientRandomVariable,	NULL,	offsetof( DefaultColorModuleInfo, m_colorScale ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
/** The format is "FIELD = R:r G:g B:b frame". */
//-------------------------------------------------------------------------------------------------
/*static*/ void DefaultModuleTemplate<CAT_COLOR>::parseRGBColorKeyframe( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	RGBColorKeyframe *key = static_cast<RGBColorKeyframe *>( store );

	INI::parseRGBColor( ini, instance, &key->color, NULL );
	INI::parseUnsignedInt( ini, instance, &key->frame, NULL );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DefaultModuleTemplate<CAT_COLOR>::parse( INI *ini )
{
	ini->initFromINI( static_cast<DefaultColorModuleInfo *>( this ), theDefaultColorModuleInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DefaultAlphaModuleInfo::DefaultAlphaModuleInfo( void ) :
	m_alphaKey()
{
}

static const FieldParse theDefaultAlphaModuleInfoFieldParseTable[] =
{
	{ "Alpha1",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 0 ] ) },
	{ "Alpha2",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 1 ] ) },
	{ "Alpha3",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 2 ] ) },
	{ "Alpha4",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 3 ] ) },
	{ "Alpha5",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 4 ] ) },
	{ "Alpha6",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 5 ] ) },
	{ "Alpha7",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 6 ] ) },
	{ "Alpha8",	DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe,	NULL,	offsetof( DefaultAlphaModuleInfo, m_alphaKey[ 7 ] ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
/** The format is "FIELD = low high frame". */
//-------------------------------------------------------------------------------------------------
/*static*/ void DefaultModuleTemplate<CAT_ALPHA>::parseRandomKeyframe( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	RandomAlphaKeyframe *key = static_cast<RandomAlphaKeyframe *>( store );

	Real low = INI::scanReal( ini->getNextToken() );
	Real high = INI::scanReal( ini->getNextToken() );
	key->var.setRange( low, high );
	key->frame = INI::scanUnsignedInt( ini->getNextToken() );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DefaultModuleTemplate<CAT_ALPHA>::parse( INI *ini )
{
	ini->initFromINI( static_cast<DefaultAlphaModuleInfo *>( this ), theDefaultAlphaModuleInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DefaultUpdateModuleInfo::DefaultUpdateModuleInfo( void ) :
	m_sizeRate(),
	m_sizeRateDamping(),
	m_angleZ(),
	m_angularRateZ(),
	m_angularDamping(),
	m_rotation(ROTATION_OFF)
{
}

static const FieldParse theDefaultUpdateModuleInfoFieldParseTable[] =
{
	{ "SizeRate",	INI::parseGameClientRandomVariable,	NULL,	offsetof( DefaultUpdateModuleInfo, m_sizeRate ) },
	{ "SizeRateDamping",	INI::parseGameClientRandomVariable,	NULL,	offsetof( DefaultUpdateModuleInfo, m_sizeRateDamping ) },
	{ "AngleZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( DefaultUpdateModuleInfo, m_angleZ ) },
	{ "AngularRateZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( DefaultUpdateModuleInfo, m_angularRateZ ) },
	{ "AngularDamping",	INI::parseGameClientRandomVariable,	NULL,	offsetof( DefaultUpdateModuleInfo, m_angularDamping ) },
	{ "Rotation",	INI::parseIndexList,	ParticleRotationTypeNames,	offsetof( DefaultUpdateModuleInfo, m_rotation ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DefaultModuleTemplate<CAT_UPDATE>::parse( INI *ini )
{
	ini->initFromINI( static_cast<DefaultUpdateModuleInfo *>( this ), theDefaultUpdateModuleInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RenderObjectUpdateModuleInfo::RenderObjectUpdateModuleInfo( void ) :
	m_startSizeX(),
	m_startSizeY(),
	m_startSizeZ(),
	m_sizeRateX(),
	m_sizeRateY(),
	m_sizeRateZ(),
	m_sizeDampingX(),
	m_sizeDampingY(),
	m_sizeDampingZ(),
	m_angleZ(),
	m_angularRateZ(),
	m_angularDamping(),
	m_rotation(ROTATION_OFF)
{
}

static const FieldParse theRenderObjectUpdateModuleInfoFieldParseTable[] =
{
	{ "StartSizeX",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_startSizeX ) },
	{ "StartSizeY",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_startSizeY ) },
	{ "StartSizeZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_startSizeZ ) },
	{ "SizeRateX",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_sizeRateX ) },
	{ "SizeRateY",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_sizeRateY ) },
	{ "SizeRateZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_sizeRateZ ) },
	{ "SizeDampingX",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_sizeDampingX ) },
	{ "SizeDampingY",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_sizeDampingY ) },
	{ "SizeDampingZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_sizeDampingZ ) },
	{ "AngleZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_angleZ ) },
	{ "AngularRateZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_angularRateZ ) },
	{ "AngularDamping",	INI::parseGameClientRandomVariable,	NULL,	offsetof( RenderObjectUpdateModuleInfo, m_angularDamping ) },
	{ "Rotation",	INI::parseIndexList,	ParticleRotationTypeNames,	offsetof( RenderObjectUpdateModuleInfo, m_rotation ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RenderObjectUpdateModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<RenderObjectUpdateModuleInfo *>( this ), theRenderObjectUpdateModuleInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DefaultPhysicsModuleInfo::DefaultPhysicsModuleInfo( void ) :
	m_gravity(0.0f),
	m_velocityDamping()
{
	m_driftVelocity.zero();
}

static const FieldParse theDefaultPhysicsModuleInfoFieldParseTable[] =
{
	{ "Gravity",	INI::parseReal,	NULL,	offsetof( DefaultPhysicsModuleInfo, m_gravity ) },
	{ "VelocityDamping",	INI::parseGameClientRandomVariable,	NULL,	offsetof( DefaultPhysicsModuleInfo, m_velocityDamping ) },
	{ "DriftVelocity",	INI::parseCoord3D,	NULL,	offsetof( DefaultPhysicsModuleInfo, m_driftVelocity ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DefaultModuleTemplate<CAT_PHYSICS>::parse( INI *ini )
{
	ini->initFromINI( static_cast<DefaultPhysicsModuleInfo *>( this ), theDefaultPhysicsModuleInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
OrthoEmissionVelocityInfo::OrthoEmissionVelocityInfo( void ) :
	m_x(),
	m_y(),
	m_z()
{
}

static const FieldParse theOrthoEmissionVelocityInfoFieldParseTable[] =
{
	{ "X",	INI::parseGameClientRandomVariable,	NULL,	offsetof( OrthoEmissionVelocityInfo, m_x ) },
	{ "Y",	INI::parseGameClientRandomVariable,	NULL,	offsetof( OrthoEmissionVelocityInfo, m_y ) },
	{ "Z",	INI::parseGameClientRandomVariable,	NULL,	offsetof( OrthoEmissionVelocityInfo, m_z ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void OrthoEmissionVelocityModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<OrthoEmissionVelocityInfo *>( this ), theOrthoEmissionVelocityInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SphericalEmissionVelocityInfo::SphericalEmissionVelocityInfo( void ) :
	m_speed()
{
}

static const FieldParse theSphericalEmissionVelocityInfoFieldParseTable[] =
{
	{ "Speed",	INI::parseGameClientRandomVariable,	NULL,	offsetof( SphericalEmissionVelocityInfo, m_speed ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SphericalEmissionVelocityModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<SphericalEmissionVelocityInfo *>( this ), theSphericalEmissionVelocityInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
OutwardEmissionVelocityInfo::OutwardEmissionVelocityInfo( void ) :
	m_speed(),
	m_otherSpeed()
{
}

static const FieldParse theOutwardEmissionVelocityInfoFieldParseTable[] =
{
	{ "Speed",	INI::parseGameClientRandomVariable,	NULL,	offsetof( OutwardEmissionVelocityInfo, m_speed ) },
	{ "OtherSpeed",	INI::parseGameClientRandomVariable,	NULL,	offsetof( OutwardEmissionVelocityInfo, m_otherSpeed ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void OutwardEmissionVelocityModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<OutwardEmissionVelocityInfo *>( this ), theOutwardEmissionVelocityInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LightningEmissionInfo::LightningEmissionInfo( void ) :
	m_amplitude1(),
	m_frequency1(),
	m_phase1(),
	m_amplitude2(),
	m_frequency2(),
	m_phase2(),
	m_amplitude3(),
	m_frequency3(),
	m_phase3()
{
	m_startPoint.zero();
	m_endPoint.zero();
}

static const FieldParse theLightningEmissionInfoFieldParseTable[] =
{
	{ "StartPoint",	INI::parseCoord3D,	NULL,	offsetof( LightningEmissionInfo, m_startPoint ) },
	{ "EndPoint",	INI::parseCoord3D,	NULL,	offsetof( LightningEmissionInfo, m_endPoint ) },
	{ "Amplitude1",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_amplitude1 ) },
	{ "Frequency1",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_frequency1 ) },
	{ "Phase1",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_phase1 ) },
	{ "Amplitude2",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_amplitude2 ) },
	{ "Frequency2",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_frequency2 ) },
	{ "Phase2",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_phase2 ) },
	{ "Amplitude3",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_amplitude3 ) },
	{ "Frequency3",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_frequency3 ) },
	{ "Phase3",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningEmissionInfo, m_phase3 ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LightningEmissionModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<LightningEmissionInfo *>( this ), theLightningEmissionInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RenderObjectDrawModuleInfo::RenderObjectDrawModuleInfo( void ) :
	m_sinkOnTerrainCollision(FALSE),
	m_sinkRate(0.0f),
	m_multiRenderObjects(FALSE)
{
	for (Int i = 0; i < MAX_RENDER_GROUPS; ++i)
	{
		m_renderGroups[ i ].m_numObjects = 0;
		m_renderGroups[ i ].m_percent = 0.0f;
		m_renderGroups[ i ].m_shader = W3D_DIFFUSE;
	}
}

static const FieldParse theRenderObjectDrawModuleInfoFieldParseTable[] =
{
	{ "MultiRenderObjects",	INI::parseBool,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_multiRenderObjects ) },
	{ "RenderGroup1",	INI::parseAsciiString,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 0 ].m_name ) },
	{ "NumObjects1",	INI::parseInt,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 0 ].m_numObjects ) },
	{ "Percent1",	INI::parseReal,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 0 ].m_percent ) },
	{ "Shader1",	INI::parseIndexList,	ParticleShaderTypeNames,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 0 ].m_shader ) },
	{ "RenderGroup2",	INI::parseAsciiString,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 1 ].m_name ) },
	{ "NumObjects2",	INI::parseInt,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 1 ].m_numObjects ) },
	{ "Percent2",	INI::parseReal,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 1 ].m_percent ) },
	{ "Shader2",	INI::parseIndexList,	ParticleShaderTypeNames,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 1 ].m_shader ) },
	{ "RenderGroup3",	INI::parseAsciiString,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 2 ].m_name ) },
	{ "NumObjects3",	INI::parseInt,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 2 ].m_numObjects ) },
	{ "Percent3",	INI::parseReal,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 2 ].m_percent ) },
	{ "Shader3",	INI::parseIndexList,	ParticleShaderTypeNames,	offsetof( RenderObjectDrawModuleInfo, m_renderGroups[ 2 ].m_shader ) },
	{ "SinkOnTerrainCollision",	INI::parseBool,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_sinkOnTerrainCollision ) },
	{ "SinkRate",	INI::parseReal,	NULL,	offsetof( RenderObjectDrawModuleInfo, m_sinkRate ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RenderObjectDrawModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<RenderObjectDrawModuleInfo *>( this ), theRenderObjectDrawModuleInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LifeEventModuleInfo::LifeEventModuleInfo( void ) :
	m_eventTime()
{
}

static const FieldParse theLifeEventModuleInfoFieldParseTable[] =
{
	{ "PerParticle",	INI::parseBool,	NULL,	offsetof( LifeEventModuleInfo, m_perParticle ) },
	{ "KillAfterEvent",	INI::parseBool,	NULL,	offsetof( LifeEventModuleInfo, m_killAfterEvent ) },
	{ "EventFX",	LifeEventModuleTemplate::parseEventFXListName,	NULL,	offsetof( LifeEventModuleInfo, m_eventFXName ) },
	{ "EventTime",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LifeEventModuleInfo, m_eventTime ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
/** FXList.ini is read after the particle systems, so this keeps only the name. */
//-------------------------------------------------------------------------------------------------
/*static*/ void LifeEventModuleTemplate::parseEventFXListName( INI *ini, void *instance, void *store, const void *userData )
{
	INI::parseAsciiString( ini, instance, store, userData );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LifeEventModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<LifeEventModuleInfo *>( this ), theLifeEventModuleInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
TerrainCollisionModuleInfo::TerrainCollisionModuleInfo( void ) :
	m_heightOffset(),
	m_orientFXToTerrain(FALSE)
{
}

static const FieldParse theTerrainCollisionModuleInfoFieldParseTable[] =
{
	{ "PerParticle",	INI::parseBool,	NULL,	offsetof( TerrainCollisionModuleInfo, m_perParticle ) },
	{ "KillAfterEvent",	INI::parseBool,	NULL,	offsetof( TerrainCollisionModuleInfo, m_killAfterEvent ) },
	{ "EventFX",	TerrainCollisionModuleTemplate::parseEventFXListName,	NULL,	offsetof( TerrainCollisionModuleInfo, m_eventFXName ) },
	{ "HeightOffset",	INI::parseGameClientRandomVariable,	NULL,	offsetof( TerrainCollisionModuleInfo, m_heightOffset ) },
	{ "OrientFXToTerrain",	INI::parseBool,	NULL,	offsetof( TerrainCollisionModuleInfo, m_orientFXToTerrain ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
/** FXList.ini is read after the particle systems, so this keeps only the name. */
//-------------------------------------------------------------------------------------------------
/*static*/ void TerrainCollisionModuleTemplate::parseEventFXListName( INI *ini, void *instance, void *store, const void *userData )
{
	INI::parseAsciiString( ini, instance, store, userData );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void TerrainCollisionModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<TerrainCollisionModuleInfo *>( this ), theTerrainCollisionModuleInfoFieldParseTable );
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// ParticleSystemTemplate /////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ParticleSystemInfo::ParticleSystemInfo( void ) :
	m_priority(PARTICLE_PRIORITY_LOWEST),
	m_isOneShot(FALSE),
	m_shaderType(ADDITIVE),
	m_particleType(PARTICLE),
	m_lifetime(),
	m_systemLifetime(0),
	m_sortLevel(0),
	m_startSize(),
	m_startSizeRate(),
	m_burstDelay(),
	m_burstCount(),
	m_initialDelay(),
	m_isGroundAligned(FALSE),
	m_isEmitAboveGroundOnly(FALSE),
	m_isParticleUpTowardsEmitter(FALSE),
	m_useMaximumHeight(FALSE)
{
	m_slavePosOffset.zero();
}

static const FieldParse theParticleSystemInfoFieldParseTable[] =
{
	{ "Priority",	INI::parseIndexList,	ParticlePriorityNames,	offsetof( ParticleSystemInfo, m_priority ) },
	{ "IsOneShot",	INI::parseBool,	NULL,	offsetof( ParticleSystemInfo, m_isOneShot ) },
	{ "Shader",	INI::parseIndexList,	ParticleShaderTypeNames,	offsetof( ParticleSystemInfo, m_shaderType ) },
	{ "Type",	INI::parseIndexList,	ParticleTypeNames,	offsetof( ParticleSystemInfo, m_particleType ) },
	{ "ParticleName",	INI::parseAsciiString,	NULL,	offsetof( ParticleSystemInfo, m_particleTypeName ) },
	{ "SlaveSystem",	INI::parseAsciiString,	NULL,	offsetof( ParticleSystemInfo, m_slaveSystemName ) },
	{ "SlavePosOffset",	INI::parseCoord3D,	NULL,	offsetof( ParticleSystemInfo, m_slavePosOffset ) },
	{ "PerParticleAttachedSystem",	INI::parseAsciiString,	NULL,	offsetof( ParticleSystemInfo, m_attachedSystemName ) },
	{ "Lifetime",	INI::parseGameClientRandomVariable,	NULL,	offsetof( ParticleSystemInfo, m_lifetime ) },
	{ "SystemLifetime",	INI::parseUnsignedInt,	NULL,	offsetof( ParticleSystemInfo, m_systemLifetime ) },
	{ "SortLevel",	INI::parseUnsignedInt,	NULL,	offsetof( ParticleSystemInfo, m_sortLevel ) },
	{ "Size",	INI::parseGameClientRandomVariable,	NULL,	offsetof( ParticleSystemInfo, m_startSize ) },
	{ "StartSizeRate",	INI::parseGameClientRandomVariable,	NULL,	offsetof( ParticleSystemInfo, m_startSizeRate ) },
	{ "BurstDelay",	INI::parseGameClientRandomVariable,	NULL,	offsetof( ParticleSystemInfo, m_burstDelay ) },
	{ "BurstCount",	INI::parseGameClientRandomVariable,	NULL,	offsetof( ParticleSystemInfo, m_burstCount ) },
	{ "InitialDelay",	INI::parseGameClientRandomVariable,	NULL,	offsetof( ParticleSystemInfo, m_initialDelay ) },
	{ "IsGroundAligned",	INI::parseBool,	NULL,	offsetof( ParticleSystemInfo, m_isGroundAligned ) },
	{ "IsEmitAboveGroundOnly",	INI::parseBool,	NULL,	offsetof( ParticleSystemInfo, m_isEmitAboveGroundOnly ) },
	{ "IsParticleUpTowardsEmitter",	INI::parseBool,	NULL,	offsetof( ParticleSystemInfo, m_isParticleUpTowardsEmitter ) },
	{ "UseMaximumHeight",	INI::parseBool,	NULL,	offsetof( ParticleSystemInfo, m_useMaximumHeight ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ParticleSystemTemplate::ParticleSystemTemplate( const AsciiString& name ) :
	m_name(name),
	m_color(NULL),
	m_alpha(NULL),
	m_update(NULL),
	m_physics(NULL),
	m_emissionVelocity(NULL),
	m_emissionVolume(NULL),
	m_draw(NULL),
	m_wind(NULL)
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ParticleSystemTemplate::~ParticleSystemTemplate()
{
	clear();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ParticleSystemTemplate::clear( void )
{
	static_cast<ParticleSystemInfo&>( *this ) = ParticleSystemInfo();

	delete m_color;
	m_color = NULL;
	delete m_alpha;
	m_alpha = NULL;
	delete m_update;
	m_update = NULL;
	delete m_physics;
	m_physics = NULL;
	delete m_emissionVelocity;
	m_emissionVelocity = NULL;
	delete m_emissionVolume;
	m_emissionVolume = NULL;
	delete m_draw;
	m_draw = NULL;
	delete m_wind;
	m_wind = NULL;

	for (size_t i = 0; i < m_events.size(); ++i)
		delete m_events[ i ];
	m_events.clear();
}

//-------------------------------------------------------------------------------------------------
/** Create the module that the INI file names, and read its values up to its End */
//-------------------------------------------------------------------------------------------------
template <ModuleCategory CATEGORY> static CategoryModuleTemplate<CATEGORY> *createModuleTemplate( INI *ini )
{
	const char *key = ini->getNextToken();
	for (const CategoryModuleClass<CATEGORY> *moduleClass = CategoryModuleClass<CATEGORY>::getFirst(); moduleClass; moduleClass = moduleClass->getNext())
	{
		if (strcmp( moduleClass->getKey(), key ) == 0)
			return moduleClass->createTemplate( ini );
	}

	DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] Unknown %s module '%s'\n", ini->getLineNum(), ini->getFilename().str(), GetName( CATEGORY ), key ));
	throw INI_INVALID_DATA;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
template <ModuleCategory CATEGORY> /*static*/ void ParticleSystemTemplate::parseModule( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	CategoryModuleTemplate<CATEGORY> **slot = static_cast<CategoryModuleTemplate<CATEGORY> **>( store );

	CategoryModuleTemplate<CATEGORY> *moduleTemplate = createModuleTemplate<CATEGORY>( ini );
	delete *slot;
	*slot = moduleTemplate;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
/*static*/ void ParticleSystemTemplate::parseEvent( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	static_cast<ParticleSystemTemplate *>( instance )->m_events.push_back( createModuleTemplate<CAT_EVENT>( ini ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
/*static*/ void ParticleSystemTemplate::parse( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	ParticleSystemInfo *info = static_cast<ParticleSystemTemplate *>( instance );
	ini->initFromINI( info, theParticleSystemInfoFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ParticleSystemTemplate::parseDefinition( INI *ini )
{
	static const FieldParse theFieldParseTable[] =
	{
		{ "System",	ParticleSystemTemplate::parse,	NULL,	0 },
		{ GetKey( CAT_COLOR ),	parseModule<CAT_COLOR>,	NULL,	offsetof( ParticleSystemTemplate, m_color ) },
		{ GetKey( CAT_ALPHA ),	parseModule<CAT_ALPHA>,	NULL,	offsetof( ParticleSystemTemplate, m_alpha ) },
		{ GetKey( CAT_UPDATE ),	parseModule<CAT_UPDATE>,	NULL,	offsetof( ParticleSystemTemplate, m_update ) },
		{ GetKey( CAT_PHYSICS ),	parseModule<CAT_PHYSICS>,	NULL,	offsetof( ParticleSystemTemplate, m_physics ) },
		{ GetKey( CAT_EMISSION_VELOCITY ),	parseModule<CAT_EMISSION_VELOCITY>,	NULL,	offsetof( ParticleSystemTemplate, m_emissionVelocity ) },
		{ GetKey( CAT_EMISSION_VOLUME ),	parseModule<CAT_EMISSION_VOLUME>,	NULL,	offsetof( ParticleSystemTemplate, m_emissionVolume ) },
		{ GetKey( CAT_DRAW ),	parseModule<CAT_DRAW>,	NULL,	offsetof( ParticleSystemTemplate, m_draw ) },
		{ GetKey( CAT_WIND ),	parseModule<CAT_WIND>,	NULL,	offsetof( ParticleSystemTemplate, m_wind ) },
		{ GetKey( CAT_EVENT ),	parseEvent,	NULL,	0 },
		{ NULL,	NULL,	NULL,	0 }
	};

	clear();
	ini->initFromINI( this, theFieldParseTable );
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// ParticleSystemManager //////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

static BlockParse theParticleSystemBlocks[] =
{
	{ NULL, "FXParticleSystem",	ParticleSystemManager::parseParticleSystemDefinition },
	{ NULL, NULL, NULL }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ParticleSystemManager::~ParticleSystemManager()
{
	for (TemplateMap::iterator it = m_templateMap.begin(); it != m_templateMap.end(); ++it)
		delete it->second;
}

//-------------------------------------------------------------------------------------------------
/** SubsystemLegend.ini says which files are read after this */
//-------------------------------------------------------------------------------------------------
void ParticleSystemManager::init( void )
{
	staticInitModules();
	registerBlockParses( theParticleSystemBlocks );
}

//-------------------------------------------------------------------------------------------------
/** Make the modules known. The objects that describe them are here and not beside the modules,
	* because the linker drops files of a library that nothing refers to. */
//-------------------------------------------------------------------------------------------------
/*static*/ void ParticleSystemManager::staticInitModules( void )
{
	static ConcreteModuleClass< CAT_COLOR, DefaultModuleTemplate<CAT_COLOR> > defaultColor( "DefaultColor" );
	static ConcreteModuleClass< CAT_ALPHA, DefaultModuleTemplate<CAT_ALPHA> > defaultAlpha( "DefaultAlpha" );
	static ConcreteModuleClass< CAT_UPDATE, DefaultModuleTemplate<CAT_UPDATE> > defaultUpdate( "DefaultUpdate" );
	static ConcreteModuleClass< CAT_UPDATE, RenderObjectUpdateModuleTemplate > renderObjectUpdate( "RenderObjectUpdate" );
	static ConcreteModuleClass< CAT_PHYSICS, DefaultModuleTemplate<CAT_PHYSICS> > defaultPhysics( "DefaultPhysics" );
	static ConcreteModuleClass< CAT_EMISSION_VELOCITY, OrthoEmissionVelocityModuleTemplate > orthoEmissionVelocity( "OrthoEmissionVelocity" );
	static ConcreteModuleClass< CAT_EMISSION_VELOCITY, SphericalEmissionVelocityModuleTemplate > sphericalEmissionVelocity( "SphericalEmissionVelocity" );
	static ConcreteModuleClass< CAT_EMISSION_VELOCITY, HemisphericalEmissionVelocityModuleTemplate > hemisphericalEmissionVelocity( "HemisphericalEmissionVelocity" );
	static ConcreteModuleClass< CAT_EMISSION_VELOCITY, CylindricalEmissionVelocityModuleTemplate > cylindricalEmissionVelocity( "CylindricalEmissionVelocity" );
	static ConcreteModuleClass< CAT_EMISSION_VELOCITY, OutwardEmissionVelocityModuleTemplate > outwardEmissionVelocity( "OutwardEmissionVelocity" );
	static ConcreteModuleClass< CAT_EMISSION_VOLUME, PointEmissionVolumeModuleTemplate > pointEmissionVolume( "PointEmissionVolume" );
	static ConcreteModuleClass< CAT_EMISSION_VOLUME, LineEmissionVolumeModuleTemplate > lineEmissionVolume( "LineEmissionVolume" );
	static ConcreteModuleClass< CAT_EMISSION_VOLUME, BoxEmissionVolumeModuleTemplate > boxEmissionVolume( "BoxEmissionVolume" );
	static ConcreteModuleClass< CAT_EMISSION_VOLUME, SphereEmissionVolumeModuleTemplate > sphereEmissionVolume( "SphereEmissionVolume" );
	static ConcreteModuleClass< CAT_EMISSION_VOLUME, CylinderEmissionVolumeModuleTemplate > cylinderEmissionVolume( "CylinderEmissionVolume" );
	static ConcreteModuleClass< CAT_EMISSION_VOLUME, LightningEmissionModuleTemplate > lightningEmission( "LightningEmission" );
	static ConcreteModuleClass< CAT_DRAW, DefaultModuleTemplate<CAT_DRAW> > defaultDraw( "DefaultDraw" );
	static ConcreteModuleClass< CAT_DRAW, ButterflyDrawModuleTemplate > butterflyDraw( "ButterflyDraw" );
	static ConcreteModuleClass< CAT_DRAW, LightningDrawModuleTemplate > lightningDraw( "LightningDraw" );
	static ConcreteModuleClass< CAT_DRAW, QuadDrawModuleTemplate > quadDraw( "QuadDraw" );
	static ConcreteModuleClass< CAT_DRAW, RenderObjectDrawModuleTemplate > renderObjectDraw( "RenderObjectDraw" );
	static ConcreteModuleClass< CAT_DRAW, StreakDrawModuleTemplate > streakDraw( "StreakDraw" );
	static ConcreteModuleClass< CAT_WIND, DefaultModuleTemplate<CAT_WIND> > defaultWind( "DefaultWind" );
	static ConcreteModuleClass< CAT_EVENT, LifeEventModuleTemplate > lifeEvent( "LifeEvent" );
	static ConcreteModuleClass< CAT_EVENT, TerrainCollisionModuleTemplate > terrainCollision( "TerrainCollision" );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const ParticleSystemTemplate *ParticleSystemManager::findTemplate( const AsciiString& name ) const
{
	TemplateMap::const_iterator it = m_templateMap.find( name );
	return it != m_templateMap.end() ? it->second : NULL;
}

//-------------------------------------------------------------------------------------------------
/** The template with this name, a new one if there is none */
//-------------------------------------------------------------------------------------------------
ParticleSystemTemplate *ParticleSystemManager::newTemplate( const AsciiString& name )
{
	ParticleSystemTemplate *&sysTemplate = m_templateMap[ name ];
	if (sysTemplate == NULL)
		sysTemplate = NEW ParticleSystemTemplate( name );
	return sysTemplate;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
/*static*/ void ParticleSystemManager::parseParticleSystemDefinition( INI *ini )
{
	AsciiString name( ini->getNextToken() );
	TheFXParticleSystemManager->newTemplate( name )->parseDefinition( ini );
}

} // namespace FXParticleSystem
