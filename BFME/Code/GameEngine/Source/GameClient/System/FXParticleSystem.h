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

// FILE: FXParticleSystem.h ///////////////////////////////////////////////////////////////////////
// Desc:   The particle systems: FXParticleSystem.ini
//
// A system is made of modules: what colors its particles, moves them, draws them and so on. So far
// this only reads them. @todo nothing creates particles from them yet.
//
// The names of the files, the namespace, the classes, the fields and the default values are those of
// the original. Most names of members are not known.
//
// A GameClientRandomVariable has no constructor. The constructors here start it with the constant 0.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __FXPARTICLESYSTEM_H_
#define __FXPARTICLESYSTEM_H_

#include <map>
#include <vector>

#include "Common/AsciiString.h"
#include <subsystem/SubsystemInterface.h>
#include "GameClient/ClientRandomValue.h"
#include "GameClient/ParticleSys.h"		// ParticlePriorityType, MAX_KEYFRAMES

#include "FXParticleSystem/FXPSModuleCategory.h"

class INI;

/// Zero Hour's classes of the same names are outside of it
namespace FXParticleSystem
{

///////////////////////////////////////////////////////////////////////////////////////////////////
// VALUES /////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

enum ParticleShaderType ENUM_INT
{
	INVALID_SHADER = 0, ADDITIVE, ADDITIVE_ALPHA_TEST, ALPHA, ALPHA_TEST, MULTIPLY,
	ADDITIVE_NO_DEPTH_TEST, ALPHA_NO_DEPTH_TEST, W3D_DIFFUSE, W3D_ALPHA, W3D_EMISSIVE
};

enum ParticleType ENUM_INT
{
	INVALID_TYPE = 0, PARTICLE, DRAWABLE, STREAK, VOLUME_PARTICLE, SMUDGE, TERRAIN_PARTICLE
};

enum ParticleRotationType ENUM_INT
{
	INVALID_ROTATION = 0, ROTATION_OFF, ROTATE_X, ROTATE_Y, ROTATE_Z, ROTATE_V
};

enum WindMotionType ENUM_INT
{
	WIND_MOTION_INVALID = 0, WIND_MOTION_NOT_USED, WIND_MOTION_PING_PONG, WIND_MOTION_CIRCULAR
};

struct RGBColorKeyframe
{
	RGBColor color;
	UnsignedInt frame;
};

struct RandomAlphaKeyframe
{
	GameClientRandomVariable var;		///< the range of values at this keyframe
	UnsignedInt frame;
};

///////////////////////////////////////////////////////////////////////////////////////////////////
// MODULES ////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

/// The values of a module in the INI file
class ModuleTemplate
{
public:
	virtual ~ModuleTemplate() { }

	virtual void parse( INI *ini ) = 0;
};

template <ModuleCategory CATEGORY> class CategoryModuleTemplate : public ModuleTemplate
{
};

/// A kind of module that an INI file can choose: "Draw = QuadDraw"
template <ModuleCategory CATEGORY> class CategoryModuleClass
{
public:
	CategoryModuleClass( const char *key ) : m_key(key), m_next(s_first) { s_first = this; }
	virtual ~CategoryModuleClass() { }

	const char *getKey( void ) const { return m_key; }		///< in the INI file: "QuadDraw"

	static const CategoryModuleClass *getFirst( void ) { return s_first; }
	const CategoryModuleClass *getNext( void ) const { return m_next; }

	virtual CategoryModuleTemplate<CATEGORY> *createTemplate( INI *ini ) const = 0;

private:
	const char *m_key;
	const CategoryModuleClass *m_next;

	static const CategoryModuleClass *s_first;
};

template <ModuleCategory CATEGORY> const CategoryModuleClass<CATEGORY> *CategoryModuleClass<CATEGORY>::s_first = NULL;

template <ModuleCategory CATEGORY, class TEMPLATE> class ConcreteModuleClass : public CategoryModuleClass<CATEGORY>
{
public:
	ConcreteModuleClass( const char *key ) : CategoryModuleClass<CATEGORY>( key ) { }

	virtual CategoryModuleTemplate<CATEGORY> *createTemplate( INI *ini ) const
	{
		TEMPLATE *moduleTemplate = NEW TEMPLATE;
		moduleTemplate->parse( ini );
		return moduleTemplate;
	}
};

/// The module DefaultColor, DefaultAlpha, ...: most categories have one
template <ModuleCategory CATEGORY> class DefaultModuleTemplate;

extern const char *const ParticleShaderTypeNames[];
extern const char *const ParticleRotationTypeNames[];

// Color -------------------------------------------------------------------------------------------

/// The colors over the life of a particle
struct DefaultColorModuleInfo
{
	DefaultColorModuleInfo( void );

