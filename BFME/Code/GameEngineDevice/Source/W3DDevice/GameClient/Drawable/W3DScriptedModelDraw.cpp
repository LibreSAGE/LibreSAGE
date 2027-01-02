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

// FILE: W3DScriptedModelDraw.cpp /////////////////////////////////////////////////////////////////
// Desc:   A model whose animations are chosen by states, which can have scripts
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define DEFINE_WEAPONSLOTTYPE_NAMES
#define DEFINE_SHADOW_NAMES

#include "Common/Xfer.h"
#include "GameClient/FXList.h"
#include "GameLogic/WeaponSet.h"
#include "W3DScriptedModelDraw.h"

// The names of the functions are guessed, except those that W3DModelDraw has too.

extern AsciiString TheThingTemplateBeingParsedName;

enum ParseStateType
{
	PARSE_NORMAL,
	PARSE_DEFAULT,		///< of the models, or idle of the animations
	PARSE_TRANSITION
};

// in the order of the original, whose enumeration is not the one of RenderObjClass
static const char *TheScriptedAnimModeNames[] =
{
	"MANUAL",
	"LOOP",
	"ONCE",
	"LOOP_PINGPONG",
	"PLAY_TO_FRAME",
	"LOOP_BACKWARDS",
	"ONCE_BACKWARDS",
	NULL
};

enum
{
	SCRIPTED_ANIM_MODE_LOOP = 1,
	SCRIPTED_ANIM_MODE_ONCE = 2
};

static const char *TheScriptedAnimFlagNames[] =
{
	"RANDOMSTART",
	"START_FRAME_FIRST",
	"START_FRAME_LAST",
	"ADJUST_HEIGHT_BY_CONSTRUCTION_PERCENT",
	"MAINTAIN_FRAME_ACROSS_STATES",
	"RESTART_ANIM_WHEN_COMPLETE",
	"MAINTAIN_FRAME_ACROSS_STATES2",
	"MAINTAIN_FRAME_ACROSS_STATES3",
	"MAINTAIN_FRAME_ACROSS_STATES4",
	NULL
};

static const char *TheFXTriggerNames[] = { "NONE", "CATAPULT_ROCK", "TREBUCHET_ROCK", NULL };
static const char *ThePersistNames[] = { "NONE", "HOLD", "KILL", "SPAWN", NULL };

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseAsciiStringLC( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	AsciiString *asciiString = (AsciiString *)store;
	*asciiString = ini->getNextAsciiString();
	asciiString->toLower();
}

//-------------------------------------------------------------------------------------------------
/** A name that may be missing */
//-------------------------------------------------------------------------------------------------
static AsciiString getNextNameOrNone( INI *ini )
{
	const char *token = ini->getNextTokenOrNull();
	return token ? AsciiString( token ) : AsciiString::TheEmptyString;
}

//-------------------------------------------------------------------------------------------------
/** A number that may be missing */
//-------------------------------------------------------------------------------------------------
static Int getNextIntOrZero( INI *ini )
{
	const char *token = ini->getNextTokenOrNull();
	return token ? INI::scanInt( token ) : 0;
}

//-------------------------------------------------------------------------------------------------
/** FXEvent = Frame:<number> [FrameStep:<number>] [FrameStop:<number>] [Bone:<name>] Name:<FXList>,
		in any order. Unknown words are skipped, as in the original */
//-------------------------------------------------------------------------------------------------
static void parseFXEvent( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	ScriptedModelFXEvent event;
	event.frame = 0;
	event.frameStep = 0;
	event.frameStop = 0;
	event.fxList = NULL;

	const char *seps = ini->getSepsColon();
	for( const char *token = ini->getNextTokenOrNull( seps ); token != NULL; token = ini->getNextTokenOrNull( seps ) )
	{
		Int *number = NULL;
		if( strcmp( token, "Frame" ) == 0 )
			number = &event.frame;
		else if( strcmp( token, "FrameStep" ) == 0 )
			number = &event.frameStep;
		else if( strcmp( token, "FrameStop" ) == 0 )
			number = &event.frameStop;

		if( number != NULL )
		{
			const char *value = ini->getNextTokenOrNull( seps );
			if( value != NULL )
				*number = INI::scanInt( value );
		}
		else if( strcmp( token, "Name" ) == 0 )
		{
			const char *value = ini->getNextTokenOrNull( seps );
			if( value != NULL )
				event.fxList = TheFXListStore->findFXList( value );	// could be null!
		}
		else if( strcmp( token, "Bone" ) == 0 )
		{
			event.boneName = ini->getNextTokenOrNull( seps );
		}
	}

	((std::vector<ScriptedModelFXEvent> *)store)->push_back( event );
}

