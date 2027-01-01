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

// FILE: INIEnvironment.cpp ///////////////////////////////////////////////////////////////////////
// Desc:   Parsing of Environment.ini: the sets of sky textures, and the glow, ring, fire and cloud
//         effects.
//
// The blocks, the fields, their types and order are those of the original. The names of the
// structures and of their members are not known, and neither is the header that they were in.
// Nothing uses the values yet.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include <ini/INI.h>

#include "GameClient/ClientRandomValue.h"
#include "GameClient/Color.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

/// The textures of a sky, without the ground
struct SkyboxTextureSet
{
	AsciiString m_name;
	AsciiString m_skyboxTextureN;
	AsciiString m_skyboxTextureE;
	AsciiString m_skyboxTextureS;
	AsciiString m_skyboxTextureW;
	AsciiString m_skyboxTextureT;
};

static const FieldParse theSkyboxTextureSetFieldParseTable[] =
{
	{ "SkyboxTextureN",	INI::parseAsciiString,	NULL, offsetof( SkyboxTextureSet, m_skyboxTextureN ) },
	{ "SkyboxTextureE",	INI::parseAsciiString,	NULL, offsetof( SkyboxTextureSet, m_skyboxTextureE ) },
	{ "SkyboxTextureS",	INI::parseAsciiString,	NULL, offsetof( SkyboxTextureSet, m_skyboxTextureS ) },
	{ "SkyboxTextureW",	INI::parseAsciiString,	NULL, offsetof( SkyboxTextureSet, m_skyboxTextureW ) },
	{ "SkyboxTextureT",	INI::parseAsciiString,	NULL, offsetof( SkyboxTextureSet, m_skyboxTextureT ) },
	{ NULL,	NULL,	NULL, 0 }
};

/// The glow of bright parts of the picture
struct GlowEffectSettings
{
	GlowEffectSettings();

	Bool m_glowEnabled;
	Int m_glowDiameter;
	Real m_glowIntensity;
	Int m_glowTextureWidth;
	Real m_radiusScale1;
	Real m_amplitude1;
	Real m_radiusScale2;
	Real m_amplitude2;
	Bool m_terrainGlow;
	Bool m_multipassGlowEnabled;
};

GlowEffectSettings::GlowEffectSettings()
{
	m_glowEnabled = FALSE;
	m_glowDiameter = 0;
	m_glowIntensity = 0.0f;
	m_glowTextureWidth = 0;
	m_radiusScale1 = 0.0f;
	m_amplitude1 = 0.0f;
	m_radiusScale2 = 0.0f;
	m_amplitude2 = 0.0f;
	m_terrainGlow = FALSE;
	m_multipassGlowEnabled = FALSE;
}

static const FieldParse theGlowEffectSettingsFieldParseTable[] =
{
	{ "GlowEnabled",									INI::parseBool,													NULL, offsetof( GlowEffectSettings, m_glowEnabled ) },
	{ "GlowDiameter",								INI::parseInt,													NULL, offsetof( GlowEffectSettings, m_glowDiameter ) },
	{ "GlowIntensity",								INI::parseReal,													NULL, offsetof( GlowEffectSettings, m_glowIntensity ) },
	{ "GlowTextureWidth",						INI::parseInt,													NULL, offsetof( GlowEffectSettings, m_glowTextureWidth ) },
	{ "RadiusScale1",								INI::parseReal,													NULL, offsetof( GlowEffectSettings, m_radiusScale1 ) },
	{ "RadiusScale2",								INI::parseReal,													NULL, offsetof( GlowEffectSettings, m_radiusScale2 ) },
	{ "Amplitude1",									INI::parseReal,													NULL, offsetof( GlowEffectSettings, m_amplitude1 ) },
	{ "Amplitude2",									INI::parseReal,													NULL, offsetof( GlowEffectSettings, m_amplitude2 ) },
	{ "TerrainGlow",									INI::parseBool,													NULL, offsetof( GlowEffectSettings, m_terrainGlow ) },
	{ "MultipassGlowEnabled",				INI::parseBool,													NULL, offsetof( GlowEffectSettings, m_multipassGlowEnabled ) },
	{ NULL,	NULL,	NULL, 0 }
};

/// The world as the wearer of the ring sees it
struct RingEffectSettings
{
	RingEffectSettings();

