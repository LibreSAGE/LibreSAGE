/*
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

// FILE: ModuleFactory.cpp ////////////////////////////////////////////////////////////////////////
// Author: Colin Day, September 2001
// Desc:	 TheModuleFactory is where we actually instance modules for objects
//				 and drawbles.  Those modules are things such as an UpdateModule
//			   or DamageModule or DrawModule etc.
//	
//				 TheModuleFactory will contain a list of ModuleTemplates, when we
//				 request a new module, we will look for that template in our
//				 list and create it
//
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/Module.h"
#include "Common/ModuleFactory.h"
#include "Common/NameKeyGenerator.h"

// behavior includes
#include "GameLogic/Module/AutoHealBehavior.h"
#include "GameLogic/Module/BehaviorModule.h"
#include "GameLogic/Module/BridgeBehavior.h"
#include "GameLogic/Module/BridgeScaffoldBehavior.h"
#include "GameLogic/Module/BridgeTowerBehavior.h"
#include "GameLogic/Module/DumbProjectileBehavior.h"
#include "GameLogic/Module/InstantDeathBehavior.h"
#include "GameLogic/Module/SlowDeathBehavior.h"
#include "GameLogic/Module/HelicopterSlowDeathUpdate.h"
#include "GameLogic/Module/NeutronMissileSlowDeathUpdate.h"
#include "GameLogic/Module/CaveContain.h"
#include "GameLogic/Module/OpenContain.h"
#include "GameLogic/Module/OverchargeBehavior.h"
#include "GameLogic/Module/HealContain.h"
#include "GameLogic/Module/GarrisonContain.h"
#include "GameLogic/Module/RailedTransportContain.h"
#include "GameLogic/Module/TransportContain.h"
#include "GameLogic/Module/MobNexusContain.h"
#include "GameLogic/Module/TunnelContain.h"
#include "GameLogic/Module/OverlordContain.h"
#include "GameLogic/Module/ParachuteContain.h"
#ifdef ALLOW_SURRENDER
#include "GameLogic/Module/POWTruckBehavior.h"
#include "GameLogic/Module/PrisonBehavior.h"
#include "GameLogic/Module/PropagandaCenterBehavior.h"
#endif 
#include "GameLogic/Module/PropagandaTowerBehavior.h"
#include "GameLogic/Module/FireWeaponWhenDamagedBehavior.h"
#include "GameLogic/Module/FireWeaponWhenDeadBehavior.h"
#include "GameLogic/Module/GenerateMinefieldBehavior.h"
#include "GameLogic/Module/ParkingPlaceBehavior.h"
#include "GameLogic/Module/PoisonedBehavior.h"
#include "GameLogic/Module/RebuildHoleBehavior.h"
#include "GameLogic/Module/SupplyWarehouseCripplingBehavior.h"
#include "GameLogic/Module/TechBuildingBehavior.h"
#include "GameLogic/Module/MinefieldBehavior.h"
#include "GameLogic/Module/JetSlowDeathBehavior.h"

// die includes
#include "GameLogic/Module/CreateCrateDie.h"
#include "GameLogic/Module/CreateObjectDie.h"
#include "GameLogic/Module/CrushDie.h"
#include "GameLogic/Module/DamDie.h"
#include "GameLogic/Module/DestroyDie.h"
#include "GameLogic/Module/EjectPilotDie.h"
#include "GameLogic/Module/FXListDie.h"
#include "GameLogic/Module/RebuildHoleExposeDie.h"
#include "GameLogic/Module/SpecialPowerCompletionDie.h"
#include "GameLogic/Module/UpgradeDie.h"
#include "GameLogic/Module/KeepObjectDie.h"

// logic update includes
#include "GameLogic/Module/AIUpdate.h"
#include "GameLogic/Module/AssistedTargetingUpdate.h"
#include "GameLogic/Module/BaseRegenerateUpdate.h"
#include "GameLogic/Module/BoneFXUpdate.h"
#include "GameLogic/Module/ChinookAIUpdate.h"
#include "GameLogic/Module/DefaultProductionExitUpdate.h"
#include "GameLogic/Module/DeletionUpdate.h"
#include "GameLogic/Module/DeliverPayloadAIUpdate.h"
#include "GameLogic/Module/DozerAIUpdate.h"
#include "GameLogic/Module/DynamicGeometryInfoUpdate.h"
#include "GameLogic/Module/DynamicShroudClearingRangeUpdate.h"
#include "GameLogic/Module/EnemyNearUpdate.h"
#include "GameLogic/Module/FireSpreadUpdate.h"
#include "GameLogic/Module/FirestormDynamicGeometryInfoUpdate.h"
#include "GameLogic/Module/FireWeaponUpdate.h"
#include "GameLogic/Module/FlammableUpdate.h"
#include "GameLogic/Module/FloatUpdate.h"
#include "GameLogic/Module/TensileFormationUpdate.h"
#include "GameLogic/Module/HackInternetAIUpdate.h"
#include "GameLogic/Module/DeployStyleAIUpdate.h"
#include "GameLogic/Module/AssaultTransportAIUpdate.h"
#include "GameLogic/Module/HeightDieUpdate.h"
#include "GameLogic/Module/HordeUpdate.h"
#include "GameLogic/Module/JetAIUpdate.h"
#include "GameLogic/Module/LaserUpdate.h"
#include "GameLogic/Module/PointDefenseLaserUpdate.h"
#include "GameLogic/Module/CleanupHazardUpdate.h"
#include "GameLogic/Module/AutoFindHealingUpdate.h"
#include "GameLogic/Module/CommandButtonHuntUpdate.h"
#include "GameLogic/Module/PilotFindVehicleUpdate.h"
#include "GameLogic/Module/DemoTrapUpdate.h"
#include "GameLogic/Module/ParticleUplinkCannonUpdate.h"
#include "GameLogic/Module/BaikonurLaunchPower.h"
#include "GameLogic/Module/BattlePlanUpdate.h"
#include "GameLogic/Module/LifetimeUpdate.h"
#include "GameLogic/Module/RadiusDecalUpdate.h"
#include "GameLogic/Module/AutoDepositUpdate.h"
#include "GameLogic/Module/MissileAIUpdate.h"
#include "GameLogic/Module/NeutronMissileUpdate.h"
#include "GameLogic/Module/OCLUpdate.h"
#include "GameLogic/Module/PhysicsUpdate.h"
#ifdef ALLOW_SURRENDER
#include "GameLogic/Module/POWTruckAIUpdate.h"
#endif
#include "GameLogic/Module/ProductionUpdate.h"
#include "GameLogic/Module/ProjectileStreamUpdate.h"
#include "GameLogic/Module/ProneUpdate.h"
#include "GameLogic/Module/QueueProductionExitUpdate.h"
#include "GameLogic/Module/RadarUpdate.h"
#include "GameLogic/Module/RepairDockUpdate.h"
#ifdef ALLOW_SURRENDER
#include "GameLogic/Module/PrisonDockUpdate.h"
#endif
#include "GameLogic/Module/RailedTransportDockUpdate.h"
#include "GameLogic/Module/RailedTransportAIUpdate.h"
#include "GameLogic/Module/RailroadGuideAIUpdate.h"
#include "GameLogic/Module/SlavedUpdate.h"
#include "GameLogic/Module/MobMemberSlavedUpdate.h"
#include "GameLogic/Module/SpecialAbilityUpdate.h"
#include "GameLogic/Module/MissileLauncherBuildingUpdate.h"
#include "GameLogic/Module/StealthDetectorUpdate.h"
#include "GameLogic/Module/StealthUpdate.h"
#include "GameLogic/Module/SpawnPointProductionExitUpdate.h"
#include "GameLogic/Module/SpawnBehavior.h"
#include "GameLogic/Module/SpyVisionUpdate.h"
#include "GameLogic/Module/StickyBombUpdate.h"
#include "GameLogic/Module/FireOCLAfterWeaponCooldownUpdate.h"
#include "GameLogic/Module/HijackerUpdate.h"
#include "GameLogic/Module/StructureCollapseUpdate.h"
#include "GameLogic/Module/StructureToppleUpdate.h"
#include "GameLogic/Module/SupplyCenterDockUpdate.h"
#include "GameLogic/Module/SupplyCenterProductionExitUpdate.h"
#include "GameLogic/Module/SupplyTruckAIUpdate.h"
#include "GameLogic/Module/SupplyWarehouseDockUpdate.h"
#include "GameLogic/Module/ToppleUpdate.h"
#include "GameLogic/Module/TransportAIUpdate.h"
#include "GameLogic/Module/WanderAIUpdate.h"
#include "GameLogic/Module/WaveGuideUpdate.h"
#include "GameLogic/Module/WorkerAIUpdate.h"
#include "GameLogic/Module/PowerPlantUpdate.h"
#include "GameLogic/Module/CheckpointUpdate.h"
#include "GameLogic/Module/EMPUpdate.h"

// upgrade includes
#include "GameLogic/Module/ActiveShroudUpgrade.h"
#include "GameLogic/Module/ArmorUpgrade.h"
#include "GameLogic/Module/CommandSetUpgrade.h"
#include "GameLogic/Module/LocomotorSetUpgrade.h"
#include "GameLogic/Module/ObjectCreationUpgrade.h"
#include "GameLogic/Module/RadarUpgrade.h"
#include "GameLogic/Module/PowerPlantUpgrade.h"
#include "GameLogic/Module/StatusBitsUpgrade.h"
#include "GameLogic/Module/SubObjectsUpgrade.h"
#include "GameLogic/Module/StealthUpgrade.h"
#include "GameLogic/Module/UnpauseSpecialPowerUpgrade.h"
#include "GameLogic/Module/WeaponBonusUpgrade.h"
#include "GameLogic/Module/WeaponSetUpgrade.h"
#include "GameLogic/Module/WeaponBonusUpgrade.h"
#include "GameLogic/Module/CostModifierUpgrade.h"
#include "GameLogic/Module/ExperienceScalarUpgrade.h"
#include "GameLogic/Module/MaxHealthUpgrade.h"

// create includes
#include "GameLogic/Module/SupplyCenterCreate.h"
#include "GameLogic/Module/SupplyWarehouseCreate.h"
#include "GameLogic/Module/GrantUpgradeCreate.h"
#include "GameLogic/Module/PreorderCreate.h"
#include "GameLogic/Module/SpecialPowerCreate.h"
#include "GameLogic/Module/VeterancyGainCreate.h"

// damage includes
#include "GameLogic/Module/BoneFXDamage.h"
#include "GameLogic/Module/TransitionDamageFX.h"

// collide includes
#include "GameLogic/Module/FireWeaponCollide.h"
#include "GameLogic/Module/SquishCollide.h"

#include "GameLogic/Module/ConvertToCarBombCrateCollide.h"
#include "GameLogic/Module/ConvertToHijackedVehicleCrateCollide.h"
#include "GameLogic/Module/HealCrateCollide.h"
#include "GameLogic/Module/MoneyCrateCollide.h"
#include "GameLogic/Module/SalvageCrateCollide.h"
#include "GameLogic/Module/ShroudCrateCollide.h"
#include "GameLogic/Module/UnitCrateCollide.h"
#include "GameLogic/Module/VeterancyCrateCollide.h"

// body includes
#include "GameLogic/Module/InactiveBody.h"
#include "GameLogic/Module/ActiveBody.h"
#include "GameLogic/Module/HighlanderBody.h"
#include "GameLogic/Module/ImmortalBody.h"
#include "GameLogic/Module/StructureBody.h"
#include "GameLogic/Module/HiveStructureBody.h"

// contain includes
// (none)

// special power modules
#include "GameLogic/Module/CashHackSpecialPower.h"
#include "GameLogic/Module/DefectorSpecialPower.h"
#ifdef ALLOW_DEMORALIZE
#include "GameLogic/Module/DemoralizeSpecialPower.h"
#endif
#include "GameLogic/Module/OCLSpecialPower.h"
#include "GameLogic/Module/SpecialAbility.h"
#include "GameLogic/Module/SpyVisionSpecialPower.h"
#include "GameLogic/Module/CashBountyPower.h"
#include "GameLogic/Module/CleanupAreaPower.h"

// destroy includes
// (none)

// client update includes
#include "GameClient/Module/AnimatedParticleSysBoneClientUpdate.h"
#include "GameClient/Module/SwayClientUpdate.h"
#include "GameClient/Module/BeaconClientUpdate.h"

#include "GameLogic/Module/ModelConditionUpgrade.h"

#ifdef RTS_GAME_GENERALS
#include "GameLogic/Module/DelayedUpgrade.h"
#include "GameLogic/Module/DelayedWeaponSetUpgradeUpdate.h"
#endif

// The modules that only Zero Hour has. Generals may not register them: each name would take a
// name key, which changes the keys that follow.
#ifdef RTS_GAME_ZEROHOUR
#include "GameLogic/Module/GrantStealthBehavior.h"
#include "GameLogic/Module/NeutronBlastBehavior.h"
#include "GameLogic/Module/CountermeasuresBehavior.h"
#include "GameLogic/Module/InternetHackContain.h"
#include "GameLogic/Module/RiderChangeContain.h"
#include "GameLogic/Module/HelixContain.h"
#include "GameLogic/Module/BunkerBusterBehavior.h"
#include "GameLogic/Module/FlightDeckBehavior.h"
#include "GameLogic/Module/BattleBusSlowDeathBehavior.h"
#include "GameLogic/Module/AnimationSteeringUpdate.h"
#include "GameLogic/Module/SmartBombTargetHomingUpdate.h"
#include "GameLogic/Module/SpectreGunshipUpdate.h"
#include "GameLogic/Module/SpectreGunshipDeploymentUpdate.h"
#include "GameLogic/Module/WeaponBonusUpdate.h"
#include "GameLogic/Module/GrantScienceUpgrade.h"
#include "GameLogic/Module/PassengersFireUpgrade.h"
#include "GameLogic/Module/ReplaceObjectUpgrade.h"
#include "GameLogic/Module/LockWeaponCreate.h"
#include "GameLogic/Module/SabotageCommandCenterCrateCollide.h"
#include "GameLogic/Module/SabotageFakeBuildingCrateCollide.h"
#include "GameLogic/Module/SabotageInternetCenterCrateCollide.h"
#include "GameLogic/Module/SabotageMilitaryFactoryCrateCollide.h"
#include "GameLogic/Module/SabotagePowerPlantCrateCollide.h"
#include "GameLogic/Module/SabotageSuperweaponCrateCollide.h"
#include "GameLogic/Module/SabotageSupplyCenterCrateCollide.h"
#include "GameLogic/Module/SabotageSupplyDropzoneCrateCollide.h"
#include "GameLogic/Module/UndeadBody.h"
#include "GameLogic/Module/FireWeaponPower.h"
#endif

// The modules that only The Battle for Middle-earth has.
#ifdef RTS_GAME_BFME
#include "GameLogic/Module/DelayedUpgrade.h"
#include "GameLogic/Module/DelayedWeaponSetUpgradeUpdate.h"
#include "GameLogic/Module/LockWeaponCreate.h"
#include "GameLogic/Object/Update/AttributeModifierAuraUpdate.h"
#include "GameLogic/Object/Update/LargeGroupAudioUpdate.h"
#include "GameLogic/Object/Behavior/GettingBuiltBehavior.h"
#include "GameLogic/Object/Behavior/BezierProjectileBehavior.h"
#include "GameLogic/Object/Update/EmotionTrackerUpdate.h"
#include "GameLogic/Object/Behavior/BuildingBehavior.h"
#include "GameLogic/Object/Behavior/HitReactionBehavior.h"
#include "GameLogic/Object/Behavior/DualWeaponBehavior.h"
#include "GameLogic/Object/Update/RespawnUpdate.h"
#include "GameLogic/Object/Behavior/SiegeDockingBehavior.h"
#include "GameLogic/Object/Behavior/AutoAbilityBehavior.h"
#include "GameLogic/Object/Behavior/ClearanceTestingSlowDeathBehavior.h"
#include "GameLogic/Object/Update/AutoPickUpUpdate.h"
#include "GameLogic/Object/Behavior/RunOffMapBehavior.h"
#include "GameLogic/Object/Behavior/GateOpenAndCloseBehavior.h"
#include "GameLogic/Object/Behavior/GateProxyBehavior.h"
#include "GameLogic/Object/Update/RubbleRiseUpdate.h"
#include "GameLogic/Object/Behavior/DynamicPortalBehaviour.h"
#include "GameLogic/Object/Update/BannerCarrierUpdate.h"
#include "GameLogic/Object/Behavior/AimWeaponBehavior.h"
#include "GameLogic/Object/Behavior/OathbreakersFadeAwayBehavior.h"
#include "GameLogic/Object/Behavior/ClickReactionBehavior.h"
#include "GameLogic/Object/Behavior/PassiveAreaEffectBehavior.h"
#include "GameLogic/Object/Update/LargeGroupBonusUpdate.h"
#include "GameLogic/Object/Update/SpecialEnemySenseUpdate.h"
#include "GameLogic/Object/Update/EntEnraged.h"
#include "GameLogic/Object/Behavior/ReplenishUnitsBehavior.h"
#include "GameLogic/Object/Update/OneRingPenaltyUpdate.h"
#include "GameLogic/Object/Update/DestroyEnvironmentUpdate.h"
#include "GameLogic/Object/Update/WallUpgradeUpdate.h"
#include "GameLogic/Object/Update/DetachableRiderUpdate.h"
#include "GameLogic/Object/Update/BloodthirstyUpdate.h"
#include "GameLogic/Object/Behavior/SpawnUnitBehavior.h"
#include "GameLogic/Object/Update/CritterEmitter.h"
#include "GameLogic/Object/Behavior/SlaveWatcherBehavior.h"
#include "GameLogic/Object/Update/DelayedLuaEventUpdate.h"
#include "GameLogic/Object/Update/RainOfFireUpdate.h"
#include "GameLogic/Object/Update/PartTheHeavensUpdate.h"
#include "GameLogic/Object/Update/CivilianSpawnUpdate.h"
#include "GameLogic/Object/Behavior/ShareExperienceBehavior.h"
#include "GameLogic/Object/Update/FadeAndDieOrnamentUpdate.h"
#include "GameLogic/Object/Update/AttributeModifierPoolUpdate.h"
#include "GameLogic/Object/Update/TemporarilyDefectUpdate.h"
#include "GameLogic/Object/Behavior/RampageBehavior.h"
#include "GameLogic/Object/Behavior/EnragedBehavior.h"
#include "GameLogic/Object/Behavior/GiantBirdSlowDeathBehavior.h"
#include "GameLogic/Object/Behavior/WargBehavior.h"
#include "GameLogic/Object/Update/BroadcastStealthUpdate.h"
#include "GameLogic/Object/Update/DockUpdate/MonsterDockUpdate.h"
#include "GameLogic/Object/Update/AIUpdate/AnimalAIUpdate.h"
#include "GameLogic/Object/Update/AIUpdate/FoundationAIUpdate.h"
#include "GameLogic/Object/Update/AIUpdate/GiantBirdAIUpdate.h"
#include "GameLogic/Object/Update/AIUpdate/HordeAIUpdate.h"
#include "GameLogic/Object/Update/AIUpdate/HordeWorkerAIUpdate.h"
#include "GameLogic/Object/Update/AIUpdate/SiegeAIUpdate.h"
#include "GameLogic/Object/SpecialPower/CloudBreakSpecialPower.h"
#include "GameLogic/Object/SpecialPower/CombineHordeSpecialPower.h"
#include "GameLogic/Object/SpecialPower/DarknessSpecialPower.h"
#include "GameLogic/Object/SpecialPower/DeflectSpecialPower.h"
#include "GameLogic/Object/SpecialPower/DevastatelSpecialPower.h"
#include "GameLogic/Object/SpecialPower/DominateEnemySpecialPower.h"
#include "GameLogic/Object/SpecialPower/ElvenWoodSpecialPower.h"
#include "GameLogic/Object/SpecialPower/FellBeastSwoopPower.h"
#include "GameLogic/Object/SpecialPower/FreezingRainSpecialPower.h"
#include "GameLogic/Object/SpecialPower/GiveUpgradeUpdate.h"
#include "GameLogic/Object/SpecialPower/GloriousChargeUpdate.h"
#include "GameLogic/Object/SpecialPower/GrabPassengerSpecialPower.h"
#include "GameLogic/Object/SpecialPower/HeroModeSpecialAbilityUpdate.h"
#include "GameLogic/Object/SpecialPower/LevelGrantSpecialPower.h"
#include "GameLogic/Object/SpecialPower/ManTheWallsSpecialPower.h"
#include "GameLogic/Object/SpecialPower/PlayerHealSpecialPower.h"
#include "GameLogic/Object/SpecialPower/PlayerUpgradeSpecialPower.h"
#include "GameLogic/Object/SpecialPower/ProductionSpeedBonus.h"
#include "GameLogic/Object/SpecialPower/RepairSpecialPower.h"
#include "GameLogic/Object/SpecialPower/RousingSpeechUpdate.h"
#include "GameLogic/Object/SpecialPower/ScavengerSpecialPower.h"
#include "GameLogic/Object/SpecialPower/SiegeDeployHordeSpecialPower.h"
#include "GameLogic/Object/SpecialPower/SiegeDeploySpecialPower.h"
#include "GameLogic/Object/SpecialPower/SpecialDisguiseUpdate.h"
#include "GameLogic/Object/SpecialPower/SplitHordeSpecialPower.h"
#include "GameLogic/Object/SpecialPower/StopSpecialPower.h"
#include "GameLogic/Object/SpecialPower/TaintSpecialPower.h"
#include "GameLogic/Object/SpecialPower/ToggleHiddenSpecialAbilityUpdate.h"
#include "GameLogic/Object/SpecialPower/ToggleMountedSpecialAbilityUpdate.h"
#include "GameLogic/Object/SpecialPower/WeaponChangeSpecialPowerModule.h"
#include "GameLogic/Object/SpecialPower/WeaponFireSpecialAbilityUpdate.h"
#include "GameLogic/Object/SpecialPower/WeaponSetSpecialAbilityUpdate.h"
#include "GameLogic/Object/SpecialPower/WoundArrowUpdate.h"
#include "GameLogic/Object/Update/ArrowStormUpdate.h"
#include "GameLogic/Object/Update/ModelConditionSpecialAbilityUpdate.h"
#include "GameLogic/Object/Update/WeaponModeSpecialPowerUpdate.h"
#include "GameLogic/Module/RiderChangeContain.h"
#include "GameLogic/Object/Behavior/CastleBehavior.h"
#include "GameLogic/Object/Behavior/CastleMemberBehavior.h"
#include "GameLogic/Object/Contain/ContestableContain.h"
#include "GameLogic/Object/Contain/HordeContain/AODHordeContain.h"
#include "GameLogic/Object/Contain/HordeContain/HordeContain.h"
#include "GameLogic/Object/Contain/HordeContain/HordeGarrisonContain.h"
#include "GameLogic/Object/Contain/HordeContain/HordeSiegeEngineContain.h"
#include "GameLogic/Object/Contain/HordeContain/HordeTransportContain.h"
#include "GameLogic/Object/Contain/HordeContain/HorseHordeContain.h"
#include "GameLogic/Object/Contain/HordeContain/SlaughterHordeContain.h"
#include "GameLogic/Object/Contain/SiegeEngineContain.h"
#include "GameLogic/Object/Upgrade/GeometryUpgrade.h"
#include "GameLogic/Object/Upgrade/AttributeModifierUpgrade.h"
#include "GameLogic/Object/Upgrade/LevelUpUpgrade.h"
#include "GameLogic/Object/Upgrade/TooltipUpgrade.h"
#include "GameLogic/Object/Upgrade/AudioLoopUpgrade.h"
#include "GameLogic/Object/Upgrade/CastleUpgrade.h"
#include "GameLogic/Object/Upgrade/BaseUpgrade.h"
#include "GameLogic/Object/Upgrade/GarrisonUpgrade.h"
#include "GameLogic/Object/Create/ExperienceLevelCreate.h"
#include "GameLogic/Object/Die/RefundDie.h"
#include "GameLogic/Object/Die/HeroDie.h"
#include "GameLogic/Object/Damage/EvacuateDamage.h"
#include "GameLogic/Object/Damage/ReflectDamage.h"
#include "GameLogic/Object/Collide/HordeMemberCollide.h"
#include "GameLogic/Object/Collide/AODCrushCollide.h"
#include "GameLogic/Object/Collide/CivilianSpawnCollide.h"
#include "GameLogic/Object/Body/RespawnBody.h"
#include "GameLogic/Object/Body/DelayedDeathBody.h"
#include "GameLogic/Object/Body/FreeLifeBody.h"
#include "GameLogic/Object/Body/DetachableRiderBody.h"
#include "GameLogic/Object/Body/SymbioticStructureBody.h"
#include "GameLogic/Object/Body/PorcupineFormationBodyModule.h"
#include "GameLogic/Object/Body/OathbreakerBody.h"
#include "GameClient/Drawable/Behavior/AnimationSoundClientBehavior.h"
#include "GameClient/Drawable/Behavior/ModelConditionSoundSelectorClientBehavior.h"
#include "GameClient/Drawable/Behavior/UpgradeSoundSelectorClientBehavior.h"
#include "GameClient/Drawable/Behavior/RandomSoundSelectorClientBehavior.h"
#endif

// Registers a module in one game only: addModuleFor( BFME, RespawnBody ). The name of the game is that
// of its define, RTS_GAME_BFME. For more than one game there is one line for each. Don't add modules to
// a game that did not have them: each name takes a name key, which changes the keys that follow.
#define addModuleFor(game, classname) addModuleFor_##game(classname)

#ifdef RTS_GAME_GENERALS
#define addModuleFor_GENERALS(classname) addModule(classname)
#else
#define addModuleFor_GENERALS(classname)
#endif

#ifdef RTS_GAME_ZEROHOUR
#define addModuleFor_ZEROHOUR(classname) addModule(classname)
#else
#define addModuleFor_ZEROHOUR(classname)
#endif

#ifdef RTS_GAME_BFME
#define addModuleFor_BFME(classname) addModule(classname)
#else
#define addModuleFor_BFME(classname)
#endif

// PUBLIC DATA ////////////////////////////////////////////////////////////////////////////////////
ModuleFactory *TheModuleFactory = NULL;  ///< the module factory singleton

// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModuleFactory::ModuleFactory( void )
{
	m_moduleTemplateMap.clear();
	m_moduleDataList.clear();
	
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModuleFactory::~ModuleFactory( void )
{
	m_moduleTemplateMap.clear();

	for (ModuleDataList::iterator i = m_moduleDataList.begin(); i != m_moduleDataList.end(); ++i)
	{
		const ModuleData* data = *i;
		delete data;
	}
	m_moduleDataList.clear();

}

//-------------------------------------------------------------------------------------------------
/** Initialize the module factory.  Any class that needs to be attached
	* to objects or drawables as modules needs to add a template
	* for that class here */
