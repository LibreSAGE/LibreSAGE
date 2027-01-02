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

// FILE: W3DScriptedModelDraw.h ///////////////////////////////////////////////////////////////////
// Desc:   A model whose animations are chosen by states, which can have scripts
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DSCRIPTEDMODELDRAW_H_
#define _W3DSCRIPTEDMODELDRAW_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "W3DDevice/GameClient/Module/W3DModelDraw.h"
#include "GameClient/Shadow.h"

// The names of the types and members are guessed, except those that W3DModelDraw has too.

//-------------------------------------------------------------------------------------------------
/** An effect at a frame of an animation */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelFXEvent
{
	Int frame;
	Int frameStep;
	Int frameStop;
	const FXList *fxList;
	AsciiString boneName;
};

//-------------------------------------------------------------------------------------------------
/** A particle system at a bone */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelParticleSysBone
{
	AsciiString boneName;
	AsciiString particleSystemName;	///< @todo look up the template. It is one of FXParticleSystem.ini
	Bool followBone;
	Bool houseColor;
	Int fxTrigger;									///< see TheFXTriggerNames
	Int persist;										///< see ThePersistNames
	Int persistID;
};

//-------------------------------------------------------------------------------------------------
/** The shadow of a model, if it differs from that of the object */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelShadow
{
	UnsignedInt type;
	AsciiString textureName;
	Real sizeX;
	Real sizeY;
	Real offsetX;
	Real offsetY;
	UnsignedInt opacityStart;
	Real opacityFadeInTime;
	UnsignedInt opacityPeak;
	Real opacityFadeOutTime;
	UnsignedInt opacityEnd;
	Real sunAngle;
	Real maxHeight;
	Bool overrideLODVisibility;
	Bool useHouseColor;
	Bool isRotatingWithObject;
};

//-------------------------------------------------------------------------------------------------
/** Which model an object has. The animations are in ScriptedModelAnimationState */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelConditionState
{
	ModelConditionInfo info;							///< the part that W3DModelDraw knows
	std::vector<AsciiString> modelNames;	///< the first one and those with ExtraMesh
	AsciiString skeletonName;
	AsciiString overrideTooltip;
	Bool retainSubObjects;
	std::vector<ScriptedModelParticleSysBone> particleSysBones;
	std::vector<ScriptedModelFXEvent> fxEvents;
	ScriptedModelShadow shadow;

	ScriptedModelConditionState();
};

//-------------------------------------------------------------------------------------------------
/** One of the animations of a state */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelAnimation
{
	AsciiString name;						///< scripts use it
	AsciiString animationName;	///< of the W3D file
	Int mode;										///< see TheScriptedAnimModeNames
	Real distance;
	Real blendTime;
	Bool mustCompleteBlend;
	Real minSpeedFactor;
	Real maxSpeedFactor;
	Bool useWeaponTiming;
	Int priority;								///< 0 to 100
	Real fadeBeginFrame;
	Real fadeEndFrame;
	Bool fadingIn;
};

//-------------------------------------------------------------------------------------------------
/** The animations for some conditions, or between two of these states */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelAnimationState
{
	AsciiString stateName;								///< of a transition: its name
	ModelConditionFlags conditions;
	std::vector<ScriptedModelAnimation> animations;
	UnsignedInt flags;										///< see TheScriptedAnimFlagNames
	Int frameForPristineBonePositions;
	Bool shareAnimation;
	Bool similarRestart;
	const FXList *enteringStateFX;
	AsciiString script;										///< Lua
	std::vector<ScriptedModelParticleSysBone> particleSysBones;
	std::vector<ScriptedModelFXEvent> fxEvents;

	ScriptedModelAnimationState();
};

//-------------------------------------------------------------------------------------------------
/** A texture that another one replaces */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelTexture
{
	AsciiString textureName;
	AsciiString replacedTextureName;
	Int value;										///< @todo find out what the number between the names is
	Int timeOfDay;								///< only for TimeOfDayTexture
};

