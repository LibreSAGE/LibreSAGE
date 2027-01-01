/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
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

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: FXList.cpp ///////////////////////////////////////////////////////////////////////////////
// Author: Steven Johnson, December 2001
// Desc:   FXList descriptions
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameClient/FXList.h"

#include "Common/DrawModule.h"
#include "Common/GameAudio.h"
#include "Common/INI.h"
#include "Common/Player.h"
#include "Common/PlayerList.h"
#include "Common/RandomValue.h"
#include "Common/ThingTemplate.h"
#include "Common/ThingFactory.h"

#include "GameLogic/Object.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/TerrainLogic.h"
#include "GameClient/Display.h"
#include "GameClient/GameClient.h"
#include "GameClient/Drawable.h"
#include "GameClient/ParticleSys.h"
#include "GameLogic/PartitionManager.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC DATA ////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

FXListStore *TheFXListStore = NULL;					///< the FXList store definition

//-------------------------------------------------------------------------------------------------
static void adjustVector(Coord3D *vec, const Matrix3D* mtx)
{
	if (mtx)
	{
		Vector3 vectmp;
		vectmp.X = vec->x;
		vectmp.Y = vec->y;
		vectmp.Z = vec->z;
		vectmp = mtx->Rotate_Vector(vectmp);
		vec->x = vectmp.X;
		vec->y = vectmp.Y;
		vec->z = vectmp.Z;
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE CLASSES ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
void FXNugget::doFXObj(const Object* primary, const Object* secondary) const
{
	const Coord3D* p = primary ? primary->getPosition() : NULL;
	const Matrix3D* mtx = primary ? primary->getTransformMatrix() : NULL;
	const Real speed = 0.0f;	// yes, that's right -- NOT the object's speed.
	const Coord3D* s = secondary ? secondary->getPosition() : NULL;
	doFXPos(p, mtx, speed, s);
}

//-------------------------------------------------------------------------------------------------
/*static*/ const FieldParse *FXNugget::getFieldParse()
{
	static const FieldParse myFieldParse[] =
	{
		{ "ObjectFilter",											INI::parseAsciiStringVector,				NULL, offsetof( FXNugget, m_objectFilter ) },
		{ "SourceObjectFilter",								INI::parseAsciiStringVector,				NULL, offsetof( FXNugget, m_sourceObjectFilter ) },
		{ "RequiredSecondaryModelConditions",	ModelConditionFlags::parseFromINI,	NULL, offsetof( FXNugget, m_requiredSecondaryModelConditions ) },
		{ "ExcludedSecondaryModelConditions",	ModelConditionFlags::parseFromINI,	NULL, offsetof( FXNugget, m_excludedSecondaryModelConditions ) },
		{ "RequiredSourceModelConditions",		ModelConditionFlags::parseFromINI,	NULL, offsetof( FXNugget, m_requiredSourceModelConditions ) },
		{ "ExcludedSourceModelConditions",		ModelConditionFlags::parseFromINI,	NULL, offsetof( FXNugget, m_excludedSourceModelConditions ) },
		{ "StopIfNuggetPlayed",								INI::parseBool,											NULL, offsetof( FXNugget, m_stopIfNuggetPlayed ) },
		{ 0, 0, 0, 0 }
	};
	return myFieldParse;
}

//-------------------------------------------------------------------------------------------------
/// Read the block of a nugget, with the fields that every nugget has, and add it to the list.
static void parseNugget(INI *ini, void *fxList, FXNugget *nugget, const FieldParse *fieldParse)
{
	MultiIniFieldParse p;
	p.add(fieldParse);
	p.add(FXNugget::getFieldParse());
	ini->initFromINIMulti(nugget, p);
	((FXList*)fxList)->addFXNugget(nugget);
}

//-------------------------------------------------------------------------------------------------
class SoundFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(SoundFXNugget, "SoundFXNugget")		
	
public:

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		AudioEventRTS sound(m_soundName);
		
		if (primary) 
		{
			sound.setPosition(primary);
		}

		TheAudio->addAudioEvent(&sound);
	}

	virtual void doFXObj(const Object* primary, const Object* secondary = NULL) const
	{
		AudioEventRTS sound(m_soundName);
		if (primary)
		{
			sound.setPlayerIndex(primary->getControllingPlayer()->getPlayerIndex());
			sound.setPosition(primary->getPosition());
		}

		TheAudio->addAudioEvent(&sound);
	}


	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "Name",									INI::parseAsciiString,	NULL, offsetof( SoundFXNugget, m_soundName ) },
			{ 0, 0, 0, 0 }
		};

		SoundFXNugget* nugget = newInstance(SoundFXNugget);	
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString		m_soundName;
};  
EMPTY_DTOR(SoundFXNugget)

//-------------------------------------------------------------------------------------------------
static Real calcDist(const Coord3D& src, const Coord3D& dst)
{
  Real dx = dst.x - src.x;
  Real dy = dst.y - src.y;
  Real dz = dst.z - src.z;
  return sqrt(dx*dx + dy*dy + dz*dz);
}