//-------------------------------------------------------------------------------------------------
/** ParticleSysBone = <bone> <particle system> [FollowBone:<bool> | HouseColor:<bool>]
		[FXTrigger:<name>] [Persist:<name>] [PersistID:<number>]. A word at the wrong place is skipped,
		as in the original */
//-------------------------------------------------------------------------------------------------
static void parseParticleSysBone( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	ScriptedModelParticleSysBone info;
	info.boneName = ini->getNextAsciiString();
	info.boneName.toLower();
	info.particleSystemName = ini->getNextToken();
	info.followBone = FALSE;
	info.houseColor = FALSE;
	info.fxTrigger = 0;
	info.persist = 0;
	info.persistID = 0;

	const char *seps = ini->getSepsColon();
	const char *token = ini->getNextTokenOrNull( seps );
	if( token != NULL && strcmp( token, "FollowBone" ) == 0 )
		info.followBone = INI::scanBool( ini->getNextToken( seps ) );
	else if( token != NULL && strcmp( token, "HouseColor" ) == 0 )
		info.houseColor = INI::scanBool( ini->getNextToken( seps ) );

	token = ini->getNextTokenOrNull( seps );
	if( token != NULL && strcmp( token, "FXTrigger" ) == 0 )
		info.fxTrigger = INI::scanIndexList( ini->getNextToken( seps ), TheFXTriggerNames );

	token = ini->getNextTokenOrNull( seps );
	if( token != NULL && strcmp( token, "Persist" ) == 0 )
		info.persist = INI::scanIndexList( ini->getNextToken( seps ), ThePersistNames );

	token = ini->getNextTokenOrNull( seps );
	if( token != NULL && strcmp( token, "PersistID" ) == 0 )
		info.persistID = INI::scanInt( ini->getNextToken( seps ) );

	((std::vector<ScriptedModelParticleSysBone> *)store)->push_back( info );
}