	RGBColorKeyframe m_colorKey[ MAX_KEYFRAMES ];
	GameClientRandomVariable m_colorScale;		///< color coefficient
};

template <> class DefaultModuleTemplate<CAT_COLOR> : public CategoryModuleTemplate<CAT_COLOR>, public DefaultColorModuleInfo
{
public:
	virtual void parse( INI *ini );

	static void parseRGBColorKeyframe( INI *ini, void *instance, void *store, const void *userData );
};

// Alpha -------------------------------------------------------------------------------------------

/// The opacity over the life of a particle
struct DefaultAlphaModuleInfo
{
	DefaultAlphaModuleInfo( void );

	RandomAlphaKeyframe m_alphaKey[ MAX_KEYFRAMES ];
};

template <> class DefaultModuleTemplate<CAT_ALPHA> : public CategoryModuleTemplate<CAT_ALPHA>, public DefaultAlphaModuleInfo
{
public:
	virtual void parse( INI *ini );

	static void parseRandomKeyframe( INI *ini, void *instance, void *store, const void *userData );
};

// Update ------------------------------------------------------------------------------------------

/// Changes the size and the angle of particles
struct DefaultUpdateModuleInfo
{
	DefaultUpdateModuleInfo( void );

	GameClientRandomVariable m_sizeRate;		///< rate of change of size
	GameClientRandomVariable m_sizeRateDamping;		///< damping of size change
	GameClientRandomVariable m_angleZ;		///< initial angle around Z axis
	GameClientRandomVariable m_angularRateZ;		///< rate of change of the angle
	GameClientRandomVariable m_angularDamping;		///< angular velocity damping coefficient
	ParticleRotationType m_rotation;
};

template <> class DefaultModuleTemplate<CAT_UPDATE> : public CategoryModuleTemplate<CAT_UPDATE>, public DefaultUpdateModuleInfo
{
public:
	virtual void parse( INI *ini );
};

/// The same for particles that are models, with a size for each axis
struct RenderObjectUpdateModuleInfo
{
	RenderObjectUpdateModuleInfo( void );

	GameClientRandomVariable m_startSizeX;
	GameClientRandomVariable m_startSizeY;
	GameClientRandomVariable m_startSizeZ;
	GameClientRandomVariable m_sizeRateX;
	GameClientRandomVariable m_sizeRateY;
	GameClientRandomVariable m_sizeRateZ;
	GameClientRandomVariable m_sizeDampingX;
	GameClientRandomVariable m_sizeDampingY;
	GameClientRandomVariable m_sizeDampingZ;
	GameClientRandomVariable m_angleZ;
	GameClientRandomVariable m_angularRateZ;
	GameClientRandomVariable m_angularDamping;
	ParticleRotationType m_rotation;
};

class RenderObjectUpdateModuleTemplate : public CategoryModuleTemplate<CAT_UPDATE>, public RenderObjectUpdateModuleInfo
{
public:
	virtual void parse( INI *ini );
};

// Physics -----------------------------------------------------------------------------------------

/// Moves particles
struct DefaultPhysicsModuleInfo
{
	DefaultPhysicsModuleInfo( void );

	Real m_gravity;		///< gravity acceleration (global Z)
	GameClientRandomVariable m_velocityDamping;		///< velocity damping factor
	Coord3D m_driftVelocity;		///< additional velocity added to all particles
};

template <> class DefaultModuleTemplate<CAT_PHYSICS> : public CategoryModuleTemplate<CAT_PHYSICS>, public DefaultPhysicsModuleInfo
{
public:
	virtual void parse( INI *ini );
};

// Emission velocity: the speed and direction at which particles start -----------------------------

struct EmissionVelocityInfo
{
};

/// Particles start with a speed for each axis
struct OrthoEmissionVelocityInfo : public EmissionVelocityInfo
{
	OrthoEmissionVelocityInfo( void );