//-------------------------------------------------------------------------------------------------
class TracerFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(TracerFXNugget, "TracerFXNugget")		
public:

	TracerFXNugget()
	{
		m_tracerName.set("GenericTracer");
    m_boneName.clear();
    m_speed = 0.0f; // means "use passed-in speed"
    m_decayAt = 1.0f;
		m_length = 10.0f;
		m_width = 1.0f;
		m_color.red = m_color.green = m_color.blue = 1.0f;
		m_probability = 1.0f;
	}

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* primaryMtx, const Real primarySpeed, const Coord3D *secondary, const Real /*overrideRadius*/ ) const
	{
		if (m_probability <= GameClientRandomValueReal(0, 1))
			return;

		if (primary && secondary)
		{
			Drawable *tracer = TheThingFactory->newDrawable(TheThingFactory->findTemplate(m_tracerName));
			if(!tracer)
				return;
			
			//Kris -- Redid this section Sept 18, 2002
			//Calculate tracer orientations to face from primary to secondary position. This
			//should be the direction that the projectile is being fired towards. It doesn't make
			//sense that the old stuff made use of the muzzle fx bone orientation (because it's a 
			//subobject). It had other problems because of elevation variations the tracers would
			//stay on the ground.
			//tracer->setTransformMatrix(primaryMtx);
			Matrix3D tracerMtx;
			Vector3 pos( primary->x, primary->y, primary->z );
			Vector3 dir( secondary->x - primary->x, secondary->y - primary->y, secondary->z - primary->z );
			dir.Normalize(); //This is fantastically crucial for calling buildTransformMatrix!!!!!
			tracerMtx.buildTransformMatrix( pos, dir );
			tracer->setTransformMatrix( &tracerMtx );
			tracer->setPosition(primary);

			Real speed = m_speed;
			if (speed == 0.0f)
			{
				speed = primarySpeed;
			}

			TracerDrawInterface* tdi = NULL;
			for (DrawModule** d = tracer->getDrawModules(); *d; ++d)
			{
				if ((tdi = (*d)->getTracerDrawInterface()) != NULL)
				{
					tdi->setTracerParms(speed, m_length, m_width, m_color, 1.0f);
				}
			}

			// estimate how long it will take us to get to the destination
			Real dist = calcDist(*primary, *secondary) - m_length;
			Real frames = (dist >= 0.0f && speed >= 0.0f) ? (dist / speed) : 1;
			Int framesAdjusted = REAL_TO_INT_CEIL(frames * m_decayAt);
			tracer->setExpirationDate(TheGameLogic->getFrame() + framesAdjusted);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary and secondary source for this effect"));
		}
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "TracerName",			INI::parseAsciiString,			NULL, offsetof( TracerFXNugget, m_tracerName ) },
			{ "BoneName",				INI::parseAsciiString,			NULL, offsetof( TracerFXNugget, m_boneName ) },
      { "Speed",          INI::parseVelocityReal,     NULL, offsetof( TracerFXNugget, m_speed ) },
      { "DecayAt",        INI::parseReal,             NULL, offsetof( TracerFXNugget, m_decayAt ) },
      { "Length",					INI::parseReal,             NULL, offsetof( TracerFXNugget, m_length ) },
      { "Width",					INI::parseReal,             NULL, offsetof( TracerFXNugget, m_width ) },
      { "Color",					INI::parseRGBColor,					NULL, offsetof( TracerFXNugget, m_color ) },
      { "Probability",		INI::parseReal,             NULL, offsetof( TracerFXNugget, m_probability ) },
			{ 0, 0, 0, 0 }
		};

		TracerFXNugget* nugget = newInstance( TracerFXNugget );	
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString			m_tracerName;
  AsciiString     m_boneName;
  Real            m_speed;
  Real            m_decayAt;
	Real						m_length;
	Real						m_width;
	RGBColor				m_color;
	Real						m_probability;
};  
EMPTY_DTOR(TracerFXNugget)

//-------------------------------------------------------------------------------------------------
class RayEffectFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(RayEffectFXNugget, "RayEffectFXNugget")		
public:

	RayEffectFXNugget()
	{
		m_templateName.clear();
		m_primaryOffset.x = m_primaryOffset.y = m_primaryOffset.z = 0;
		m_secondaryOffset.x = m_secondaryOffset.y = m_secondaryOffset.z = 0;
	}

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * secondary, const Real /*overrideRadius*/ ) const
	{
		const ThingTemplate* tmpl = TheThingFactory->findTemplate(m_templateName);
		DEBUG_ASSERTCRASH(tmpl, ("RayEffect %s not found\n",m_templateName.str()));
		if (primary && secondary && tmpl)
		{
			Coord3D sourcePos = *primary;
			sourcePos.x += m_primaryOffset.x;
			sourcePos.y += m_primaryOffset.y;
			sourcePos.z += m_primaryOffset.z;

			Coord3D targetPos = *secondary;
			targetPos.x += m_secondaryOffset.x;
			targetPos.y += m_secondaryOffset.y;
			targetPos.z += m_secondaryOffset.z;

			TheGameClient->createRayEffectByTemplate(&sourcePos, &targetPos, tmpl);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary AND secondary source for this effect"));
		}
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "Name",									INI::parseAsciiString,			NULL, offsetof( RayEffectFXNugget, m_templateName ) },
			{ "PrimaryOffset",				INI::parseCoord3D,					NULL, offsetof( RayEffectFXNugget, m_primaryOffset ) },
			{ "SecondaryOffset",			INI::parseCoord3D,					NULL, offsetof( RayEffectFXNugget, m_secondaryOffset ) },
			{ 0, 0, 0, 0 }
		};

		RayEffectFXNugget* nugget = newInstance( RayEffectFXNugget ); 
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString			m_templateName;
	Coord3D					m_primaryOffset;
	Coord3D					m_secondaryOffset;
};  
EMPTY_DTOR(RayEffectFXNugget)

//-------------------------------------------------------------------------------------------------
class LightPulseFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(LightPulseFXNugget, "LightPulseFXNugget")		
public:

	LightPulseFXNugget() : m_radius(0), m_increaseFrames(0), m_decreaseFrames(0), m_boundingCirclePct(0)
	{
		m_color.red = m_color.green = m_color.blue = 0;
	}

	virtual void doFXObj(const Object* primary, const Object* /*secondary*/) const
	{
		if (primary)
		{
			Real radius = m_radius;

			if (m_boundingCirclePct > 0)
				radius = (primary->getGeometryInfo().getBoundingCircleRadius() * m_boundingCirclePct);

			TheDisplay->createLightPulse(primary->getPosition(), &m_color, 1, radius, m_increaseFrames, m_decreaseFrames);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary source for this effect"));
		}
	}

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		if (primary)
		{
			TheDisplay->createLightPulse(primary, &m_color, 1, m_radius, m_increaseFrames, m_decreaseFrames);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary source for this effect"));
		}
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "Color",						INI::parseRGBColor,								NULL, offsetof( LightPulseFXNugget, m_color ) },
			{ "Radius",						INI::parseReal,										NULL, offsetof( LightPulseFXNugget, m_radius ) },
			{ "RadiusAsPercentOfObjectSize",		INI::parsePercentToReal,	NULL, offsetof( LightPulseFXNugget, m_boundingCirclePct ) },
			{ "IncreaseTime",			INI::parseDurationUnsignedInt,	NULL, offsetof( LightPulseFXNugget, m_increaseFrames ) },
			{ "DecreaseTime",			INI::parseDurationUnsignedInt,	NULL, offsetof( LightPulseFXNugget, m_decreaseFrames ) },
			{ 0, 0, 0, 0 }
		};

		LightPulseFXNugget* nugget = newInstance( LightPulseFXNugget );	
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	RGBColor			m_color;
	Real					m_radius;
	Real					m_boundingCirclePct;
	UnsignedInt		m_increaseFrames;
	UnsignedInt		m_decreaseFrames;
};  
EMPTY_DTOR(LightPulseFXNugget)

//-------------------------------------------------------------------------------------------------
class ViewShakeFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ViewShakeFXNugget, "ViewShakeFXNugget")		
public:

	ViewShakeFXNugget() : m_shake(View::SHAKE_NORMAL)
	{
	}

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		if (primary)
		{
			if (TheTacticalView)
				TheTacticalView->shake(primary, m_shake);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary source for this effect"));
		}
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "Type",				parseShakeType,								NULL, offsetof( ViewShakeFXNugget, m_shake ) },
			{ 0, 0, 0, 0 }
		};

		ViewShakeFXNugget* nugget = newInstance( ViewShakeFXNugget );	
		parseNugget(ini, instance, nugget, myFieldParse);
	}

