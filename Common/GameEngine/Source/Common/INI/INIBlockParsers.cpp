/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// FILE: INIBlockParsers.cpp //////////////////////////////////////////////////////////////////////
// Desc:   The blocks the INI files of the game can contain
///////////////////////////////////////////////////////////////////////////////////////////////////

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/INI.h"
#include "Common/INIBlockParsers.h"
#include "GameClient/KeyDefs.h"
#include "GameClient/MetaEvent.h"
#include "GameLogic/ScriptEngine.h"

extern void parseReallyLowMHz( INI* ini);		// GameLOD.cpp
extern void parseAudioLowMHz( INI* ini);		// GameLOD.cpp
extern void parseAudioLODDefinition( INI* ini);		// GameLOD.cpp
extern void parsePredefinedEvaEvent( INI* ini);		// Eva.cpp (the names of these three are guessed)
extern void parseNewEvaEvent( INI* ini);		// Eva.cpp
extern void parseMiscEvaData( INI* ini);		// Eva.cpp

//-------------------------------------------------------------------------------------------------
/** This is the table of data types we can have in INI files.  To add a new data type
	* block make a new entry in this table and add an appropriate parsing function */
//-------------------------------------------------------------------------------------------------
static BlockParse theTypeTable[] =
{
	{ NULL, "AIData",							INI::parseAIDataDefinition },
	{ NULL, "Animation",						INI::parseAnim2DDefinition },
	{ NULL, "Armor",							INI::parseArmorDefinition },
	{ NULL, "AudioEvent",						INI::parseAudioEventDefinition },
	{ NULL, "AudioSettings",					INI::parseAudioSettingsDefinition },
	{ NULL, "Bridge",							INI::parseTerrainBridgeDefinition },
	{ NULL, "Campaign",						INI::parseCampaignDefinition },
	{ NULL, "CommandButton",					INI::parseCommandButtonDefinition },
	{ NULL, "CommandMap",						INI::parseMetaMapDefinition },
	{ NULL, "DebugCommandMap",				MetaMap::parseDebugMetaMap },	// The Battle for Middle-earth
	{ NULL, "CommandSet",						INI::parseCommandSetDefinition },
	{ NULL, "ControlBarScheme",				INI::parseControlBarSchemeDefinition },
	{ NULL, "ControlBarResizer",				INI::parseControlBarResizerDefinition },
	{ NULL, "CrateData",						INI::parseCrateTemplateDefinition },
	{ NULL, "Credits",						INI::parseCredits },
	{ NULL, "WindowTransition",				INI::parseWindowTransitions },
	{ NULL, "DamageFX",						INI::parseDamageFXDefinition },
	{ NULL, "DialogEvent",					INI::parseDialogDefinition },
	{ NULL, "DrawGroupInfo",					INI::parseDrawGroupNumberDefinition },
	{ NULL, "EvaEvent",						INI::parseEvaEvent },
	{ NULL, "PredefinedEvaEvent",	parsePredefinedEvaEvent },	// The Battle for Middle-earth
	{ NULL, "NewEvaEvent",				parseNewEvaEvent },					// The Battle for Middle-earth
	{ NULL, "MiscEvaData",				parseMiscEvaData },					// The Battle for Middle-earth
	{ NULL, "FXList",							INI::parseFXListDefinition },
	{ NULL, "GameData",						INI::parseGameDataDefinition },
	{ NULL, "InGameUI",						INI::parseInGameUIDefinition },
	{ NULL, "Locomotor",						INI::parseLocomotorTemplateDefinition },
	{ NULL, "Language",						INI::parseLanguageDefinition },
	{ NULL, "MapCache",						INI::parseMapCacheDefinition },
	{ NULL, "MapData",						INI::parseMapDataDefinition },
	{ NULL, "MappedImage",					INI::parseMappedImageDefinition },
	{ NULL, "MiscAudio",						INI::parseMiscAudio },
	{ NULL, "Mouse",							INI::parseMouseDefinition },
	{ NULL, "MouseCursor",					INI::parseMouseCursorDefinition },
	{ NULL, "MultiplayerColor",				INI::parseMultiplayerColorDefinition },
	{ NULL, "OnlineChatColors",				INI::parseOnlineChatColorDefinition },
	{ NULL, "MultiplayerSettings",			INI::parseMultiplayerSettingsDefinition },
	{ NULL, "MusicTrack",						INI::parseMusicTrackDefinition },
	{ NULL, "Object",							INI::parseObjectDefinition },
	{ NULL, "ChildObject",					INI::parseChildObjectDefinition },	// The Battle for Middle-earth
	{ NULL, "ObjectCreationList",				INI::parseObjectCreationListDefinition },
	{ NULL, "ObjectReskin",					INI::parseObjectReskinDefinition },
	{ NULL, "ParticleSystem",					INI::parseParticleSystemDefinition },
	{ NULL, "PlayerTemplate",					INI::parsePlayerTemplateDefinition },
	{ NULL, "Road",							INI::parseTerrainRoadDefinition },
	{ NULL, "Science",						INI::parseScienceDefinition },
	{ NULL, "Rank",							INI::parseRankDefinition },
	{ NULL, "SpecialPower",					INI::parseSpecialPowerDefinition },
	{ NULL, "ShellMenuScheme",				INI::parseShellMenuSchemeDefinition },
	{ NULL, "Terrain",						INI::parseTerrainDefinition },
	{ NULL, "Upgrade",						INI::parseUpgradeDefinition },
	{ NULL, "Video",							INI::parseVideoDefinition },
	{ NULL, "WaterSet",						INI::parseWaterSettingDefinition },
	{ NULL, "WaterTransparency",				INI::parseWaterTransparencyDefinition },
	{ NULL, "Weapon",							INI::parseWeaponTemplateDefinition },
	{ NULL, "WebpageURL",						INI::parseWebpageURLDefinition },
	{ NULL, "HeaderTemplate",					INI::parseHeaderTemplateDefinition },
	{ NULL, "StaticGameLOD",					INI::parseStaticGameLODDefinition },
	{ NULL, "DynamicGameLOD",					INI::parseDynamicGameLODDefinition },
	{ NULL, "LODPreset",						INI::parseLODPreset },
	{ NULL, "BenchProfile",					INI::parseBenchProfile },
	{ NULL, "ReallyLowMHz",					parseReallyLowMHz },
	{ NULL, "AudioLOD",							parseAudioLODDefinition },	// The Battle for Middle-earth
	{ NULL, "AudioLowMHz",					parseAudioLowMHz },					// The Battle for Middle-earth
	{ NULL, "StreamedSound",				INI::parseStreamedSoundDefinition },	// The Battle for Middle-earth
	{ NULL, "AmbientStream",				INI::parseAmbientStreamDefinition },	// The Battle for Middle-earth
	{ NULL, "AnimationSoundClientBehaviorGlobalSetting",	INI::parseAnimationSoundGlobalSettingDefinition },	// The Battle for Middle-earth
	{ NULL, "MultiplayerStartingMoneyChoice",	INI::parseMultiplayerStartingMoneyChoiceDefinition },
	{ NULL, "Weather",						INI::parseWeatherDefinition },
#ifdef RTS_GAME_ZEROHOUR
	{ NULL, "ChallengeGenerals",				INI::parseChallengeModeDefinition },
#endif
	{ NULL, "ScriptAction",					ScriptEngine::parseScriptAction },
	{ NULL, "ScriptCondition",				ScriptEngine::parseScriptCondition },

	{ NULL, NULL, NULL },		// keep this last!
};

//-------------------------------------------------------------------------------------------------
void registerINIBlockParsers( void )
{
	registerBlockParses( theTypeTable );
#ifdef RTS_GAME_GENERALS
	theINILinesEndWithSpace = TRUE;
#endif
}