	GameClientRandomVariable m_x;		///< initial speed along X axis
	GameClientRandomVariable m_y;		///< initial speed along Y axis
	GameClientRandomVariable m_z;		///< initial speed along Z axis
};

class OrthoEmissionVelocityModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VELOCITY>, public OrthoEmissionVelocityInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start in any direction
struct SphericalEmissionVelocityInfo : public EmissionVelocityInfo
{
	SphericalEmissionVelocityInfo( void );

	GameClientRandomVariable m_speed;		///< initial speed along random radial direction
};

class SphericalEmissionVelocityModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VELOCITY>, public SphericalEmissionVelocityInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start in any direction, but upwards. It has the values of SphericalEmissionVelocity.
class HemisphericalEmissionVelocityModuleTemplate : public SphericalEmissionVelocityModuleTemplate
{
};

/// Particles start from an axis
struct CylindricalEmissionVelocityInfo : public EmissionVelocityInfo
{
	CylindricalEmissionVelocityInfo( void );

	GameClientRandomVariable m_radial;		///< initial speed in the disk
	GameClientRandomVariable m_normal;		///< initial speed perpendicular to disk
};

class CylindricalEmissionVelocityModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VELOCITY>, public CylindricalEmissionVelocityInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start away from the emission volume
struct OutwardEmissionVelocityInfo : public EmissionVelocityInfo
{
	OutwardEmissionVelocityInfo( void );

	GameClientRandomVariable m_speed;		///< speed outward from emission volume
	GameClientRandomVariable m_otherSpeed;		///< speed along "other" axis, such as cylinder length
};

class OutwardEmissionVelocityModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VELOCITY>, public OutwardEmissionVelocityInfo
{
public:
	virtual void parse( INI *ini );
};

// Emission volume: where particles start, relative to the position and orientation of the system ---

struct EmissionVolumeInfo
{
	EmissionVolumeInfo( void );

	Bool m_isHollow;		///< if true, only create particles at boundary of volume
};

/// Particles start at a point
struct PointEmissionVolumeInfo : public EmissionVolumeInfo
{
};

class PointEmissionVolumeModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VOLUME>, public PointEmissionVolumeInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start on a line
struct LineEmissionVolumeInfo : public EmissionVolumeInfo
{
	LineEmissionVolumeInfo( void );

	Coord3D m_startPoint;
	Coord3D m_endPoint;
};

class LineEmissionVolumeModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VOLUME>, public LineEmissionVolumeInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start in a box
struct BoxEmissionVolumeInfo : public EmissionVolumeInfo
{
	BoxEmissionVolumeInfo( void );

	Coord3D m_halfSize;
};

class BoxEmissionVolumeModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VOLUME>, public BoxEmissionVolumeInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start in a sphere
struct SphereEmissionVolumeInfo : public EmissionVolumeInfo
{
	SphereEmissionVolumeInfo( void );

	Real m_radius;
};

class SphereEmissionVolumeModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VOLUME>, public SphereEmissionVolumeInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start in a cylinder
struct CylinderEmissionVolumeInfo : public EmissionVolumeInfo
{
	CylinderEmissionVolumeInfo( void );

	Real m_radius;
	Real m_length;
	Coord3D m_offset;
};

class CylinderEmissionVolumeModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VOLUME>, public CylinderEmissionVolumeInfo
{
public:
	virtual void parse( INI *ini );
};

/// Particles start on a line made of three waves
struct LightningEmissionInfo : public EmissionVolumeInfo
{
	LightningEmissionInfo( void );

	Coord3D m_startPoint;
	Coord3D m_endPoint;
	GameClientRandomVariable m_amplitude1;
	GameClientRandomVariable m_frequency1;
	GameClientRandomVariable m_phase1;
	GameClientRandomVariable m_amplitude2;
	GameClientRandomVariable m_frequency2;
	GameClientRandomVariable m_phase2;
	GameClientRandomVariable m_amplitude3;
	GameClientRandomVariable m_frequency3;
	GameClientRandomVariable m_phase3;
};

class LightningEmissionModuleTemplate : public CategoryModuleTemplate<CAT_EMISSION_VOLUME>, public LightningEmissionInfo
{
public:
	virtual void parse( INI *ini );
};

// Draw --------------------------------------------------------------------------------------------

/// Draws particles as the type of the system says
struct DefaultDrawModuleInfo
{
};

template <> class DefaultModuleTemplate<CAT_DRAW> : public CategoryModuleTemplate<CAT_DRAW>, public DefaultDrawModuleInfo
{
public:
	virtual void parse( INI *ini );
};

/// Draws butterflies
struct ButterflyDrawModuleInfo
{
};

class ButterflyDrawModuleTemplate : public CategoryModuleTemplate<CAT_DRAW>, public ButterflyDrawModuleInfo
{
public:
	virtual void parse( INI *ini );
};

/// Draws lightning
struct LightningDrawModuleInfo
{
	LightningDrawModuleInfo( void );