//-------------------------------------------------------------------------------------------------
void ModuleFactory::init( void )
{

	// behavior modules
	addModule( AutoHealBehavior );
	addModuleFor( ZEROHOUR, GrantStealthBehavior );
	addModuleFor( ZEROHOUR, NeutronBlastBehavior );
	addModule( BridgeBehavior );
	addModule( BridgeScaffoldBehavior );
	addModule( BridgeTowerBehavior );
	addModuleFor( ZEROHOUR, CountermeasuresBehavior );
	addModule( DumbProjectileBehavior );
	addModule( PhysicsBehavior );
	addModule( InstantDeathBehavior );
	addModule( SlowDeathBehavior );
	addModule( HelicopterSlowDeathBehavior );
	addModule( NeutronMissileSlowDeathBehavior );
	addModule( CaveContain );
	addModule( OpenContain );
	addModule( OverchargeBehavior );
	addModule( HealContain );
	addModule( GarrisonContain );
	addModuleFor( ZEROHOUR, InternetHackContain );
	addModule( TransportContain );
	addModuleFor( ZEROHOUR, RiderChangeContain );
	addModule( RailedTransportContain );
	addModule( MobNexusContain );
	addModule( TunnelContain );
	addModule( OverlordContain );
	addModuleFor( ZEROHOUR, HelixContain );
	addModule( ParachuteContain );
#ifdef ALLOW_SURRENDER
	addModule( POWTruckBehavior );
	addModule( PrisonBehavior );
	addModule( PropagandaCenterBehavior );
#endif
	addModule( PropagandaTowerBehavior );
	addModuleFor( ZEROHOUR, BunkerBusterBehavior );
	addModule( FireWeaponWhenDamagedBehavior );
	addModule( FireWeaponWhenDeadBehavior );
	addModule( GenerateMinefieldBehavior );
	addModule( ParkingPlaceBehavior );
	addModuleFor( ZEROHOUR, FlightDeckBehavior );
	addModule( PoisonedBehavior );
	addModule( RebuildHoleBehavior );
	addModule( SupplyWarehouseCripplingBehavior );
	addModule( TechBuildingBehavior );
	addModule( MinefieldBehavior );
	addModuleFor( ZEROHOUR, BattleBusSlowDeathBehavior );
	addModule( JetSlowDeathBehavior );
	addModule( RailroadBehavior );
	addModule( SpawnBehavior );
	addModuleFor( BFME, GettingBuiltBehavior );
	addModuleFor( BFME, BezierProjectileBehavior );
	addModuleFor( BFME, BuildingBehavior );
	addModuleFor( BFME, HitReactionBehavior );
	addModuleFor( BFME, DualWeaponBehavior );
	addModuleFor( BFME, SiegeDockingBehavior );
	addModuleFor( BFME, AutoAbilityBehavior );
	addModuleFor( BFME, ClearanceTestingSlowDeathBehavior );
	addModuleFor( BFME, RunOffMapBehavior );
	addModuleFor( BFME, GateOpenAndCloseBehavior );
	addModuleFor( BFME, GateProxyBehavior );
	addModuleFor( BFME, DynamicPortalBehaviour );
	addModuleFor( BFME, AimWeaponBehavior );
	addModuleFor( BFME, OathbreakersFadeAwayBehavior );
	addModuleFor( BFME, ClickReactionBehavior );
	addModuleFor( BFME, PassiveAreaEffectBehavior );
	addModuleFor( BFME, ReplenishUnitsBehavior );
	addModuleFor( BFME, SpawnUnitBehavior );
	addModuleFor( BFME, SlaveWatcherBehavior );
	addModuleFor( BFME, ShareExperienceBehavior );
	addModuleFor( BFME, RampageBehavior );
	addModuleFor( BFME, EnragedBehavior );
	addModuleFor( BFME, GiantBirdSlowDeathBehavior );
	addModuleFor( BFME, WargBehavior );

	// die modules
	addModule( DestroyDie );
	addModule( FXListDie );
	addModule( CrushDie );
	addModule( DamDie );
	addModule( CreateCrateDie );
	addModule( CreateObjectDie );
	addModule( EjectPilotDie );
	addModule( SpecialPowerCompletionDie );
	addModule( RebuildHoleExposeDie );
	addModule( UpgradeDie );
	addModule( KeepObjectDie );
	addModuleFor( BFME, RefundDie );
	addModuleFor( BFME, HeroDie );

	// update modules
	addModule( AssistedTargetingUpdate );
	addModule( AutoFindHealingUpdate );
	addModule( BaseRegenerateUpdate );
	addModule( StealthDetectorUpdate );
	addModule( StealthUpdate );
	addModuleFor( GENERALS, DelayedWeaponSetUpgradeUpdate );
	addModule( DeletionUpdate );
	addModuleFor( ZEROHOUR, SmartBombTargetHomingUpdate );
	addModule( DynamicShroudClearingRangeUpdate );
	addModule( DeployStyleAIUpdate );
	addModule( AssaultTransportAIUpdate );
	addModule( HordeUpdate );
	addModule( ToppleUpdate );
	addModule( EnemyNearUpdate );
	addModule( LifetimeUpdate );
	addModule( RadiusDecalUpdate );
	addModule( EMPUpdate );
	addModuleFor( ZEROHOUR, LeafletDropBehavior );
	addModule( AutoDepositUpdate );
	addModuleFor( ZEROHOUR, WeaponBonusUpdate );
	addModule( MissileAIUpdate );
	addModule( NeutronMissileUpdate );
	addModule( FireSpreadUpdate );
	addModule( FireWeaponUpdate );
	addModule( FlammableUpdate );
	addModule( FloatUpdate );
	addModule( TensileFormationUpdate );
	addModule( HeightDieUpdate );
	addModule( ChinookAIUpdate );
	addModule( JetAIUpdate );
	addModule( AIUpdateInterface );
	addModule( SupplyTruckAIUpdate );
	addModule( DeliverPayloadAIUpdate );
	addModule( HackInternetAIUpdate );
	addModule( DynamicGeometryInfoUpdate );
	addModule( FirestormDynamicGeometryInfoUpdate );
	addModule( LaserUpdate );
	addModule( PointDefenseLaserUpdate );
	addModule( CleanupHazardUpdate );
	addModule( CommandButtonHuntUpdate );
	addModule( PilotFindVehicleUpdate );
	addModule( DemoTrapUpdate );
	addModule( ParticleUplinkCannonUpdate );
	addModuleFor( ZEROHOUR, SpectreGunshipUpdate );
	addModuleFor( ZEROHOUR, SpectreGunshipDeploymentUpdate );
	addModule( BaikonurLaunchPower );
	addModule( BattlePlanUpdate );
	addModule( ProjectileStreamUpdate );
	addModule( QueueProductionExitUpdate );
	addModule( RepairDockUpdate );
#ifdef ALLOW_SURRENDER
	addModule( PrisonDockUpdate );
#endif
	addModule( RailedTransportDockUpdate );
	addModule( DefaultProductionExitUpdate );
	addModule( SpawnPointProductionExitUpdate );
	addModule( SpyVisionUpdate );
	addModule( SlavedUpdate );
	addModule( MobMemberSlavedUpdate );
	addModule( OCLUpdate );
	addModule( SpecialAbilityUpdate );
	addModule( MissileLauncherBuildingUpdate );
	addModule( SupplyCenterProductionExitUpdate );
	addModule( SupplyCenterDockUpdate );
	addModule( SupplyWarehouseDockUpdate );
	addModule( DozerAIUpdate );
#ifdef ALLOW_SURRENDER
	addModule( POWTruckAIUpdate );
#endif
	addModule( RailedTransportAIUpdate );
	addModule( ProductionUpdate );
	addModule( ProneUpdate );
	addModule( StickyBombUpdate );
	addModule( FireOCLAfterWeaponCooldownUpdate );
	addModule( HijackerUpdate );
	addModule( StructureToppleUpdate );
	addModule( StructureCollapseUpdate );
	addModule( BoneFXUpdate );
	addModule( RadarUpdate );
	addModuleFor( ZEROHOUR, AnimationSteeringUpdate );
	addModule( TransportAIUpdate );
	addModule( WanderAIUpdate );
	addModule( WaveGuideUpdate );
	addModule( WorkerAIUpdate );
	addModule( PowerPlantUpdate );
	addModule( CheckpointUpdate );
	addModuleFor( BFME, AttributeModifierAuraUpdate );
	addModuleFor( BFME, LargeGroupAudioUpdate );
	addModuleFor( BFME, EmotionTrackerUpdate );
	addModuleFor( BFME, RespawnUpdate );
	addModuleFor( BFME, AutoPickUpUpdate );
	addModuleFor( BFME, RubbleRiseUpdate );
	addModuleFor( BFME, BannerCarrierUpdate );
	addModuleFor( BFME, LargeGroupBonusUpdate );
	addModuleFor( BFME, SpecialEnemySenseUpdate );
	addModuleFor( BFME, EntEnragedUpdate );
	addModuleFor( BFME, OneRingPenaltyUpdate );
	addModuleFor( BFME, DestroyEnvironmentUpdate );
	addModuleFor( BFME, WallUpgradeUpdate );
	addModuleFor( BFME, DetachableRiderUpdate );
	addModuleFor( BFME, BloodthirstyUpdate );
	addModuleFor( BFME, CritterEmitterUpdate );
	addModuleFor( BFME, DelayedLuaEventUpdate );
	addModuleFor( BFME, RainOfFireUpdate );
	addModuleFor( BFME, PartTheHeavensUpdate );
	addModuleFor( BFME, CivilianSpawnUpdate );
	addModuleFor( BFME, FadeAndDieOrnamentUpdate );
	addModuleFor( BFME, AttributeModifierPoolUpdate );
	addModuleFor( BFME, TemporarilyDefectUpdate );
	addModuleFor( BFME, BroadcastStealthUpdate );
	addModuleFor( BFME, MonsterDockUpdate );
	addModuleFor( BFME, DelayedWeaponSetUpgradeUpdate );
	addModuleFor( BFME, AnimalAIUpdate );
	addModuleFor( BFME, FoundationAIUpdate );
	addModuleFor( BFME, GiantBirdAIUpdate );
	addModuleFor( BFME, HordeAIUpdate );
	addModuleFor( BFME, HordeWorkerAIUpdate );
	addModuleFor( BFME, SiegeAIUpdate );
	addModuleFor( BFME, SpecialPowerModule );
	addModuleFor( BFME, CloudBreakSpecialPower );
	addModuleFor( BFME, CombineHordeSpecialPower );
	addModuleFor( BFME, DarknessSpecialPower );
	addModuleFor( BFME, DeflectSpecialPower );
	addModuleFor( BFME, DevastateSpecialPower );
	addModuleFor( BFME, DominateEnemySpecialPower );
	addModuleFor( BFME, ElvenWoodSpecialPower );
	addModuleFor( BFME, FellBeastSwoopPower );
	addModuleFor( BFME, FreezingRainSpecialPower );
	addModuleFor( BFME, GiveUpgradeUpdate );
	addModuleFor( BFME, GloriousChargeUpdate );
	addModuleFor( BFME, GrabPassengerSpecialPower );
	addModuleFor( BFME, HeroModeSpecialAbilityUpdate );
	addModuleFor( BFME, LevelGrantSpecialPower );
	addModuleFor( BFME, ManTheWallsSpecialPower );
	addModuleFor( BFME, PlayerHealSpecialPower );
	addModuleFor( BFME, PlayerUpgradeSpecialPower );
	addModuleFor( BFME, ProductionSpeedBonus );
	addModuleFor( BFME, RepairSpecialPower );
	addModuleFor( BFME, RousingSpeechUpdate );
	addModuleFor( BFME, ScavengerSpecialPower );
	addModuleFor( BFME, SiegeDeployHordeSpecialPower );
	addModuleFor( BFME, SiegeDeploySpecialPower );
	addModuleFor( BFME, SpecialDisguiseUpdate );
	addModuleFor( BFME, SplitHordeSpecialPower );
	addModuleFor( BFME, StopSpecialPower );
	addModuleFor( BFME, TaintSpecialPower );
	addModuleFor( BFME, ToggleHiddenSpecialAbilityUpdate );
	addModuleFor( BFME, ToggleMountedSpecialAbilityUpdate );
	addModuleFor( BFME, WeaponChangeSpecialPowerModule );
	addModuleFor( BFME, WeaponFireSpecialAbilityUpdate );
	addModuleFor( BFME, WeaponSetSpecialAbilityUpdate );
	addModuleFor( BFME, WoundArrowUpdate );
	addModuleFor( BFME, ArrowStormUpdate );
	addModuleFor( BFME, ModelConditionSpecialAbilityUpdate );
	addModuleFor( BFME, WeaponModeSpecialPowerUpdate );
	addModuleFor( BFME, RiderChangeContain );
	addModuleFor( BFME, CastleBehavior );
	addModuleFor( BFME, CastleMemberBehavior );
	addModuleFor( BFME, ContestableContain );
	addModuleFor( BFME, AODHordeContain );
	addModuleFor( BFME, HordeContain );
	addModuleFor( BFME, HordeGarrisonContain );
	addModuleFor( BFME, HordeSiegeEngineContain );
	addModuleFor( BFME, HordeTransportContain );
	addModuleFor( BFME, HorseHordeContain );
	addModuleFor( BFME, SlaughterHordeContain );
	addModuleFor( BFME, SiegeEngineContain );

	// upgrade modules
	addModule( CostModifierUpgrade );
	addModule( ActiveShroudUpgrade );
	addModule( ArmorUpgrade );
	addModule( CommandSetUpgrade );
	addModuleFor( GENERALS, DelayedUpgrade );
	addModuleFor( BFME, DelayedUpgrade );
	addModuleFor( ZEROHOUR, GrantScienceUpgrade );
	addModuleFor( ZEROHOUR, PassengersFireUpgrade );
	addModule( StatusBitsUpgrade );
	addModule( SubObjectsUpgrade );
	addModule( StealthUpgrade );
	addModule( RadarUpgrade );
	addModule( PowerPlantUpgrade );
	addModule( LocomotorSetUpgrade );
	addModule( ObjectCreationUpgrade );
	addModuleFor( ZEROHOUR, ReplaceObjectUpgrade );
	addModuleFor( ZEROHOUR, ModelConditionUpgrade );
	addModuleFor( BFME, ModelConditionUpgrade );
	addModule( UnpauseSpecialPowerUpgrade );
	addModule( WeaponBonusUpgrade );
	addModule( WeaponSetUpgrade );
	addModule( WeaponBonusUpgrade );
	addModule( ExperienceScalarUpgrade );
	addModule( MaxHealthUpgrade );
	addModuleFor( BFME, GeometryUpgrade );
	addModuleFor( BFME, AttributeModifierUpgrade );
	addModuleFor( BFME, LevelUpUpgrade );
	addModuleFor( BFME, TooltipUpgrade );
	addModuleFor( BFME, AudioLoopUpgrade );
	addModuleFor( BFME, CastleUpgrade );
	addModuleFor( BFME, BaseUpgrade );
	addModuleFor( BFME, GarrisonUpgrade );

	// create modules
	addModuleFor( ZEROHOUR, LockWeaponCreate );
	addModuleFor( BFME, LockWeaponCreate );
	addModule( PreorderCreate );
	addModule( SupplyCenterCreate );
	addModule( SupplyWarehouseCreate );
	addModule( SpecialPowerCreate );
	addModule( GrantUpgradeCreate );
	addModule( VeterancyGainCreate );
	addModuleFor( BFME, ExperienceLevelCreate );

	// damage modules
	addModule( BoneFXDamage );
	addModule( TransitionDamageFX );
	addModuleFor( BFME, EvacuateDamage );
	addModuleFor( BFME, ReflectDamage );

	// collide modules
	addModule( FireWeaponCollide );
	addModule( SquishCollide );

	addModule( HealCrateCollide );
	addModule( MoneyCrateCollide );
	addModule( ShroudCrateCollide );
	addModule( UnitCrateCollide );
	addModule( VeterancyCrateCollide );
	addModule( ConvertToCarBombCrateCollide );
	addModule( ConvertToHijackedVehicleCrateCollide );
	addModuleFor( ZEROHOUR, SabotageCommandCenterCrateCollide );
	addModuleFor( ZEROHOUR, SabotageFakeBuildingCrateCollide );
	addModuleFor( ZEROHOUR, SabotageInternetCenterCrateCollide );
	addModuleFor( ZEROHOUR, SabotageMilitaryFactoryCrateCollide );
	addModuleFor( ZEROHOUR, SabotagePowerPlantCrateCollide );
	addModuleFor( ZEROHOUR, SabotageSuperweaponCrateCollide );
	addModuleFor( ZEROHOUR, SabotageSupplyCenterCrateCollide );
	addModuleFor( ZEROHOUR, SabotageSupplyDropzoneCrateCollide );
	addModule( SalvageCrateCollide );
	addModuleFor( BFME, HordeMemberCollide );
	addModuleFor( BFME, AODCrushCollide );
	addModuleFor( BFME, CivilianSpawnCollide );

	// body modules
	addModule( InactiveBody );
	addModule( ActiveBody );
	addModule( HighlanderBody );
	addModule( ImmortalBody );
	addModule( StructureBody );
	addModule( HiveStructureBody );
	addModuleFor( ZEROHOUR, UndeadBody );
	addModuleFor( BFME, RespawnBody );
	addModuleFor( BFME, DelayedDeathBody );
	addModuleFor( BFME, FreeLifeBody );
	addModuleFor( BFME, DetachableRiderBody );
	addModuleFor( BFME, SymbioticStructuresBody );
	addModuleFor( BFME, PorcupineFormationBodyModule );
	addModuleFor( BFME, OathbreakerBody );

	// contain modules
	// (none)

	// special power modules
	addModule( CashHackSpecialPower );
	addModule( DefectorSpecialPower );
#ifdef ALLOW_DEMORALIZE
	addModule( DemoralizeSpecialPower );
#endif
	addModule( OCLSpecialPower );
	addModuleFor( ZEROHOUR, FireWeaponPower );
	addModule( SpecialAbility );
	addModule( SpyVisionSpecialPower );
	addModule( CashBountyPower );
	addModule( CleanupAreaPower );

	// destroy modules
	// (none)

	// client update modules
	addModule( AnimatedParticleSysBoneClientUpdate );
	addModule( SwayClientUpdate );
	addModule( BeaconClientUpdate );

	// client behavior modules
	addModuleFor( BFME, AnimationSoundClientBehavior );
	addModuleFor( BFME, ModelConditionSoundSelectorClientBehavior );
	addModuleFor( BFME, UpgradeSoundSelectorClientBehavior );
	addModuleFor( BFME, RandomSoundSelectorClientBehavior );

}  // end init