protected:
	static void parseShakeType( INI* ini, void *instance, void *store, const void* /*userData*/ )
	{
		static const LookupListRec shakeTypeNames[] = 
		{
			{ "SUBTLE", View::SHAKE_SUBTLE },
			{ "NORMAL", View::SHAKE_NORMAL },
			{ "STRONG", View::SHAKE_STRONG },
			{ "SEVERE", View::SHAKE_SEVERE },
			{ "CINE_EXTREME", View::SHAKE_CINE_EXTREME },
			{ "CINE_INSANE",  View::SHAKE_CINE_INSANE },
			{ 0, 0 }
		};
		*(Int *)store = INI::scanLookupList(ini->getNextToken(), shakeTypeNames);
	}

private:
	View::CameraShakeType m_shake;

};  
EMPTY_DTOR(ViewShakeFXNugget)

//-------------------------------------------------------------------------------------------------
class TerrainScorchFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(TerrainScorchFXNugget, "TerrainScorchFXNugget")		
public:

	TerrainScorchFXNugget() : m_scorch(-1), m_radius(0)
	{
	}

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		if (primary)
		{
			Int scorch = m_scorch;
			if (scorch < 0)
			{
				scorch = GameClientRandomValue( SCORCH_1, SCORCH_4 );
			}
			TheGameClient->addScorch(primary, m_radius, (Scorches)scorch);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary source for this effect"));
		}
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "Type",				parseScorchType,			NULL, offsetof( TerrainScorchFXNugget, m_scorch ) },
			{ "Radius",			INI::parseReal,				NULL, offsetof( TerrainScorchFXNugget, m_radius ) },
			{ 0, 0, 0, 0 }
		};

		TerrainScorchFXNugget* nugget = newInstance( TerrainScorchFXNugget );	
		parseNugget(ini, instance, nugget, myFieldParse);
	}

protected:

	static void parseScorchType( INI* ini, void *instance, void *store, const void* /*userData*/ )
	{
		static const LookupListRec scorchTypeNames[] = 
		{
			{ "SCORCH_1",				SCORCH_1 },
			{ "SCORCH_2",				SCORCH_2 },
			{ "SCORCH_3",				SCORCH_3 },
			{ "SCORCH_4",				SCORCH_4 },
			{ "SHADOW_SCORCH",	SHADOW_SCORCH },
			{ "RANDOM",					-1 },
			{ 0, 0 }
		};
		*(Int *)store = INI::scanLookupList(ini->getNextToken(), scorchTypeNames);
	}

private:
	Int		m_scorch;
	Real	m_radius;
};  
EMPTY_DTOR(TerrainScorchFXNugget)

//-------------------------------------------------------------------------------------------------
class ParticleSystemFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ParticleSystemFXNugget, "ParticleSystemFXNugget")		
public:

	ParticleSystemFXNugget()
	{
		m_name.clear();
		m_count = 1;
		m_radius.setRange(0, 0, GameClientRandomVariable::CONSTANT);
		m_height.setRange(0, 0, GameClientRandomVariable::CONSTANT);
		// -1 means "don't mess with it, just accept the particle-system's defaults"
		m_delay.setRange(-1, -1, GameClientRandomVariable::CONSTANT);
		m_offset.x = m_offset.y = m_offset.z = 0;
		m_orientToObject = false;
		m_attachToObject = false;
		m_createAtGroundHeight = FALSE;
		m_useCallersRadius = FALSE;
		m_ricochet = FALSE;
		m_rotateX = m_rotateY = m_rotateZ = 0;
		m_createBoneAtTarget = FALSE;
		m_targetCoeff = 1.0f;
		m_systemLife = -1;
		m_useTargetOffset = FALSE;
		m_setTargetMatrix = FALSE;
		m_targetOffset.x = m_targetOffset.y = m_targetOffset.z = 0;
		m_onlyIfOnLand = FALSE;
		m_onlyIfOnWater = FALSE;
	}

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* primaryMtx, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real overrideRadius ) const
	{
		if (primary)
		{
			reallyDoFX(primary, primaryMtx, NULL, overrideRadius);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary source for this effect"));
		}
	}

	virtual void doFXObj(const Object* primary, const Object* secondary) const
	{
		if (primary)
		{

			if (m_ricochet && secondary)
			{
				// HERE WE MUST BUILD A MATRIX WHICH WILL ORIENT THE NEW PARTICLE SYSTEM TO FACE AWAY FROM THE SECONDARY OBJECT
				// THE RESULT SHOULD LOOK LIKE THE DIRECTION OF THE "ATTACK" IS CARRIED THROUGH LIKE A RICOCHET
				Real deltaX = primary->getPosition()->x - secondary->getPosition()->x;
				Real deltaY = primary->getPosition()->y - secondary->getPosition()->y;
				Real aimingAngle = atan2(deltaY, deltaX);
				Matrix3D aimingMatrix(1);
				aimingMatrix.Rotate_Z( aimingAngle );

				reallyDoFX(primary->getPosition(), &aimingMatrix, primary, 0.0f);
			}
			else
				// if we have an object, then adjust the offset and direction by the object's transformation
				// matrix, so that (say) an offset of +10 in the z axis "follows" the orientation of the object.
				reallyDoFX(primary->getPosition(), primary->getTransformMatrix(), primary, 0.0f);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary source for this effect"));
		}
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "Name",									INI::parseAsciiString,			NULL, offsetof( ParticleSystemFXNugget, m_name ) },
			{ "Count",								INI::parseInt,							NULL, offsetof( ParticleSystemFXNugget, m_count ) },
			{ "Offset",								INI::parseCoord3D,					NULL, offsetof( ParticleSystemFXNugget, m_offset ) },
			{ "Radius",								INI::parseGameClientRandomVariable,		NULL, offsetof( ParticleSystemFXNugget, m_radius ) },
			{ "Height",								INI::parseGameClientRandomVariable,		NULL, offsetof( ParticleSystemFXNugget, m_height ) },
			{ "InitialDelay",					INI::parseGameClientRandomVariable,		NULL, offsetof( ParticleSystemFXNugget, m_delay ) },
			{ "RotateX",							INI::parseAngleReal,				NULL, offsetof( ParticleSystemFXNugget, m_rotateX ) },
			{ "RotateY",							INI::parseAngleReal,				NULL, offsetof( ParticleSystemFXNugget, m_rotateY ) },
			{ "RotateZ",							INI::parseAngleReal,				NULL, offsetof( ParticleSystemFXNugget, m_rotateZ ) },
			{ "OrientToObject",				INI::parseBool,							NULL, offsetof( ParticleSystemFXNugget, m_orientToObject ) },
			{ "Ricochet",				      INI::parseBool,							NULL, offsetof( ParticleSystemFXNugget, m_ricochet ) },
			{ "AttachToObject",				INI::parseBool,							NULL, offsetof( ParticleSystemFXNugget, m_attachToObject ) },
			{ "CreateAtGroundHeight",	INI::parseBool,							NULL, offsetof( ParticleSystemFXNugget, m_createAtGroundHeight ) },
			{ "UseCallersRadius",			INI::parseBool,							NULL, offsetof( ParticleSystemFXNugget, m_useCallersRadius ) },

			// The Battle for Middle-earth
			{ "AttachToBone",							INI::parseAsciiString,							NULL, offsetof( ParticleSystemFXNugget, m_attachToBone ) },
			{ "CreateBoneOverride",				INI::parseAsciiString,							NULL, offsetof( ParticleSystemFXNugget, m_createBoneOverride ) },
			{ "CreateBoneAtTarget",				INI::parseBool,											NULL, offsetof( ParticleSystemFXNugget, m_createBoneAtTarget ) },
			{ "TargetBoneOverride",				INI::parseAsciiString,							NULL, offsetof( ParticleSystemFXNugget, m_targetBoneOverride ) },
			{ "TargetCoeff",							INI::parseReal,											NULL, offsetof( ParticleSystemFXNugget, m_targetCoeff ) },
			{ "SystemLife",								INI::parseInt,											NULL, offsetof( ParticleSystemFXNugget, m_systemLife ) },
			{ "UseTargetOffset",					INI::parseBool,											NULL, offsetof( ParticleSystemFXNugget, m_useTargetOffset ) },
			{ "SetTargetMatrix",					INI::parseBool,											NULL, offsetof( ParticleSystemFXNugget, m_setTargetMatrix ) },
			{ "TargetOffset",							INI::parseCoord3D,									NULL, offsetof( ParticleSystemFXNugget, m_targetOffset ) },
			{ "OnlyIfOnLand",							INI::parseBool,											NULL, offsetof( ParticleSystemFXNugget, m_onlyIfOnLand ) },
			{ "OnlyIfOnWater",						INI::parseBool,											NULL, offsetof( ParticleSystemFXNugget, m_onlyIfOnWater ) },
			{ 0, 0, 0, 0 }
		};

		ParticleSystemFXNugget* nugget = newInstance( ParticleSystemFXNugget );	
		parseNugget(ini, instance, nugget, myFieldParse);
	}