	GameClientRandomVariable m_offsetX;
	GameClientRandomVariable m_offsetY;
	GameClientRandomVariable m_offsetZ;
	Real m_multiChance;
	Bool m_tileTexture;
};

class LightningDrawModuleTemplate : public CategoryModuleTemplate<CAT_DRAW>, public LightningDrawModuleInfo
{
public:
	virtual void parse( INI *ini );
};

/// Draws rectangles
struct QuadDrawModuleInfo
{
};

class QuadDrawModuleTemplate : public CategoryModuleTemplate<CAT_DRAW>, public QuadDrawModuleInfo
{
public:
	virtual void parse( INI *ini );
};

/// Draws models
struct RenderObjectDrawModuleInfo
{
	enum { MAX_RENDER_GROUPS = 3 };

	struct RenderGroup
	{
		AsciiString m_name;							///< RenderGroup1
		Int m_numObjects;								///< NumObjects1
		Real m_percent;									///< Percent1
		ParticleShaderType m_shader;		///< Shader1
	};

	RenderObjectDrawModuleInfo( void );

	Bool m_sinkOnTerrainCollision;
	Real m_sinkRate;
	Bool m_multiRenderObjects;
	RenderGroup m_renderGroups[ MAX_RENDER_GROUPS ];
};

class RenderObjectDrawModuleTemplate : public CategoryModuleTemplate<CAT_DRAW>, public RenderObjectDrawModuleInfo
{
public:
	virtual void parse( INI *ini );
};

/// Draws streaks
struct StreakDrawModuleInfo
{
};

class StreakDrawModuleTemplate : public CategoryModuleTemplate<CAT_DRAW>, public StreakDrawModuleInfo
{
public:
	virtual void parse( INI *ini );
};

// Wind --------------------------------------------------------------------------------------------

/// The wind that moves particles
struct WindModuleInfo
{
	WindModuleInfo( void );

	WindMotionType m_windMotion;
	Real m_windStrength;
	Real m_windFullStrengthDist;		///< full strength up to this distance
	Real m_windZeroStrengthDist;		///< no wind from this distance
	Real m_windAngleChangeMin;
	Real m_windAngleChangeMax;
	Real m_windPingPongStartAngleMin;
	Real m_windPingPongStartAngleMax;
	Real m_windPingPongEndAngleMin;
	Real m_windPingPongEndAngleMax;
	Real m_turbulenceAmplitude;
	Real m_turbulenceFrequency;
};

template <> class DefaultModuleTemplate<CAT_WIND> : public CategoryModuleTemplate<CAT_WIND>, public WindModuleInfo
{
public:
	virtual void parse( INI *ini );
};

// Event -------------------------------------------------------------------------------------------

struct EventModuleInfo
{
	EventModuleInfo( void ) : m_perParticle(TRUE), m_killAfterEvent(TRUE) { }

	Bool m_perParticle;					///< happens to each particle, not to the system
	Bool m_killAfterEvent;
};

/// Plays an effect after some time
struct LifeEventModuleInfo : public EventModuleInfo
{
	LifeEventModuleInfo( void );

	AsciiString m_eventFXName;		///< name of the FXList, which is read later
	GameClientRandomVariable m_eventTime;
};

class LifeEventModuleTemplate : public CategoryModuleTemplate<CAT_EVENT>, public LifeEventModuleInfo
{
public:
	virtual void parse( INI *ini );

	static void parseEventFXListName( INI *ini, void *instance, void *store, const void *userData );
};

/// Plays an effect when particles hit the ground
struct TerrainCollisionModuleInfo : public EventModuleInfo
{
	TerrainCollisionModuleInfo( void );