//-------------------------------------------------------------------------------------------------
/** A model at a bone of another one. The data of the original does not use it */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelAttachment
{
	struct Model
	{
		AsciiString name;
		Int probability;						///< in percent, -1 if it isn't specified
	};

	AsciiString boneName;
	Coord3D offset;
	std::vector<Model> models;
};

//-------------------------------------------------------------------------------------------------
/** A way into a wall. The data of the original does not use it */
//-------------------------------------------------------------------------------------------------
struct ScriptedModelPortal
{
	enum { PORTAL_NONE = 0, PORTAL_RAMP = 2, PORTAL_LADDER = 3 };	///< the values of the original

	Int type;
	AsciiString name;
};

//-------------------------------------------------------------------------------------------------
class W3DScriptedModelDrawModuleData : public W3DModelDrawModuleData
{
public:

	std::vector<ScriptedModelConditionState> m_modelStates;		///< m_conditionStates has the same ones
	std::vector<ScriptedModelAnimationState> m_animationStates;
	std::vector<ScriptedModelAnimationState> m_transitionStates;

	std::vector<ScriptedModelTexture> m_timeOfDayTextures;
	std::vector<ScriptedModelTexture> m_randomTextures;
	std::vector<ScriptedModelTexture> m_burntTextures;
	std::vector<ScriptedModelAttachment> m_attachments;
	std::vector<ScriptedModelPortal> m_portals;

	ModelConditionFlags m_dependencySharedModelFlags;
	AsciiString m_trackMarksLeftBone;
	AsciiString m_trackMarksRightBone;
	AsciiString m_rampMesh1;
	AsciiString m_rampMesh2;
	AsciiString m_wallBoundsMesh;
	AsciiString m_raisedWallMesh;
	AsciiString m_wadingParticleSysName;
	Real m_highDetailLODThreshold;
	Real m_lowDetailLODThreshold;
	ICoord2D m_alphaRefRange;
	Real m_alphaCameraFadeOuterRadius;
	Real m_alphaCameraFadeInnerRadius;
	Real m_alphaCameraAtInnerRadius;
	Int m_staticSortLevelWhileFading;
	UnsignedInt m_birthFadeFrames;
	Bool m_birthFadeAdditive;
	Bool m_useProducerTexture;
	Bool m_noRotate;
	Bool m_glowEnabled;
	Bool m_glowEmissive;
	Bool m_particleBonesCheckDrawable;
	Bool m_shadowForceDisable;
	Bool m_switchModelLODMode;
	Bool m_staticModelLODMode;
	Bool m_showShadowWhileContained;
	Bool m_useStandardModelNames;
	Bool m_useDefaultAnimation;
	Bool m_alphaRefAnimated;
	Bool m_zWriteDisableOverride;
	Bool m_multiPlayerOnly;
	Bool m_affectedByStealth;
	Bool m_highDetailOnly;

	W3DScriptedModelDrawModuleData();
	static void buildFieldParse( MultiIniFieldParse& p );

private:

	static void parseModelConditionState( INI *ini, void *instance, void *store, const void *userData );
	static void parseAnimationState( INI *ini, void *instance, void *store, const void *userData );
	static void parseAttachModel( INI *ini, void *instance, void *store, const void *userData );
};

//-------------------------------------------------------------------------------------------------
/** A model whose animations are chosen by states, which can have scripts
		@todo only the models are used yet, neither the animations nor the scripts */
//-------------------------------------------------------------------------------------------------
class W3DScriptedModelDraw : public W3DModelDraw
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DScriptedModelDraw, "W3DScriptedModelDraw" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( W3DScriptedModelDraw, W3DScriptedModelDrawModuleData )

public:

	W3DScriptedModelDraw( Thing *thing, const ModuleData *moduleData );
	// virtual destructor prototype provided by memory pool declaration

};

#endif // _W3DSCRIPTEDMODELDRAW_H_