protected:

	void reallyDoFX(const Coord3D *primary, const Matrix3D* mtx, const Object* thingToAttachTo, Real overrideRadius ) const
	{
		Coord3D offset = m_offset;
		if (mtx)
		{
			adjustVector(&offset, mtx);
		}

		const ParticleSystemTemplate *tmp = TheParticleSystemManager->findTemplate(m_name);
		DEBUG_ASSERTCRASH(tmp, ("ParticleSystem %s not found\n",m_name.str()));
		if (tmp)
		{
			for (Int i = 0; i < m_count; i++ )
			{
				ParticleSystem *sys = TheParticleSystemManager->createParticleSystem(tmp);
				if (sys)
				{
					Coord3D newPos;
					Real radius = m_radius.getValue();
					Real angle = GameClientRandomValueReal( 0.0f, 2.0f * PI );

					newPos.x = primary->x + offset.x + radius * cos(angle);
					newPos.y = primary->y + offset.y + radius * sin(angle);
					if( m_createAtGroundHeight && TheTerrainLogic )
					{
						//old way:
						//newPos.z = TheTerrainLogic->getGrsoundHeight( newPos.x, newPos.y ) + 1;// The plus one prevents scissoring with terrain
						
						//new way: now we allow bridges in the GroundHeight.
						PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination(&newPos);
						newPos.z = TheTerrainLogic->getLayerHeight( newPos.x, newPos.y, layer );
					}
					else
						newPos.z = primary->z + offset.z + m_height.getValue();


					if (m_orientToObject && mtx)
					{
						sys->setLocalTransform(mtx);
					}
					if (m_rotateX != 0.0f)
						sys->rotateLocalTransformX(m_rotateX);
					if (m_rotateY != 0.0f)
						sys->rotateLocalTransformY(m_rotateY);
					if (m_rotateZ != 0.0f)
						sys->rotateLocalTransformZ(m_rotateZ);

					if (m_attachToObject && thingToAttachTo)
						sys->attachToObject(thingToAttachTo);
					else
						sys->setPosition( &newPos );

					Real delayInMsec = m_delay.getValue();
					if (delayInMsec >= 0.0f)
					{
						UnsignedInt delayInFrames = REAL_TO_INT_CEIL(ConvertDurationFromMsecsToFrames(delayInMsec));
						sys->setInitialDelay(delayInFrames);
					}

					if( m_useCallersRadius  &&  overrideRadius )
					{
						ParticleSystemInfo::EmissionVolumeType type = sys->getEmisionVolumeType();

						if( type == ParticleSystemInfo::EmissionVolumeType::SPHERE )
							sys->setEmissionVolumeSphereRadius( overrideRadius );
						else if( type == ParticleSystemInfo::EmissionVolumeType::CYLINDER )
							sys->setEmissionVolumeCylinderRadius( overrideRadius );
					}
				}
			}
		}
	}


private:
	AsciiString			m_name;
	Int							m_count;
	Coord3D					m_offset;
	GameClientRandomVariable	m_radius;
	GameClientRandomVariable	m_height;
	GameClientRandomVariable	m_delay;
	Real						m_rotateX, m_rotateY, m_rotateZ;
	Bool						m_orientToObject;
	Bool						m_attachToObject;
	Bool						m_createAtGroundHeight;
	Bool						m_useCallersRadius;
	Bool						m_ricochet;

	// The Battle for Middle-earth
	/// @todo only read so far
	AsciiString			m_attachToBone;
	AsciiString			m_createBoneOverride;
	Bool						m_createBoneAtTarget;
	AsciiString			m_targetBoneOverride;
	Real						m_targetCoeff;
	Int							m_systemLife;						///< -1 = that of the particle system
	Bool						m_useTargetOffset;
	Bool						m_setTargetMatrix;
	Coord3D					m_targetOffset;
	Bool						m_onlyIfOnLand;
	Bool						m_onlyIfOnWater;
};  
EMPTY_DTOR(ParticleSystemFXNugget)