//-------------------------------------------------------------------------------------------------
/** Model = <name> [ExtraMesh <bool>]. An extra mesh is added to the models, others replace them */
//-------------------------------------------------------------------------------------------------
static void parseModel( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	std::vector<AsciiString> *models = (std::vector<AsciiString> *)store;

	const char *seps = ini->getSepsColon();
	const char *token = ini->getNextTokenOrNull( seps );
	if( token == NULL )
		return;
	AsciiString name = token;
	name.toLower();

	Bool extraMesh = FALSE;
	token = ini->getNextTokenOrNull( seps );
	if( token != NULL && stricmp( token, "ExtraMesh" ) == 0 )
	{
		token = ini->getNextTokenOrNull();
		extraMesh = token != NULL && INI::scanBool( token );
	}

	if( !extraMesh )
		models->clear();
	models->push_back( name );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseWeaponBoneName( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	AsciiString *names = (AsciiString *)store;
	WeaponSlotType wslot = (WeaponSlotType)INI::scanIndexList( ini->getNextToken(), TheWeaponSlotTypeNames );
	names[wslot] = ini->getNextAsciiString();
	names[wslot].toLower();
	if( names[wslot].isNone() )
		names[wslot].clear();

	((ScriptedModelConditionState *)instance)->info.addPublicBone( names[wslot] );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseBoneNameKey( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	AsciiString name = ini->getNextToken();
	name.toLower();

	((ScriptedModelConditionState *)instance)->info.addPublicBone( name );

	*(NameKeyType *)store = name.isEmpty() || name.isNone() ? NAMEKEY_INVALID : NAMEKEY( name.str() );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseSpeedFactorRange( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	ScriptedModelAnimation *animation = (ScriptedModelAnimation *)instance;
	animation->minSpeedFactor = INI::scanReal( ini->getNextToken() );
	animation->maxSpeedFactor = INI::scanReal( ini->getNextToken() );
}

//-------------------------------------------------------------------------------------------------
/** An animation of a state. Those without a name are dropped */
//-------------------------------------------------------------------------------------------------
static void parseAnimation( INI *ini, void * /*instance*/, void *store, const void *userData )
{
	static const FieldParse myFieldParse[] =
	{
		{ "AnimationName",	INI::parseAsciiString,	NULL,	offsetof( ScriptedModelAnimation, animationName ) },
		{ "AnimationMode",	INI::parseIndexList,	TheScriptedAnimModeNames,	offsetof( ScriptedModelAnimation, mode ) },
		{ "Distance",	INI::parseReal,	NULL,	offsetof( ScriptedModelAnimation, distance ) },
		{ "AnimationBlendTime",	INI::parseReal,	NULL,	offsetof( ScriptedModelAnimation, blendTime ) },
		{ "AnimationMustCompleteBlend",	INI::parseBool,	NULL,	offsetof( ScriptedModelAnimation, mustCompleteBlend ) },
		{ "AnimationSpeedFactorRange",	parseSpeedFactorRange,	NULL,	0 },
		{ "UseWeaponTiming",	INI::parseBool,	NULL,	offsetof( ScriptedModelAnimation, useWeaponTiming ) },
		{ "AnimationPriority",	INI::parseInt,	NULL,	offsetof( ScriptedModelAnimation, priority ) },
		{ "FadeBeginFrame",	INI::parseReal,	NULL,	offsetof( ScriptedModelAnimation, fadeBeginFrame ) },
		{ "FadeEndFrame",	INI::parseReal,	NULL,	offsetof( ScriptedModelAnimation, fadeEndFrame ) },
		{ "FadingIn",	INI::parseBool,	NULL,	offsetof( ScriptedModelAnimation, fadingIn ) },
		{ 0, 0, 0, 0 }
	};

	ScriptedModelAnimation animation;
	animation.name = ini->getNextAsciiString();
	animation.name.toLower();
	animation.mode = (ParseStateType)(UnsignedIntPtr)userData == PARSE_DEFAULT ? SCRIPTED_ANIM_MODE_ONCE : SCRIPTED_ANIM_MODE_LOOP;
	animation.distance = 0.0f;
	animation.blendTime = 5.0f;
	animation.mustCompleteBlend = FALSE;
	animation.minSpeedFactor = 1.0f;
	animation.maxSpeedFactor = 1.0f;
	animation.useWeaponTiming = FALSE;
	animation.priority = 1;
	animation.fadeBeginFrame = -1.0f;
	animation.fadeEndFrame = -1.0f;
	animation.fadingIn = FALSE;

	ini->initFromINI( &animation, myFieldParse );

	if( animation.priority < 0 )
		animation.priority = 0;
	else if( animation.priority > 100 )
		animation.priority = 100;

	if( animation.animationName.isNotEmpty() && !animation.animationName.isNone() )
		((std::vector<ScriptedModelAnimation> *)store)->push_back( animation );
}

//-------------------------------------------------------------------------------------------------
/** <new texture> <number> <replaced texture> */
//-------------------------------------------------------------------------------------------------
static void parseTexture( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	ScriptedModelTexture texture;
	texture.timeOfDay = TIME_OF_DAY_INVALID;
	texture.textureName = getNextNameOrNone( ini );
	texture.value = getNextIntOrZero( ini );
	texture.replacedTextureName = getNextNameOrNone( ini );
	((std::vector<ScriptedModelTexture> *)store)->push_back( texture );
}

//-------------------------------------------------------------------------------------------------
/** <new texture> <time of day> <number> <replaced texture> */
//-------------------------------------------------------------------------------------------------
static void parseTimeOfDayTexture( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	ScriptedModelTexture texture;
	texture.timeOfDay = TIME_OF_DAY_INVALID;
	texture.textureName = getNextNameOrNone( ini );
	const char *token = ini->getNextTokenOrNull();
	if( token != NULL )
		texture.timeOfDay = INI::scanIndexList( token, TimeOfDayNames );
	texture.value = getNextIntOrZero( ini );
	texture.replacedTextureName = getNextNameOrNone( ini );
	((std::vector<ScriptedModelTexture> *)store)->push_back( texture );
}

//-------------------------------------------------------------------------------------------------
/** EmbedPortal = <Ramp | Ladder> <name> */
//-------------------------------------------------------------------------------------------------
static void parseEmbedPortal( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	AsciiString type = ini->getNextAsciiString();

	ScriptedModelPortal portal;
	portal.type = ScriptedModelPortal::PORTAL_NONE;
	if( type.compareNoCase( "ramp" ) == 0 )
		portal.type = ScriptedModelPortal::PORTAL_RAMP;
	else if( type.compareNoCase( "ladder" ) == 0 )
		portal.type = ScriptedModelPortal::PORTAL_LADDER;
	portal.name = ini->getNextAsciiString();

	((std::vector<ScriptedModelPortal> *)store)->push_back( portal );
}

//-------------------------------------------------------------------------------------------------
/** Model = <name> [Prob <percent>] */
//-------------------------------------------------------------------------------------------------
static void parseAttachedModel( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	ScriptedModelAttachment::Model model;
	model.name = ini->getNextAsciiString();
	model.probability = -1;

	const char *seps = ini->getSepsColon();
	const char *token = ini->getNextTokenOrNull( seps );
	if( token != NULL && stricmp( token, "Prob" ) == 0 )
	{
		model.probability = atoi( ini->getNextToken( seps ) );
		if( model.probability < 1 || model.probability > 100 )
		{
			DEBUG_CRASH(( "*** ASSET ERROR: probability must be between 1 and 100 (not %i)\n", model.probability ));
			throw INI_INVALID_DATA;
		}
	}

	((std::vector<ScriptedModelAttachment::Model> *)store)->push_back( model );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ScriptedModelConditionState::ScriptedModelConditionState() :
	retainSubObjects( FALSE )
{
	shadow.type = SHADOW_NONE;
	shadow.sizeX = 0.0f;
	shadow.sizeY = 0.0f;
	shadow.offsetX = 0.0f;
	shadow.offsetY = 0.0f;
	shadow.opacityStart = 0;
	shadow.opacityFadeInTime = 0.0f;
	shadow.opacityPeak = 0;
	shadow.opacityFadeOutTime = 0.0f;
	shadow.opacityEnd = 0;
	shadow.sunAngle = 0.0f;
	shadow.maxHeight = 0.0f;
	shadow.overrideLODVisibility = FALSE;
	shadow.useHouseColor = FALSE;
	shadow.isRotatingWithObject = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ScriptedModelAnimationState::ScriptedModelAnimationState() :
	flags( 0 ),
	frameForPristineBonePositions( 0 ),
	shareAnimation( FALSE ),
	similarRestart( FALSE ),
	enteringStateFX( NULL )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DScriptedModelDrawModuleData::W3DScriptedModelDrawModuleData() :
	m_highDetailLODThreshold( 0.0f ),
	m_lowDetailLODThreshold( 0.0f ),
	m_alphaCameraFadeOuterRadius( 0.0f ),
	m_alphaCameraFadeInnerRadius( 0.0f ),
	m_alphaCameraAtInnerRadius( 1.0f ),
	m_staticSortLevelWhileFading( -1 ),
	m_birthFadeFrames( 0 ),
	m_birthFadeAdditive( FALSE ),
	m_useProducerTexture( FALSE ),
	m_noRotate( FALSE ),
	m_glowEnabled( FALSE ),
	m_glowEmissive( FALSE ),
	m_particleBonesCheckDrawable( FALSE ),
	m_shadowForceDisable( FALSE ),
	m_switchModelLODMode( FALSE ),
	m_staticModelLODMode( FALSE ),
	m_showShadowWhileContained( FALSE ),
	m_useStandardModelNames( FALSE ),
	m_useDefaultAnimation( FALSE ),
	m_alphaRefAnimated( FALSE ),
	m_zWriteDisableOverride( FALSE ),
	m_multiPlayerOnly( FALSE ),
	m_affectedByStealth( TRUE ),
	m_highDetailOnly( FALSE )
{
	m_alphaRefRange.x = 96;
	m_alphaRefRange.y = 96;
}

//-------------------------------------------------------------------------------------------------
/** The fields of the original. It has not those of W3DModelDraw, such as ConditionState */
//-------------------------------------------------------------------------------------------------
void W3DScriptedModelDrawModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "InitialRecoilSpeed",	INI::parseVelocityReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_initialRecoil ) },
		{ "MaxRecoilDistance",	INI::parseReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_maxRecoil ) },
		{ "RecoilDamping",	INI::parseReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_recoilDamping ) },
		{ "RecoilSettleSpeed",	INI::parseVelocityReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_recoilSettle ) },
		{ "OkToChangeModelColor",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_okToChangeModelColor ) },
		{ "AnimationsRequirePower",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_animationsRequirePower ) },
		{ "MinLODRequired",	INI::parseStaticGameLODLevel,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_minLODRequired ) },
		{ "ProjectileBoneFeedbackEnabledSlots",	INI::parseBitString32,	TheWeaponSlotTypeNames,	offsetof( W3DScriptedModelDrawModuleData, m_projectileBoneFeedbackEnabledSlots ) },
		{ "DefaultModelConditionState",	parseModelConditionState,	(void *)PARSE_DEFAULT,	0 },
		{ "ModelConditionState",	parseModelConditionState,	(void *)PARSE_NORMAL,	0 },
		{ "IdleAnimationState",	parseAnimationState,	(void *)PARSE_DEFAULT,	0 },
		{ "TransitionState",	parseAnimationState,	(void *)PARSE_TRANSITION,	0 },
		{ "AnimationState",	parseAnimationState,	(void *)PARSE_NORMAL,	0 },
		{ "TrackMarks",	parseAsciiStringLC,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_trackFile ) },
		{ "ExtraPublicBone",	INI::parseAsciiStringVectorAppend,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_extraPublicBones ) },
		{ "AttachToBoneInAnotherModule",	parseAsciiStringLC,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_attachToDrawableBone ) },
		{ "DependencySharedModelFlags",	ModelConditionFlags::parseFromINI,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_dependencySharedModelFlags ) },
		{ "TimeOfDayTexture",	parseTimeOfDayTexture,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_timeOfDayTextures ) },
		{ "UseProducerTexture",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_useProducerTexture ) },
		{ "NoRotate",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_noRotate ) },
		{ "RandomTexture",	parseTexture,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_randomTextures ) },
		{ "BurntTexture",	parseTexture,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_burntTextures ) },
		{ "AttachModel",	parseAttachModel,	NULL,	0 },
		{ "ParticlesAttachedToAnimatedBones",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_particlesAttachedToAnimatedBones ) },
		{ "TrackMarksLeftBone",	INI::parseAsciiString,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_trackMarksLeftBone ) },
		{ "TrackMarksRightBone",	INI::parseAsciiString,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_trackMarksRightBone ) },
		{ "RampMesh1",	INI::parseAsciiString,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_rampMesh1 ) },
		{ "RampMesh2",	INI::parseAsciiString,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_rampMesh2 ) },
		{ "EmbedPortal",	parseEmbedPortal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_portals ) },
		{ "WallBoundsMesh",	INI::parseAsciiString,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_wallBoundsMesh ) },
		{ "RaisedWallMesh",	INI::parseAsciiString,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_raisedWallMesh ) },
		{ "GlowEnabled",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_glowEnabled ) },
		{ "GlowEmissive",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_glowEmissive ) },
		{ "ParticleBonesCheckDrawable",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_particleBonesCheckDrawable ) },
		{ "ShadowForceDisable",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_shadowForceDisable ) },
		{ "HighDetailLODThreshold",	INI::parseReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_highDetailLODThreshold ) },
		{ "LowDetailLODThreshold",	INI::parseReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_lowDetailLODThreshold ) },
		{ "SwitchModelLODMode",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_switchModelLODMode ) },
		{ "StaticModelLODMode",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_staticModelLODMode ) },
		{ "ShowShadowWhileContained",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_showShadowWhileContained ) },
		{ "UseStandardModelNames",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_useStandardModelNames ) },
		{ "UseDefaultAnimation",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_useDefaultAnimation ) },
		{ "AlphaRefAnimated",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_alphaRefAnimated ) },
		{ "AlphaRefRange",	INI::parseICoord2D,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_alphaRefRange ) },
		{ "WadingParticleSys",	INI::parseAsciiString,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_wadingParticleSysName ) },
		{ "AlphaCameraFadeOuterRadius",	INI::parsePositiveNonZeroReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_alphaCameraFadeOuterRadius ) },
		{ "AlphaCameraFadeInnerRadius",	INI::parsePositiveNonZeroReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_alphaCameraFadeInnerRadius ) },
		{ "AlphaCameraAtInnerRadius",	INI::parsePercentToReal,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_alphaCameraAtInnerRadius ) },
		{ "StaticSortLevelWhileFading",	INI::parseInt,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_staticSortLevelWhileFading ) },
		{ "BirthFadeTime",	INI::parseDurationUnsignedInt,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_birthFadeFrames ) },
		{ "BirthFadeAdditive",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_birthFadeAdditive ) },
		{ "ZWriteDisableOverride",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_zWriteDisableOverride ) },
		{ "MultiPlayerOnly",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_multiPlayerOnly ) },
		{ "AffectedByStealth",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_affectedByStealth ) },
		{ "HighDetailOnly",	INI::parseBool,	NULL,	offsetof( W3DScriptedModelDrawModuleData, m_highDetailOnly ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
/** A model and what belongs to it, for some conditions */
//-------------------------------------------------------------------------------------------------
void W3DScriptedModelDrawModuleData::parseModelConditionState( INI *ini, void *instance, void * /*store*/, const void *userData )
{
	static const FieldParse myFieldParse[] =
	{
		{ "Model",	parseModel,	NULL,	offsetof( ScriptedModelConditionState, modelNames ) },
		{ "Skeleton",	parseAsciiStringLC,	NULL,	offsetof( ScriptedModelConditionState, skeletonName ) },
		{ "WeaponFireFXBone",	parseWeaponBoneName,	NULL,	offsetof( ScriptedModelConditionState, info.m_weaponFireFXBoneName ) },
		{ "WeaponLaunchBone",	parseWeaponBoneName,	NULL,	offsetof( ScriptedModelConditionState, info.m_weaponProjectileLaunchBoneName ) },
		{ "WeaponHideShowBone",	parseWeaponBoneName,	NULL,	offsetof( ScriptedModelConditionState, info.m_weaponProjectileHideShowName ) },
		{ "WeaponRecoilBone",	parseWeaponBoneName,	NULL,	offsetof( ScriptedModelConditionState, info.m_weaponRecoilBoneName ) },
		{ "WeaponMuzzleFlash",	parseWeaponBoneName,	NULL,	offsetof( ScriptedModelConditionState, info.m_weaponMuzzleFlashName ) },
		{ "ParticleSysBone",	parseParticleSysBone,	NULL,	offsetof( ScriptedModelConditionState, particleSysBones ) },
		{ "OverrideTooltip",	INI::parseAsciiString,	NULL,	offsetof( ScriptedModelConditionState, overrideTooltip ) },
		{ "FXEvent",	parseFXEvent,	NULL,	offsetof( ScriptedModelConditionState, fxEvents ) },
		{ "RetainSubObjects",	INI::parseBool,	NULL,	offsetof( ScriptedModelConditionState, retainSubObjects ) },
		{ "Shadow",	INI::parseBitString32,	TheShadowNames,	offsetof( ScriptedModelConditionState, shadow.type ) },
		{ "ShadowSizeX",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.sizeX ) },
		{ "ShadowSizeY",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.sizeY ) },
		{ "ShadowOffsetX",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.offsetX ) },
		{ "ShadowOffsetY",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.offsetY ) },
		{ "ShadowSunAngle",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.sunAngle ) },
		{ "ShadowTexture",	INI::parseAsciiString,	NULL,	offsetof( ScriptedModelConditionState, shadow.textureName ) },
		{ "ShadowOpacityStart",	INI::parseUnsignedInt,	NULL,	offsetof( ScriptedModelConditionState, shadow.opacityStart ) },
		{ "ShadowOpacityFadeInTime",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.opacityFadeInTime ) },
		{ "ShadowOpacityPeak",	INI::parseUnsignedInt,	NULL,	offsetof( ScriptedModelConditionState, shadow.opacityPeak ) },
		{ "ShadowOpacityFadeOutTime",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.opacityFadeOutTime ) },
		{ "ShadowOpacityEnd",	INI::parseUnsignedInt,	NULL,	offsetof( ScriptedModelConditionState, shadow.opacityEnd ) },
		{ "ShadowMaxHeight",	INI::parseReal,	NULL,	offsetof( ScriptedModelConditionState, shadow.maxHeight ) },
		{ "ShadowOverrideLODVisibility",	INI::parseBool,	NULL,	offsetof( ScriptedModelConditionState, shadow.overrideLODVisibility ) },
		{ "ShadowUseHouseColor",	INI::parseBool,	NULL,	offsetof( ScriptedModelConditionState, shadow.useHouseColor ) },
		{ "ShadowIsRotatingWithObject",	INI::parseBool,	NULL,	offsetof( ScriptedModelConditionState, shadow.isRotatingWithObject ) },
		{ "Turret",	parseBoneNameKey,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[0].m_turretAngleNameKey ) },
		{ "TurretArtAngle",	INI::parseAngleReal,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[0].m_turretArtAngle ) },
		{ "TurretPitch",	parseBoneNameKey,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[0].m_turretPitchNameKey ) },
		{ "TurretArtPitch",	INI::parseAngleReal,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[0].m_turretArtPitch ) },
		{ "AltTurret",	parseBoneNameKey,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[1].m_turretAngleNameKey ) },
		{ "AltTurretArtAngle",	INI::parseAngleReal,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[1].m_turretArtAngle ) },
		{ "AltTurretPitch",	parseBoneNameKey,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[1].m_turretPitchNameKey ) },
		{ "AltTurretArtPitch",	INI::parseAngleReal,	NULL,	offsetof( ScriptedModelConditionState, info.m_turrets[1].m_turretArtPitch ) },
		{ 0, 0, 0, 0 }
	};

	W3DScriptedModelDrawModuleData *self = (W3DScriptedModelDrawModuleData *)instance;
	ScriptedModelConditionState state;
	ModelConditionFlags conditions;

	if( (ParseStateType)(UnsignedIntPtr)userData == PARSE_DEFAULT )
	{
		if( self->m_defaultState >= 0 )
		{
			DEBUG_CRASH(( "*** ASSET ERROR: you may have only one default state!\n" ));
			throw INI_INVALID_DATA;
		}
		if( ini->getNextTokenOrNull() != NULL )
		{
			DEBUG_CRASH(( "*** ASSET ERROR: unknown keyword\n" ));
			throw INI_INVALID_DATA;
		}
		if( !self->m_modelStates.empty() )
		{
			DEBUG_CRASH(( "*** ASSET ERROR: when using DefaultConditionState, it must be the first state listed (%s)\n", TheThingTemplateBeingParsedName.str() ));
			throw INI_INVALID_DATA;
		}
		self->m_defaultState = 0;
#if defined(_DEBUG) || defined(_INTERNAL)
		state.info.m_description.concat( TheThingTemplateBeingParsedName );
		state.info.m_description.concat( " DEFAULT" );
#endif
	}
	else
	{
		if( self->m_defaultState >= 0 )
			state = self->m_modelStates[self->m_defaultState];

		AsciiString description;
		conditions.parse( ini, &description );
#if defined(_DEBUG) || defined(_INTERNAL)
		state.info.m_description.clear();
		state.info.m_description.concat( TheThingTemplateBeingParsedName );
		state.info.m_description.concat( "\n         " );
		state.info.m_description.concat( description );
#endif

		if( self->m_defaultState < 0 && self->m_modelStates.empty() && conditions.any() )
		{
			DEBUG_CRASH(( "*** ASSET ERROR: when not using DefaultConditionState, the first ConditionState must be for NONE (%s)\n", TheThingTemplateBeingParsedName.str() ));
			throw INI_INVALID_DATA;
		}
		if( self->m_defaultState >= 0 && !conditions.any() )
		{
			DEBUG_CRASH(( "*** ASSET ERROR: you may not specify both a Default state and a Conditions=None state\n" ));
			throw INI_INVALID_DATA;
		}
		for( size_t i = 0; i < self->m_modelStates.size(); ++i )
		{
			if( self->m_modelStates[i].info.getNthConditionsYes( 0 ) == conditions )
			{
				DEBUG_CRASH(( "*** ASSET ERROR: duplicate condition states are not currently allowed (%s)\n", TheThingTemplateBeingParsedName.str() ));
				throw INI_INVALID_DATA;
			}
		}
	}

	ini->initFromINI( &state, myFieldParse );

	if( state.modelNames.empty() )
	{
		DEBUG_CRASH(( "*** ASSET ERROR: you must specify a model name\n" ));
		throw INI_INVALID_DATA;
	}
	if( state.modelNames[0].isNone() )
		state.modelNames.clear();

	state.info.m_conditionsYesVec.clear();
	state.info.m_conditionsYesVec.push_back( conditions );

	// W3DModelDraw shows the first model. @todo the others
	state.info.m_modelName = state.modelNames.empty() ? AsciiString::TheEmptyString : state.modelNames[0];

	state.info.m_validStuff &= ~ModelConditionInfo::HAS_PROJECTILE_BONES;
	for( Int wslot = 0; wslot < WEAPONSLOT_COUNT; ++wslot )
	{
		if( state.info.m_weaponProjectileLaunchBoneName[wslot].isNotEmpty() )
			state.info.m_validStuff |= ModelConditionInfo::HAS_PROJECTILE_BONES;
	}

	self->m_modelStates.push_back( state );
	self->m_conditionStates.push_back( state.info );
}