//-------------------------------------------------------------------------------------------------
Int ModuleFactory::findModuleInterfaceMask(const AsciiString& name, ModuleType type)
{
	if (name.isEmpty())
		return 0;

	const ModuleTemplate* moduleTemplate = findModuleTemplate(name, type);
	if (moduleTemplate)
	{
		return moduleTemplate->m_whichInterfaces;
	}

	return 0;
}

//-------------------------------------------------------------------------------------------------
ModuleData* ModuleFactory::newModuleDataFromINI(INI* ini, const AsciiString& name, ModuleType type,
																								const AsciiString& moduleTag)
{
	if (name.isEmpty())
		return NULL;

	const ModuleTemplate* moduleTemplate = findModuleTemplate(name, type);
	if (moduleTemplate)
	{
		ModuleData* md = (*moduleTemplate->m_createDataProc)(ini);
		md->setModuleTagNameKey( NAMEKEY( moduleTag ) );
		m_moduleDataList.push_back(md);
		return md;
	}

	return NULL;
}

// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/*static*/ NameKeyType ModuleFactory::makeDecoratedNameKey(const AsciiString& name, ModuleType type)
{
	char tmp[256];
	tmp[0] = '0' + (int)type;
	strcpy(&tmp[1], name.str());
	return TheNameKeyGenerator->nameToKey(tmp);
}