//-------------------------------------------------------------------------------------------------
class FXListAtBonePosFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(FXListAtBonePosFXNugget, "FXListAtBonePosFXNugget")		
public:

	FXListAtBonePosFXNugget()
	{
		m_fx = NULL;
    m_boneName.clear();
    m_orientToBone = true;
	}

	virtual void doFXPos(const Coord3D *primary, const Matrix3D* primaryMtx, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		DEBUG_CRASH(("You must use the object form for this effect"));
	}

	virtual void doFXObj(const Object* primary, const Object* /*secondary*/) const
	{
		if (primary)
		{
      // first, try the unadorned name.
			doFxAtBones(primary, 0);

      // then, try the 01,02,03...etc names.
			doFxAtBones(primary, 1);
		}
		else
		{
			DEBUG_CRASH(("You must have a primary source for this effect"));
		}
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] = 
		{
			{ "FX",								  	INI::parseFXList,			    NULL, offsetof( FXListAtBonePosFXNugget, m_fx ) },
			{ "BoneName",							INI::parseAsciiString,		NULL, offsetof( FXListAtBonePosFXNugget, m_boneName ) },
			{ "OrientToBone",					INI::parseBool,					  NULL, offsetof( FXListAtBonePosFXNugget, m_orientToBone ) },
			{ 0, 0, 0, 0 }
		};

		FXListAtBonePosFXNugget* nugget = newInstance( FXListAtBonePosFXNugget );	
		parseNugget(ini, instance, nugget, myFieldParse);
	}

protected:

	void doFxAtBones(const Object* obj, Int start) const
	{
    Coord3D bonePos[MAX_BONE_POINTS];
    Matrix3D boneMtx[MAX_BONE_POINTS];

    Drawable* draw = obj->getDrawable();
		if (draw)
		{
			// yes, BONEPOS_CURRENT_CLIENT_ONLY -- this is client-only, so should be safe to do.
			Int count = draw->getCurrentClientBonePositions(m_boneName.str(), start, bonePos, boneMtx, MAX_BONE_POINTS);
			for (Int i = 0; i < count; ++i)
			{
				Coord3D p;
				Matrix3D m;
				obj->convertBonePosToWorldPos(&bonePos[i], &boneMtx[i], &p, &m);
				FXList::doFXPos(m_fx, &p, &m, 0.0f, NULL, 0.0f);
			}
		}
	}

private:

	enum { MAX_BONE_POINTS = 40 };

	const FXList*		m_fx;
  AsciiString     m_boneName;
  Bool            m_orientToBone;
};  
EMPTY_DTOR(FXListAtBonePosFXNugget)

//-------------------------------------------------------------------------------------------------
// The Battle for Middle-earth
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
/// Eva events, by their names in Eva.ini, for the players of each kind.
class EvaEventFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(EvaEventFXNugget, "EvaEventFXNugget")
public:

	EvaEventFXNugget()
	{
		m_evaEventOwner = m_evaEventAlly = m_evaEventEnemy = "None";
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "EvaEventOwner",						INI::parseAsciiString,							NULL, offsetof( EvaEventFXNugget, m_evaEventOwner ) },
			{ "EvaEventAlly",							INI::parseAsciiString,							NULL, offsetof( EvaEventFXNugget, m_evaEventAlly ) },
			{ "EvaEventEnemy",						INI::parseAsciiString,							NULL, offsetof( EvaEventFXNugget, m_evaEventEnemy ) },
			{ 0, 0, 0, 0 }
		};

		EvaEventFXNugget* nugget = newInstance( EvaEventFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString			m_evaEventOwner;
	AsciiString			m_evaEventAlly;
	AsciiString			m_evaEventEnemy;
};
EMPTY_DTOR(EvaEventFXNugget)

//-------------------------------------------------------------------------------------------------
class CameraShakerVolumeFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(CameraShakerVolumeFXNugget, "CameraShakerVolumeFXNugget")
public:

	CameraShakerVolumeFXNugget()
	{
		m_radius = m_durationSeconds = m_amplitudeDegrees = 0.0f;
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "Radius",										INI::parseReal,											NULL, offsetof( CameraShakerVolumeFXNugget, m_radius ) },
			{ "Duration_Seconds",					INI::parseReal,											NULL, offsetof( CameraShakerVolumeFXNugget, m_durationSeconds ) },
			{ "Amplitude_Degrees",				INI::parseReal,											NULL, offsetof( CameraShakerVolumeFXNugget, m_amplitudeDegrees ) },
			{ 0, 0, 0, 0 }
		};

		CameraShakerVolumeFXNugget* nugget = newInstance( CameraShakerVolumeFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	Real						m_radius;
	Real						m_durationSeconds;
	Real						m_amplitudeDegrees;
};
EMPTY_DTOR(CameraShakerVolumeFXNugget)

//-------------------------------------------------------------------------------------------------
class AttachedModelFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(AttachedModelFXNugget, "AttachedModelFXNugget")
public:

	AttachedModelFXNugget()
	{
		m_randomlyRotate = FALSE;
		m_expireTimer = 40;
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "Modelname",								INI::parseAsciiString,							NULL, offsetof( AttachedModelFXNugget, m_modelName ) },
			{ "RandomlyRotate",						INI::parseBool,											NULL, offsetof( AttachedModelFXNugget, m_randomlyRotate ) },
			{ "ExpireTimer",							INI::parseInt,											NULL, offsetof( AttachedModelFXNugget, m_expireTimer ) },
			{ 0, 0, 0, 0 }
		};

		AttachedModelFXNugget* nugget = newInstance( AttachedModelFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString			m_modelName;
	Bool						m_randomlyRotate;
	Int							m_expireTimer;
};
EMPTY_DTOR(AttachedModelFXNugget)