	AsciiString m_eventFXName;		///< name of the FXList, which is read later
	GameClientRandomVariable m_heightOffset;
	Bool m_orientFXToTerrain;
};

class TerrainCollisionModuleTemplate : public CategoryModuleTemplate<CAT_EVENT>, public TerrainCollisionModuleInfo
{
public:
	virtual void parse( INI *ini );

	static void parseEventFXListName( INI *ini, void *instance, void *store, const void *userData );
};

///////////////////////////////////////////////////////////////////////////////////////////////////
// SYSTEMS ///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

/// The values of a system that belong to no module, in the INI file the part "System"
struct ParticleSystemInfo
{
	ParticleSystemInfo( void );

	ParticlePriorityType m_priority;
	Bool m_isOneShot;		///< if true, destroy system after one burst has occurred
	ParticleShaderType m_shaderType;		///< how the particles are rendered
	ParticleType m_particleType;
	AsciiString m_particleTypeName;		///< if DRAWABLE, name of the Drawable, otherwise of the texture
	AsciiString m_slaveSystemName;		///< if non-empty, create a system whose particles track this system's
	Coord3D m_slavePosOffset;		///< positional offset of slave particles relative to master's
	AsciiString m_attachedSystemName;		///< if non-empty, create a system attached to each particle of this system
	GameClientRandomVariable m_lifetime;		///< lifetime of emitted particles
	UnsignedInt m_systemLifetime;		///< lifetime of the particle system
	UnsignedInt m_sortLevel;
	GameClientRandomVariable m_startSize;		///< initial size of emitted particles
	GameClientRandomVariable m_startSizeRate;		///< change in start size of emitted particles
	GameClientRandomVariable m_burstDelay;		///< time between particle emissions
	GameClientRandomVariable m_burstCount;		///< number of particles emitted per burst
	GameClientRandomVariable m_initialDelay;		///< delay before particles begin emitting
	Bool m_isGroundAligned;
	Bool m_isEmitAboveGroundOnly;
	Bool m_isParticleUpTowardsEmitter;
	Bool m_useMaximumHeight;
};

class ParticleSystemTemplate : public ParticleSystemInfo
{
public:
	ParticleSystemTemplate( const AsciiString& name );
	~ParticleSystemTemplate();

	const AsciiString& getName( void ) const { return m_name; }

	void parseDefinition( INI *ini );			///< replaces all values that it had

	static void parse( INI *ini, void *instance, void *store, const void *userData );		///< the part "System"

private:
	ParticleSystemTemplate( const ParticleSystemTemplate& );							// not implemented
	ParticleSystemTemplate& operator=( const ParticleSystemTemplate& );		// not implemented

	void clear( void );

	template <ModuleCategory CATEGORY> static void parseModule( INI *ini, void *instance, void *store, const void *userData );
	static void parseEvent( INI *ini, void *instance, void *store, const void *userData );

	AsciiString m_name;

	// NULL if the INI file has none
	CategoryModuleTemplate<CAT_COLOR> *m_color;
	CategoryModuleTemplate<CAT_ALPHA> *m_alpha;
	CategoryModuleTemplate<CAT_UPDATE> *m_update;
	CategoryModuleTemplate<CAT_PHYSICS> *m_physics;
	CategoryModuleTemplate<CAT_EMISSION_VELOCITY> *m_emissionVelocity;
	CategoryModuleTemplate<CAT_EMISSION_VOLUME> *m_emissionVolume;
	CategoryModuleTemplate<CAT_DRAW> *m_draw;
	CategoryModuleTemplate<CAT_WIND> *m_wind;
	std::vector<CategoryModuleTemplate<CAT_EVENT> *> m_events;
};

class ParticleSystemManager : public SubsystemInterface
{
public:
	virtual ~ParticleSystemManager();

	virtual void init( void );
	virtual void reset( void ) { }			///< the templates stay
	virtual void update( void ) { }

	const ParticleSystemTemplate *findTemplate( const AsciiString& name ) const;		///< NULL if there is none
	ParticleSystemTemplate *newTemplate( const AsciiString& name );

	static void parseParticleSystemDefinition( INI *ini );

private:
	static void staticInitModules( void );

	typedef std::map<AsciiString, ParticleSystemTemplate *> TemplateMap;
	TemplateMap m_templateMap;
};

} // namespace FXParticleSystem

extern FXParticleSystem::ParticleSystemManager *TheFXParticleSystemManager;

#endif // __FXPARTICLESYSTEM_H_