//-------------------------------------------------------------------------------------------------
const ModuleFactory::ModuleTemplate* ModuleFactory::findModuleTemplate(const AsciiString& name, ModuleType type)
{
	NameKeyType namekey = makeDecoratedNameKey(name, type);

  ModuleTemplateMap::const_iterator it = m_moduleTemplateMap.find(namekey);
  if (it == m_moduleTemplateMap.end()) 
	{
		DEBUG_CRASH(( "Module name '%s' not found\n", name.str() ));
		return NULL;
	}
	else
	{
		return &(*it).second;
	}
}

//-------------------------------------------------------------------------------------------------
/** Allocate a new acton class istance given the name */
//-------------------------------------------------------------------------------------------------
Module *ModuleFactory::newModule( Thing *thing, const AsciiString& name, const ModuleData* moduleData, ModuleType type )
{
	// sanity
	if( name.isEmpty() )
	{
		DEBUG_CRASH(("attempting to create module with empty name\n"));
		return NULL;
	}
	const ModuleTemplate* mt = findModuleTemplate(name, type);
	if (mt)
	{
		Module* mod = (*mt->m_createProc)( thing, moduleData );

#ifdef _DEBUG
		if (type == MODULETYPE_BEHAVIOR)
		{
			BehaviorModule* bm = (BehaviorModule*)mod;

			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_BODY)) != 0) == (bm->getBody() != NULL), 
				("getInterfaceMask bad for MODULE_BODY (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_COLLIDE)) != 0) == (bm->getCollide() != NULL), 
				("getInterfaceMask bad for MODULE_COLLIDE (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_CONTAIN)) != 0) == (bm->getContain() != NULL), 
				("getInterfaceMask bad for MODULE_CONTAIN (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_CREATE)) != 0) == (bm->getCreate() != NULL), 
				("getInterfaceMask bad for MODULE_CREATE (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_DAMAGE)) != 0) == (bm->getDamage() != NULL), 
				("getInterfaceMask bad for MODULE_DAMAGE (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_DESTROY)) != 0) == (bm->getDestroy() != NULL), 
				("getInterfaceMask bad for MODULE_DESTROY (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_DIE)) != 0) == (bm->getDie() != NULL), 
				("getInterfaceMask bad for MODULE_DIE (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_SPECIAL_POWER)) != 0) == (bm->getSpecialPower() != NULL), 
				("getInterfaceMask bad for MODULE_SPECIAL_POWER (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_UPDATE)) != 0) == (bm->getUpdate() != NULL), 
				("getInterfaceMask bad for MODULE_UPDATE (%s)\n",name.str()));
			DEBUG_ASSERTCRASH(
				((mt->m_whichInterfaces & (MODULEINTERFACE_UPGRADE)) != 0) == (bm->getUpgrade() != NULL), 
				("getInterfaceMask bad for MODULE_UPGRADE (%s)\n",name.str()));
		}
#endif

		return mod;
	}

	return NULL;

}  // end newModule

//-------------------------------------------------------------------------------------------------
/** Add a module template to our list of templates */
//-------------------------------------------------------------------------------------------------
void ModuleFactory::addModuleInternal( NewModuleProc proc, NewModuleDataProc dataproc, ModuleType type, const AsciiString& name, Int whichIntf )
{
	NameKeyType namekey = makeDecoratedNameKey(name, type);
	ModuleTemplate& mtm = m_moduleTemplateMap[namekey];	// this creates it if it does not exist already
	mtm.m_createProc = proc;
	mtm.m_createDataProc = dataproc;
	mtm.m_whichInterfaces = whichIntf;
}

//-------------------------------------------------------------------------------------------------
void ModuleFactory::crc( Xfer *xfer )
{
	for (ModuleDataList::iterator mdIt = m_moduleDataList.begin(); mdIt != m_moduleDataList.end(); ++mdIt)
	{
		((ModuleData *)(*mdIt))->crc(xfer);
	}
}

//-------------------------------------------------------------------------------------------------
void ModuleFactory::xfer( Xfer *xfer )
{

	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	for (ModuleDataList::iterator mdIt = m_moduleDataList.begin(); mdIt != m_moduleDataList.end(); ++mdIt)
	{
		((ModuleData *)(*mdIt))->xfer(xfer);
	}
}

//-------------------------------------------------------------------------------------------------
void ModuleFactory::loadPostProcess( void )
{
}