//-------------------------------------------------------------------------------------------------
class CursorParticleSystemFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(CursorParticleSystemFXNugget, "CursorParticleSystemFXNugget")
public:

	CursorParticleSystemFXNugget()
	{
		m_burstCount = 10;
		m_particleLife.setRange(0, 0, GameClientRandomVariable::CONSTANT);
		m_systemLife.setRange(0, 0, GameClientRandomVariable::CONSTANT);
		m_driftVelX.setRange(0, 0, GameClientRandomVariable::CONSTANT);
		m_driftVelY.setRange(0, 0, GameClientRandomVariable::CONSTANT);
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "Anim2DTemplateName",				INI::parseAsciiString,							NULL, offsetof( CursorParticleSystemFXNugget, m_anim2DTemplateName ) },
			{ "BurstCount",								INI::parseUnsignedInt,							NULL, offsetof( CursorParticleSystemFXNugget, m_burstCount ) },
			{ "ParticleLife",							INI::parseGameClientRandomVariable,	NULL, offsetof( CursorParticleSystemFXNugget, m_particleLife ) },
			{ "SystemLife",								INI::parseGameClientRandomVariable,	NULL, offsetof( CursorParticleSystemFXNugget, m_systemLife ) },
			{ "DriftVelX",								INI::parseGameClientRandomVariable,	NULL, offsetof( CursorParticleSystemFXNugget, m_driftVelX ) },
			{ "DriftVelY",								INI::parseGameClientRandomVariable,	NULL, offsetof( CursorParticleSystemFXNugget, m_driftVelY ) },
			{ 0, 0, 0, 0 }
		};

		CursorParticleSystemFXNugget* nugget = newInstance( CursorParticleSystemFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString			m_anim2DTemplateName;
	UnsignedInt			m_burstCount;
	GameClientRandomVariable	m_particleLife;
	GameClientRandomVariable	m_systemLife;
	GameClientRandomVariable	m_driftVelX;
	GameClientRandomVariable	m_driftVelY;
};
EMPTY_DTOR(CursorParticleSystemFXNugget)

//-------------------------------------------------------------------------------------------------
class DynamicDecalFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(DynamicDecalFXNugget, "DynamicDecalFXNugget")
public:

	DynamicDecalFXNugget()
	{
		m_shader = 0;
		m_size = 0.0f;
		m_color.red = m_color.green = m_color.blue = 0.0f;
		m_offset.x = m_offset.y = 0.0f;
		m_orientToObject = TRUE;
		m_opacityStart = m_opacityPeak = m_opacityEnd = 0;
		m_opacityFadeTimeOne = m_opacityPeakTime = m_opacityFadeTimeTwo = 0.0f;
		m_startingDelay = m_lifetime = 0.0f;
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const char *const shaderNames[] = { "ALPHA", "ADDITIVE", NULL };
		static const FieldParse myFieldParse[] =
		{
			{ "DecalName",								INI::parseAsciiString,							NULL, offsetof( DynamicDecalFXNugget, m_decalName ) },
			{ "Shader",										INI::parseIndexList,								shaderNames, offsetof( DynamicDecalFXNugget, m_shader ) },
			{ "Size",											INI::parseReal,											NULL, offsetof( DynamicDecalFXNugget, m_size ) },
			{ "Color",										INI::parseRGBColor,									NULL, offsetof( DynamicDecalFXNugget, m_color ) },
			{ "Offset",										INI::parseCoord2D,									NULL, offsetof( DynamicDecalFXNugget, m_offset ) },
			{ "OrientToObject",						INI::parseBool,											NULL, offsetof( DynamicDecalFXNugget, m_orientToObject ) },
			{ "OpacityStart",							INI::parseUnsignedInt,							NULL, offsetof( DynamicDecalFXNugget, m_opacityStart ) },
			{ "OpacityFadeTimeOne",				INI::parseReal,											NULL, offsetof( DynamicDecalFXNugget, m_opacityFadeTimeOne ) },
			{ "OpacityPeak",							INI::parseUnsignedInt,							NULL, offsetof( DynamicDecalFXNugget, m_opacityPeak ) },
			{ "OpacityPeakTime",					INI::parseReal,											NULL, offsetof( DynamicDecalFXNugget, m_opacityPeakTime ) },
			{ "OpacityFadeTimeTwo",				INI::parseReal,											NULL, offsetof( DynamicDecalFXNugget, m_opacityFadeTimeTwo ) },
			{ "OpacityEnd",								INI::parseUnsignedInt,							NULL, offsetof( DynamicDecalFXNugget, m_opacityEnd ) },
			{ "StartingDelay",						INI::parseReal,											NULL, offsetof( DynamicDecalFXNugget, m_startingDelay ) },
			{ "Lifetime",									INI::parseReal,											NULL, offsetof( DynamicDecalFXNugget, m_lifetime ) },
			{ 0, 0, 0, 0 }
		};

		DynamicDecalFXNugget* nugget = newInstance( DynamicDecalFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString			m_decalName;
	Int							m_shader;
	Real						m_size;
	RGBColor				m_color;
	Coord2D					m_offset;
	Bool						m_orientToObject;
	UnsignedInt			m_opacityStart;
	Real						m_opacityFadeTimeOne;
	UnsignedInt			m_opacityPeak;
	Real						m_opacityPeakTime;
	Real						m_opacityFadeTimeTwo;
	UnsignedInt			m_opacityEnd;
	Real						m_startingDelay;
	Real						m_lifetime;
};
EMPTY_DTOR(DynamicDecalFXNugget)

//-------------------------------------------------------------------------------------------------
class LaserFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(LaserFXNugget, "LaserFXNugget")
public:

	LaserFXNugget()
	{
		m_laserBackwards = FALSE;
		m_targetPositionOffsetFallback.x = m_targetPositionOffsetFallback.y = m_targetPositionOffsetFallback.z = 0.0f;
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "LaserName",								INI::parseAsciiString,							NULL, offsetof( LaserFXNugget, m_laserName ) },
			{ "LaserBackwards",						INI::parseBool,											NULL, offsetof( LaserFXNugget, m_laserBackwards ) },
			{ "TargetPositionOffsetFallback",	INI::parseCoord3D,									NULL, offsetof( LaserFXNugget, m_targetPositionOffsetFallback ) },
			{ 0, 0, 0, 0 }
		};

		LaserFXNugget* nugget = newInstance( LaserFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	AsciiString			m_laserName;
	Bool						m_laserBackwards;
	Coord3D					m_targetPositionOffsetFallback;
};
EMPTY_DTOR(LaserFXNugget)