	Real m_scale;
	Real m_blend;
	RGBColor m_effectColor;
	RGBColor m_baseColor;
	Real m_effectSaturation;
	Real m_baseSaturation;
	Real m_velocity;
	Real m_textureCross;
	Real m_textureRepeatCount;
	Int m_effectBlurDiameter;
	Real m_baseBlurDiameter;
};

RingEffectSettings::RingEffectSettings()
{
	m_scale = 0.0f;
	m_blend = 0.0f;
	m_effectColor.red = m_effectColor.green = m_effectColor.blue = 0.0f;
	m_baseColor.red = m_baseColor.green = m_baseColor.blue = 0.0f;
	m_effectSaturation = 0.0f;
	m_baseSaturation = 0.0f;
	m_velocity = 0.0f;
	m_textureCross = 0.0f;
	m_textureRepeatCount = 0.0f;
	m_effectBlurDiameter = 0;
	m_baseBlurDiameter = 0.0f;
}

static const FieldParse theRingEffectSettingsFieldParseTable[] =
{
	{ "Scale",												INI::parseReal,													NULL, offsetof( RingEffectSettings, m_scale ) },
	{ "Blend",												INI::parseReal,													NULL, offsetof( RingEffectSettings, m_blend ) },
	{ "BaseSaturation",							INI::parseReal,													NULL, offsetof( RingEffectSettings, m_baseSaturation ) },
	{ "EffectSaturation",						INI::parseReal,													NULL, offsetof( RingEffectSettings, m_effectSaturation ) },
	{ "BaseColor",										INI::parseRGBColor,											NULL, offsetof( RingEffectSettings, m_baseColor ) },
	{ "EffectColor",									INI::parseRGBColor,											NULL, offsetof( RingEffectSettings, m_effectColor ) },
	{ "Velocity",										INI::parseReal,													NULL, offsetof( RingEffectSettings, m_velocity ) },
	{ "TextureCross",								INI::parseReal,													NULL, offsetof( RingEffectSettings, m_textureCross ) },
	{ "TextureRepeatCount",					INI::parseReal,													NULL, offsetof( RingEffectSettings, m_textureRepeatCount ) },
	{ "EffectBlurDiameter",					INI::parseInt,													NULL, offsetof( RingEffectSettings, m_effectBlurDiameter ) },
	{ "BaseBlurDiameter",						INI::parseReal,													NULL, offsetof( RingEffectSettings, m_baseBlurDiameter ) },
	{ NULL,	NULL,	NULL, 0 }
};

/// As the effect of the ring, without the blur
struct FireEffectSettings
{
	FireEffectSettings();

	Real m_scale;
	Real m_blend;
	RGBColor m_effectColor;
	RGBColor m_baseColor;
	Real m_effectSaturation;
	Real m_baseSaturation;
	Real m_velocity;
	Real m_textureCross;
	Real m_textureRepeatCount;
};

FireEffectSettings::FireEffectSettings()
{
	m_scale = 0.0f;
	m_blend = 0.0f;
	m_effectColor.red = m_effectColor.green = m_effectColor.blue = 0.0f;
	m_baseColor.red = m_baseColor.green = m_baseColor.blue = 0.0f;
	m_effectSaturation = 0.0f;
	m_baseSaturation = 0.0f;
	m_velocity = 0.0f;
	m_textureCross = 0.0f;
	m_textureRepeatCount = 0.0f;
}

static const FieldParse theFireEffectSettingsFieldParseTable[] =
{
	{ "Scale",												INI::parseReal,													NULL, offsetof( FireEffectSettings, m_scale ) },
	{ "Blend",												INI::parseReal,													NULL, offsetof( FireEffectSettings, m_blend ) },
	{ "BaseSaturation",							INI::parseReal,													NULL, offsetof( FireEffectSettings, m_baseSaturation ) },
	{ "EffectSaturation",						INI::parseReal,													NULL, offsetof( FireEffectSettings, m_effectSaturation ) },
	{ "BaseColor",										INI::parseRGBColor,											NULL, offsetof( FireEffectSettings, m_baseColor ) },
	{ "EffectColor",									INI::parseRGBColor,											NULL, offsetof( FireEffectSettings, m_effectColor ) },
	{ "Velocity",										INI::parseReal,													NULL, offsetof( FireEffectSettings, m_velocity ) },
	{ "TextureCross",								INI::parseReal,													NULL, offsetof( FireEffectSettings, m_textureCross ) },
	{ "TextureRepeatCount",					INI::parseReal,													NULL, offsetof( FireEffectSettings, m_textureRepeatCount ) },
	{ NULL,	NULL,	NULL, 0 }
};