//-------------------------------------------------------------------------------------------------
/** The animations for some conditions, those without any (idle), or a transition */
//-------------------------------------------------------------------------------------------------
void W3DScriptedModelDrawModuleData::parseAnimationState( INI *ini, void *instance, void * /*store*/, const void *userData )
{
#define ANIMATION_STATE_FIELDS( type ) \
	{ "StateName",	INI::parseAsciiString,	NULL,	offsetof( ScriptedModelAnimationState, stateName ) }, \
	{ "Animation",	parseAnimation,	(void *)type,	offsetof( ScriptedModelAnimationState, animations ) }, \
	{ "Flags",	INI::parseBitString32,	TheScriptedAnimFlagNames,	offsetof( ScriptedModelAnimationState, flags ) }, \
	{ "ShareAnimation",	INI::parseBool,	NULL,	offsetof( ScriptedModelAnimationState, shareAnimation ) }, \
	{ "EnteringStateFX",	INI::parseFXList,	NULL,	offsetof( ScriptedModelAnimationState, enteringStateFX ) }, \
	{ "BeginScript",	INI::parseScript,	NULL,	offsetof( ScriptedModelAnimationState, script ) }, \
	{ "FrameForPristineBonePositions",	INI::parseInt,	NULL,	offsetof( ScriptedModelAnimationState, frameForPristineBonePositions ) }, \
	{ "FXEvent",	parseFXEvent,	NULL,	offsetof( ScriptedModelAnimationState, fxEvents ) }, \
	{ "ParticleSysBone",	parseParticleSysBone,	NULL,	offsetof( ScriptedModelAnimationState, particleSysBones ) }, \
	{ "SimilarRestart",	INI::parseBool,	NULL,	offsetof( ScriptedModelAnimationState, similarRestart ) }, \
	{ 0, 0, 0, 0 }

	static const FieldParse normalFieldParse[] = { ANIMATION_STATE_FIELDS( PARSE_NORMAL ) };
	static const FieldParse idleFieldParse[] = { ANIMATION_STATE_FIELDS( PARSE_DEFAULT ) };	// its animations play once
#undef ANIMATION_STATE_FIELDS

	W3DScriptedModelDrawModuleData *self = (W3DScriptedModelDrawModuleData *)instance;
	ScriptedModelAnimationState state;

	switch( (ParseStateType)(UnsignedIntPtr)userData )
	{
		case PARSE_NORMAL:
			state.conditions.parse( ini, NULL );
			ini->initFromINI( &state, normalFieldParse );
			self->m_animationStates.push_back( state );
			break;

		case PARSE_DEFAULT:
			ini->initFromINI( &state, idleFieldParse );
			self->m_animationStates.insert( self->m_animationStates.begin(), state );
			break;

		case PARSE_TRANSITION:
			state.stateName = getNextNameOrNone( ini );
			ini->initFromINI( &state, normalFieldParse );
			self->m_transitionStates.push_back( state );
			break;
	}
}