//-------------------------------------------------------------------------------------------------
class TintDrawableFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(TintDrawableFXNugget, "TintDrawableFXNugget")
public:

	TintDrawableFXNugget()
	{
		m_color.red = m_color.green = m_color.blue = 1.0f;
		m_preColorTime = 2000;
		m_postColorTime = 2000;
		m_sustainedColorTime = 1000;
		m_frequency = 1.0f;
		m_amplitude = 1.0f;
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "Color",										parseTintColor,											NULL, offsetof( TintDrawableFXNugget, m_color ) },
			{ "PreColorTime",							INI::parseUnsignedInt,							NULL, offsetof( TintDrawableFXNugget, m_preColorTime ) },
			{ "PostColorTime",						INI::parseUnsignedInt,							NULL, offsetof( TintDrawableFXNugget, m_postColorTime ) },
			{ "SustainedColorTime",				INI::parseUnsignedInt,							NULL, offsetof( TintDrawableFXNugget, m_sustainedColorTime ) },
			{ "Frequency",								INI::parseReal,											NULL, offsetof( TintDrawableFXNugget, m_frequency ) },
			{ "Amplitude",								INI::parseReal,											NULL, offsetof( TintDrawableFXNugget, m_amplitude ) },
			{ 0, 0, 0, 0 }
		};

		TintDrawableFXNugget* nugget = newInstance( TintDrawableFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

protected:

	/// As INI::parseRGBColor, but the values can be negative: a tint can also take color away.
	static void parseTintColor( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
	{
		static const char *const names[3] = { "R", "G", "B" };
		Real colors[3];
		for (Int i = 0; i < 3; i++)
		{
			Int color = INI::scanInt(ini->getNextSubToken(names[i]));
			if (color < -255 || color > 255)
				throw INI_INVALID_DATA;
			colors[i] = color / 255.0f;
		}
		RGBColor *tint = (RGBColor *)store;
		tint->red = colors[0];
		tint->green = colors[1];
		tint->blue = colors[2];
	}

private:
	RGBColor				m_color;
	UnsignedInt			m_preColorTime;
	UnsignedInt			m_postColorTime;
	UnsignedInt			m_sustainedColorTime;
	Real						m_frequency;
	Real						m_amplitude;
};
EMPTY_DTOR(TintDrawableFXNugget)

//-------------------------------------------------------------------------------------------------
class BuffFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(BuffFXNugget, "BuffFXNugget")
public:

	BuffFXNugget()
	{
		m_buffType = 0;
		m_isComplexBuff = FALSE;
		m_buffThingTemplate = "INVALID_THING";
		m_buffOrcTemplate = "INVALID_THING";
		m_buffInfantryTemplate = "INVALID_THING";
		m_buffCavalryTemplate = "INVALID_THING";
		m_buffTrollTemplate = "INVALID_THING";
		m_buffMumakilTemplate = "INVALID_THING";
		m_buffLifeTime = 0;
		m_extrusion = 1.0f;
		m_color.red = 0.2f;
		m_color.green = 0.4f;
		m_color.blue = 1.0f;
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const char *const buffTypeNames[] = { "DO_NOT_USE_THIS_TYPE", "Healing", "LeaderShip", "GloriousCharge", "Dominate", "Cursed", NULL };
		static const FieldParse myFieldParse[] =
		{
			{ "BuffType",									INI::parseIndexList,								buffTypeNames, offsetof( BuffFXNugget, m_buffType ) },
			{ "IsComplexBuff",						INI::parseBool,											NULL, offsetof( BuffFXNugget, m_isComplexBuff ) },
			{ "BuffThingTemplate",				INI::parseAsciiString,							NULL, offsetof( BuffFXNugget, m_buffThingTemplate ) },
			{ "BuffOrcTemplate",					INI::parseAsciiString,							NULL, offsetof( BuffFXNugget, m_buffOrcTemplate ) },
			{ "BuffInfantryTemplate",			INI::parseAsciiString,							NULL, offsetof( BuffFXNugget, m_buffInfantryTemplate ) },
			{ "BuffCavalryTemplate",			INI::parseAsciiString,							NULL, offsetof( BuffFXNugget, m_buffCavalryTemplate ) },
			{ "BuffTrollTemplate",				INI::parseAsciiString,							NULL, offsetof( BuffFXNugget, m_buffTrollTemplate ) },
			{ "BuffMumakilTemplate",			INI::parseAsciiString,							NULL, offsetof( BuffFXNugget, m_buffMumakilTemplate ) },
			{ "BuffLifeTime",							INI::parseDurationUnsignedInt,			NULL, offsetof( BuffFXNugget, m_buffLifeTime ) },
			{ "Extrusion",								INI::parseReal,											NULL, offsetof( BuffFXNugget, m_extrusion ) },
			{ "Color",										INI::parseRGBColor,									NULL, offsetof( BuffFXNugget, m_color ) },
			{ 0, 0, 0, 0 }
		};

		BuffFXNugget* nugget = newInstance( BuffFXNugget );
		parseNugget(ini, instance, nugget, myFieldParse);
	}

private:
	Int							m_buffType;
	Bool						m_isComplexBuff;
	AsciiString			m_buffThingTemplate;
	AsciiString			m_buffOrcTemplate;
	AsciiString			m_buffInfantryTemplate;
	AsciiString			m_buffCavalryTemplate;
	AsciiString			m_buffTrollTemplate;
	AsciiString			m_buffMumakilTemplate;
	UnsignedInt			m_buffLifeTime;
	Real						m_extrusion;
	RGBColor				m_color;
};
EMPTY_DTOR(BuffFXNugget)

//-------------------------------------------------------------------------------------------------
/// One line instead of a block: bone, particle system, FollowBone:Yes, FXTrigger:name. The last two are optional.
class ParticleSysBoneFXNugget : public FXNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ParticleSysBoneFXNugget, "ParticleSysBoneFXNugget")
public:

	ParticleSysBoneFXNugget() : m_followBone(FALSE), m_fxTrigger(0)
	{
	}

	virtual void doFXPos(const Coord3D * /*primary*/, const Matrix3D* /*primaryMtx*/, const Real /*primarySpeed*/, const Coord3D * /*secondary*/, const Real /*overrideRadius*/ ) const
	{
		/// @todo only read so far
	}

	static void parse(INI *ini, void *instance, void* /*store*/, const void* /*userData*/)
	{
		static const char *const fxTriggerNames[] = { "NONE", "CATAPULT_ROCK", "TREBUCHET_ROCK", NULL };

		AsciiString boneName = ini->getNextAsciiString();
		boneName.toLower();
		AsciiString particleSystem = ini->getNextToken();
		Bool followBone = FALSE;
		Int fxTrigger = 0;

		const char *token = ini->getNextTokenOrNull(ini->getSepsColon());
		if (token && stricmp(token, "FollowBone") == 0)
		{
			followBone = INI::scanBool(ini->getNextToken(ini->getSepsColon()));
			token = ini->getNextTokenOrNull(ini->getSepsColon());
		}
		if (token && stricmp(token, "FXTrigger") == 0)
			fxTrigger = INI::scanIndexList(ini->getNextToken(ini->getSepsColon()), fxTriggerNames);

		ParticleSysBoneFXNugget* nugget = newInstance( ParticleSysBoneFXNugget );
		nugget->m_boneName = boneName;
		nugget->m_particleSystem = particleSystem;
		nugget->m_followBone = followBone;
		nugget->m_fxTrigger = fxTrigger;
		((FXList*)instance)->addFXNugget(nugget);
	}

private:
	AsciiString			m_boneName;
	AsciiString			m_particleSystem;
	Bool						m_followBone;
	Int							m_fxTrigger;
};
EMPTY_DTOR(ParticleSysBoneFXNugget)

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------