/// The dark clouds that spread over the map, with their lightning
struct CloudEffectSettings
{
	CloudEffectSettings();

	AsciiString m_cloudTexture;
	AsciiString m_darkCloudTexture;
	AsciiString m_alphaTexture;
	Real m_propagateSpeed;
	Int m_angle;
	AsciiString m_dissipateTexture;
	Real m_dissipateStartLevel;
	Real m_dissipateSpeed;
	RGBColor m_darkeningFactor;
	Int m_darkeningRate;
	Int m_lighteningRate;
	Real m_cloudScrollSpeed;
	Real m_dissipateRateScale;
	Bool m_lightningShadows;
	Bool m_jitterLightningLightPosition;
	Bool m_jitterLightningLightIntensity;
	Real m_lightningChance;
	RGBColor m_lightningShadowColor;
	Real m_lightningShadowIntensity;
	GameClientRandomVariable m_lightningDuration;
	Real m_lightningFrequency;
	GameClientRandomVariable m_lightningIntensity;
	Coord2D m_lightningLightPosition1;
	Coord2D m_lightningLightPosition2;
	Coord2D m_lightningLightPosition3;
	AsciiString m_lightningFX;
};

CloudEffectSettings::CloudEffectSettings()
{
	m_propagateSpeed = 0.0f;
	m_angle = 0;
	m_dissipateStartLevel = 0.0f;
	m_dissipateSpeed = 0.0f;
	m_darkeningFactor.red = m_darkeningFactor.green = m_darkeningFactor.blue = 0.0f;
	m_darkeningRate = 0;
	m_lighteningRate = 0;
	m_cloudScrollSpeed = 0.0f;
	m_dissipateRateScale = 0.0f;
	m_lightningShadows = FALSE;
	m_jitterLightningLightPosition = FALSE;
	m_jitterLightningLightIntensity = FALSE;
	m_lightningChance = 0.0f;
	m_lightningShadowColor.red = m_lightningShadowColor.green = m_lightningShadowColor.blue = 0.0f;
	m_lightningShadowIntensity = 0.0f;
	m_lightningDuration.setRange( 0.0f, 0.0f, GameClientRandomVariable::CONSTANT );
	m_lightningFrequency = 0.0f;
	m_lightningIntensity.setRange( 0.0f, 0.0f, GameClientRandomVariable::CONSTANT );
	m_lightningLightPosition1.x = m_lightningLightPosition1.y = 0.0f;
	m_lightningLightPosition2.x = m_lightningLightPosition2.y = 0.0f;
	m_lightningLightPosition3.x = m_lightningLightPosition3.y = 0.0f;
}

static const FieldParse theCloudEffectSettingsFieldParseTable[] =
{
	{ "CloudTexture",								INI::parseAsciiString,									NULL, offsetof( CloudEffectSettings, m_cloudTexture ) },
	{ "DarkCloudTexture",						INI::parseAsciiString,									NULL, offsetof( CloudEffectSettings, m_darkCloudTexture ) },
	{ "AlphaTexture",								INI::parseAsciiString,									NULL, offsetof( CloudEffectSettings, m_alphaTexture ) },
	{ "PropagateSpeed",							INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_propagateSpeed ) },
	{ "Angle",												INI::parseInt,													NULL, offsetof( CloudEffectSettings, m_angle ) },
	{ "DissipateTexture",						INI::parseAsciiString,									NULL, offsetof( CloudEffectSettings, m_dissipateTexture ) },
	{ "DissipateStartLevel",					INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_dissipateStartLevel ) },
	{ "DissipateSpeed",							INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_dissipateSpeed ) },
	{ "DarkeningFactor",							INI::parseRGBColor,											NULL, offsetof( CloudEffectSettings, m_darkeningFactor ) },
	{ "DarkeningRate",								INI::parseInt,													NULL, offsetof( CloudEffectSettings, m_darkeningRate ) },
	{ "LighteningRate",							INI::parseInt,													NULL, offsetof( CloudEffectSettings, m_lighteningRate ) },
	{ "CloudScrollSpeed",						INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_cloudScrollSpeed ) },
	{ "DissipateRateScale",					INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_dissipateRateScale ) },
	{ "LightningShadows",						INI::parseBool,													NULL, offsetof( CloudEffectSettings, m_lightningShadows ) },
	{ "JitterLightningLightPosition",	INI::parseBool,													NULL, offsetof( CloudEffectSettings, m_jitterLightningLightPosition ) },
	{ "JitterLightningLightIntensity",	INI::parseBool,													NULL, offsetof( CloudEffectSettings, m_jitterLightningLightIntensity ) },
	{ "LightningChance",							INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_lightningChance ) },
	{ "LightningShadowColor",				INI::parseRGBColor,											NULL, offsetof( CloudEffectSettings, m_lightningShadowColor ) },
	{ "LightningShadowIntensity",		INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_lightningShadowIntensity ) },
	{ "LightningDuration",						INI::parseGameClientRandomVariable,			NULL, offsetof( CloudEffectSettings, m_lightningDuration ) },
	{ "LightningFrequency",					INI::parseReal,													NULL, offsetof( CloudEffectSettings, m_lightningFrequency ) },
	{ "LightningIntensity",					INI::parseGameClientRandomVariable,			NULL, offsetof( CloudEffectSettings, m_lightningIntensity ) },
	{ "LightningLightPosition1",			INI::parseCoord2D,											NULL, offsetof( CloudEffectSettings, m_lightningLightPosition1 ) },
	{ "LightningLightPosition2",			INI::parseCoord2D,											NULL, offsetof( CloudEffectSettings, m_lightningLightPosition2 ) },
	{ "LightningLightPosition3",			INI::parseCoord2D,											NULL, offsetof( CloudEffectSettings, m_lightningLightPosition3 ) },
	{ "LightningFX",									INI::parseAsciiString,									NULL, offsetof( CloudEffectSettings, m_lightningFX ) },
	{ NULL,	NULL,	NULL, 0 }
};