//-------------------------------------------------------------------------------------------------
/** One of several models at a bone. Without probabilities all of them are equally probable */
//-------------------------------------------------------------------------------------------------
void W3DScriptedModelDrawModuleData::parseAttachModel( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	static const FieldParse myFieldParse[] =
	{
		{ "Bone",	INI::parseAsciiString,	NULL,	offsetof( ScriptedModelAttachment, boneName ) },
		{ "Offset",	INI::parseCoord3D,	NULL,	offsetof( ScriptedModelAttachment, offset ) },
		{ "Model",	parseAttachedModel,	NULL,	offsetof( ScriptedModelAttachment, models ) },
		{ 0, 0, 0, 0 }
	};

	ScriptedModelAttachment attachment;
	attachment.offset.zero();
	ini->initFromINI( &attachment, myFieldParse );

	if( attachment.boneName.isEmpty() || attachment.models.empty() )
	{
		DEBUG_CRASH(( "*** ASSET ERROR: you must specify the bone name and at least one model name\n" ));
		throw INI_INVALID_DATA;
	}

	// @todo the original also distributes the probabilities here, and checks that their sum is 100
	((W3DScriptedModelDrawModuleData *)instance)->m_attachments.push_back( attachment );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DScriptedModelDraw::W3DScriptedModelDraw( Thing *thing, const ModuleData *moduleData ) : W3DModelDraw( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DScriptedModelDraw::~W3DScriptedModelDraw()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DScriptedModelDraw::crc( Xfer *xfer )
{
	W3DModelDraw::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DScriptedModelDraw::xfer( Xfer *xfer )
{
	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	W3DModelDraw::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DScriptedModelDraw::loadPostProcess( void )
{
	W3DModelDraw::loadPostProcess();
}