/*static*/ const FieldParse *FXList::getFieldParse()
{
	static const FieldParse myFieldParse[] =
	{
		{ "Sound",											SoundFXNugget::parse, 0, 0},
		{ "RayEffect",									RayEffectFXNugget::parse, 0, 0},
		{ "Tracer",											TracerFXNugget::parse, 0, 0},
		{ "LightPulse",									LightPulseFXNugget::parse, 0, 0},
		{ "ViewShake",									ViewShakeFXNugget::parse, 0, 0},
		{ "TerrainScorch",							TerrainScorchFXNugget::parse, 0, 0},
		{ "ParticleSystem",							ParticleSystemFXNugget::parse, 0, 0},
		{ "FXListAtBonePos",						FXListAtBonePosFXNugget::parse, 0, 0},

		// The Battle for Middle-earth
		{ "EvaEvent",												EvaEventFXNugget::parse, 0, 0},
		{ "CameraShakerVolume",							CameraShakerVolumeFXNugget::parse, 0, 0},
		{ "AttachedModel",									AttachedModelFXNugget::parse, 0, 0},
		{ "ParticleSysBone",								ParticleSysBoneFXNugget::parse, 0, 0},
		{ "CursorParticleSystem",						CursorParticleSystemFXNugget::parse, 0, 0},
		{ "DynamicDecal",										DynamicDecalFXNugget::parse, 0, 0},
		{ "Laser",													LaserFXNugget::parse, 0, 0},
		{ "TintDrawable",										TintDrawableFXNugget::parse, 0, 0},
		{ "BuffNugget",											BuffFXNugget::parse, 0, 0},
		{ "CullingInfo",										FXList::parseCullingInfo, 0, 0},
		{ "PlayEvenIfShrouded",							INI::parseBool, NULL, offsetof( FXList, m_playEvenIfShrouded ) },
		{ NULL, NULL, 0, 0 }  // keep this last
	};
	return myFieldParse;
}

//-------------------------------------------------------------------------------------------------
/// CullingInfo = TrackingSeconds:5.0 StartCullingAbove:4 CullAllAbove:8
/*static*/ void FXList::parseCullingInfo(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
{
	FXList *self = (FXList *)instance;
	for (const char *token = ini->getNextTokenOrNull(ini->getSepsColon()); token; token = ini->getNextTokenOrNull(ini->getSepsColon()))
	{
		if (stricmp(token, "TrackingSeconds") == 0)
			self->m_cullTrackingFrames = REAL_TO_UNSIGNEDINT(INI::scanReal(ini->getNextToken(ini->getSepsColon())) * LOGICFRAMES_PER_SECOND);
		else if (stricmp(token, "StartCullingAbove") == 0)
			self->m_cullTrackingMin = INI::scanInt(ini->getNextToken(ini->getSepsColon()));
		else if (stricmp(token, "CullAllAbove") == 0)
			self->m_cullTrackingMax = INI::scanInt(ini->getNextToken(ini->getSepsColon()));
		else
		{
			DEBUG_CRASH(("bad colon spacing, or unexpected token %s in FXList::parseCullingInfo", token));
			throw INI_INVALID_DATA;
		}
	}

	if (self->m_cullTrackingMin == 0 || self->m_cullTrackingMax == 0)
	{
		DEBUG_CRASH(("StartCullingAbove and CullAllAbove must not be 0 in FXList::parseCullingInfo"));
		throw INI_INVALID_DATA;
	}
	if (self->m_cullTrackingMax <= self->m_cullTrackingMin)
		self->m_cullTrackingMax = self->m_cullTrackingMin + 1;
}

//-------------------------------------------------------------------------------------------------
FXList::FXList()
{
	clear();
}

//-------------------------------------------------------------------------------------------------
FXList::~FXList()
{
	clear();
}

//-------------------------------------------------------------------------------------------------
void FXList::clear()
{
	for (FXNuggetList::iterator it = m_nuggets.begin(); it != m_nuggets.end(); ++it)
	{
		if (*it)
			(*it)->deleteInstance();
	}
	m_nuggets.clear();
	m_playEvenIfShrouded = FALSE;
	m_cullTrackingFrames = 0;
	m_cullTrackingMin = 0;
	m_cullTrackingMax = 0;
}

//-------------------------------------------------------------------------------------------------
void FXList::doFXPos(const Coord3D *primary, const Matrix3D* primaryMtx, const Real primarySpeed, const Coord3D *secondary, const Real overrideRadius ) const
{
	if (ThePartitionManager->getShroudStatusForPlayer(ThePlayerList->getLocalPlayer()->getPlayerIndex(), primary) != CELLSHROUD_CLEAR)
		return;

	for (FXNuggetList::const_iterator it = m_nuggets.begin(); it != m_nuggets.end(); ++it)
	{
		(*it)->doFXPos(primary, primaryMtx, primarySpeed, secondary, overrideRadius);
	}
}

//-------------------------------------------------------------------------------------------------
void FXList::doFXObj(const Object* primary, const Object* secondary) const
{
	if (primary && primary->getShroudedStatus(ThePlayerList->getLocalPlayer()->getPlayerIndex()) > OBJECTSHROUD_PARTIAL_CLEAR)
		return;	//the primary object is fogged or shrouded so don't bother with the effect.

	for (FXNuggetList::const_iterator it = m_nuggets.begin(); it != m_nuggets.end(); ++it)
	{

		// HERE THE PRIMARY IS THE GUY RECEIVING THE FX, AND SECONDARY MIGHT BE THE GUY DEALING IT
		(*it)->doFXObj(primary, secondary);
	}
}



//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
FXListStore::FXListStore()
{
}

//-------------------------------------------------------------------------------------------------
FXListStore::~FXListStore()
{
	m_fxmap.clear();
}

//-------------------------------------------------------------------------------------------------
const FXList *FXListStore::findFXList(const char* name) const
{
	if (stricmp(name, "None") == 0)
		return NULL;

  FXListMap::const_iterator it = m_fxmap.find(NAMEKEY(name));
  if (it != m_fxmap.end()) 
	{
		return &(*it).second;
	}
	return NULL;
}

//-------------------------------------------------------------------------------------------------
/*static */ void FXListStore::parseFXListDefinition(INI *ini)
{
	// read the FXList name
	const char *c = ini->getNextToken();
	NameKeyType key = TheNameKeyGenerator->nameToKey(c);
	FXList& fxl = TheFXListStore->m_fxmap[key];
	fxl.clear();
	ini->initFromINI(&fxl, FXList::getFieldParse());
}

//-------------------------------------------------------------------------------------------------
/*static*/ void INI::parseFXListDefinition(INI *ini)
{
	FXListStore::parseFXListDefinition(ini);
}