/// Made by the first block. They are never freed by themselves, see clearEnvironmentSettings()
struct EnvironmentSettings
{
	std::vector<SkyboxTextureSet> m_skyboxTextureSets;
	GlowEffectSettings m_glowEffect;
	RingEffectSettings m_ringEffect;
	FireEffectSettings m_fireEffect;
	CloudEffectSettings m_cloudEffect;
};

static EnvironmentSettings *theEnvironmentSettings = NULL;

static EnvironmentSettings *getEnvironmentSettings( void )
{
	if( theEnvironmentSettings == NULL )
		theEnvironmentSettings = NEW EnvironmentSettings;
	return theEnvironmentSettings;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** A set that is already there is changed */
//-------------------------------------------------------------------------------------------------
static void parseSkyboxTextureSet( INI *ini )
{
	AsciiString name = ini->getNextToken();

	std::vector<SkyboxTextureSet>& sets = getEnvironmentSettings()->m_skyboxTextureSets;
	size_t i = 0;
	while( i < sets.size() && sets[ i ].m_name.compareNoCase( name ) != 0 )
		++i;
	if( i == sets.size() )
	{
		sets.push_back( SkyboxTextureSet() );
		sets[ i ].m_name = name;
	}
	ini->initFromINI( &sets[ i ], theSkyboxTextureSetFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseGlowEffect( INI *ini )
{
	ini->initFromINI( &getEnvironmentSettings()->m_glowEffect, theGlowEffectSettingsFieldParseTable );
}

static void parseRingEffect( INI *ini )
{
	ini->initFromINI( &getEnvironmentSettings()->m_ringEffect, theRingEffectSettingsFieldParseTable );
}

static void parseFireEffect( INI *ini )
{
	ini->initFromINI( &getEnvironmentSettings()->m_fireEffect, theFireEffectSettingsFieldParseTable );
}

static void parseCloudEffect( INI *ini )
{
	ini->initFromINI( &getEnvironmentSettings()->m_cloudEffect, theCloudEffectSettingsFieldParseTable );
}

static BlockParse theEnvironmentBlocks[] =
{
	{ NULL, "SkyboxTextureSet",	parseSkyboxTextureSet },
	{ NULL, "GlowEffect",				parseGlowEffect },
	{ NULL, "RingEffect",				parseRingEffect },
	{ NULL, "FireEffect",				parseFireEffect },
	{ NULL, "CloudEffect",			parseCloudEffect },
	{ NULL, NULL, NULL }
};

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** Called by the GameEngine: a static library leaves files out that nothing refers to */
//-------------------------------------------------------------------------------------------------
void registerEnvironmentBlocks( void )
{
	registerBlockParses( theEnvironmentBlocks );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void clearEnvironmentSettings( void )
{
	delete theEnvironmentSettings;
	theEnvironmentSettings = NULL;
}
