# Game logic and client engine (The Battle for Middle-earth).
add_library(b_gameengine STATIC)

# The sources and headers that the games share (Common/GameEngine). Nothing is copied into this
# folder: a file of the engine is either shared or new in BFME.
rts_add_shared_sources(b_gameengine c_gameengine)

target_sources(b_gameengine PRIVATE
    Source/Common/GameEngine.cpp
    Source/Common/INI/INIEnvironment.cpp
    Source/Common/RTS/playeraitype.cpp
    Source/Common/RTS/playeraitype.h
    Source/GameClient/Drawable/Behavior/AnimationSoundClientBehavior.cpp
    Source/GameClient/Drawable/Behavior/AnimationSoundClientBehavior.h
    Source/GameClient/Drawable/Behavior/ModelConditionSoundSelectorClientBehavior.cpp
    Source/GameClient/Drawable/Behavior/ModelConditionSoundSelectorClientBehavior.h
    Source/GameClient/Drawable/Behavior/RandomSoundSelectorClientBehavior.cpp
    Source/GameClient/Drawable/Behavior/RandomSoundSelectorClientBehavior.h
    Source/GameClient/Drawable/Behavior/UpgradeSoundSelectorClientBehavior.cpp
    Source/GameClient/Drawable/Behavior/UpgradeSoundSelectorClientBehavior.h
    Source/GameClient/System/FXParticleSystem.cpp
    Source/GameClient/System/FXParticleSystem.h
    Source/GameClient/System/FXParticleSystem/fxpsbutterflydrawmodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsdefaultdrawmodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsemitterboxvolumemodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsemittercylindervelocitymodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsemittercylindervolumemodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsemitterlinevolumemodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsemitterspherevolumemodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsemittervolumemodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpslightningdrawmodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsmodulecategory.cpp
    Source/GameClient/System/FXParticleSystem/FXPSModuleCategory.h
    Source/GameClient/System/FXParticleSystem/fxpsquaddrawmodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpsstreakdrawmodule.cpp
    Source/GameClient/System/FXParticleSystem/fxpswindmodule.cpp
    Source/GameLogic/LargeGroupAudio/LargeGroupAudio.cpp
    Source/GameLogic/Object/Behavior/AimWeaponBehavior.cpp
    Source/GameLogic/Object/Behavior/AimWeaponBehavior.h
    Source/GameLogic/Object/Behavior/AutoAbilityBehavior.cpp
    Source/GameLogic/Object/Behavior/AutoAbilityBehavior.h
    Source/GameLogic/Object/Behavior/BezierProjectileBehavior.cpp
    Source/GameLogic/Object/Behavior/BezierProjectileBehavior.h
    Source/GameLogic/Object/Behavior/BuildingBehavior.cpp
    Source/GameLogic/Object/Behavior/BuildingBehavior.h
    Source/GameLogic/Object/Behavior/ClearanceTestingSlowDeathBehavior.cpp
    Source/GameLogic/Object/Behavior/ClearanceTestingSlowDeathBehavior.h
    Source/GameLogic/Object/Behavior/ClickReactionBehavior.cpp
    Source/GameLogic/Object/Behavior/ClickReactionBehavior.h
    Source/GameLogic/Object/Behavior/DualWeaponBehavior.cpp
    Source/GameLogic/Object/Behavior/DualWeaponBehavior.h
    Source/GameLogic/Object/Behavior/DynamicPortalBehaviour.cpp
    Source/GameLogic/Object/Behavior/DynamicPortalBehaviour.h
    Source/GameLogic/Object/Behavior/EnragedBehavior.cpp
    Source/GameLogic/Object/Behavior/EnragedBehavior.h
    Source/GameLogic/Object/Behavior/GateOpenAndCloseBehavior.cpp
    Source/GameLogic/Object/Behavior/GateOpenAndCloseBehavior.h
    Source/GameLogic/Object/Behavior/GateProxyBehavior.cpp
    Source/GameLogic/Object/Behavior/GateProxyBehavior.h
    Source/GameLogic/Object/Behavior/GettingBuiltBehavior.cpp
    Source/GameLogic/Object/Behavior/GettingBuiltBehavior.h
    Source/GameLogic/Object/Behavior/GiantBirdSlowDeathBehavior.cpp
    Source/GameLogic/Object/Behavior/GiantBirdSlowDeathBehavior.h
    Source/GameLogic/Object/Behavior/HitReactionBehavior.cpp
    Source/GameLogic/Object/Behavior/HitReactionBehavior.h
    Source/GameLogic/Object/Behavior/OathbreakersFadeAwayBehavior.cpp
    Source/GameLogic/Object/Behavior/OathbreakersFadeAwayBehavior.h
    Source/GameLogic/Object/Behavior/PassiveAreaEffectBehavior.cpp
    Source/GameLogic/Object/Behavior/PassiveAreaEffectBehavior.h
    Source/GameLogic/Object/Behavior/RampageBehavior.cpp
    Source/GameLogic/Object/Behavior/RampageBehavior.h
    Source/GameLogic/Object/Behavior/ReplenishUnitsBehavior.cpp
    Source/GameLogic/Object/Behavior/ReplenishUnitsBehavior.h
    Source/GameLogic/Object/Behavior/RunOffMapBehavior.cpp
    Source/GameLogic/Object/Behavior/RunOffMapBehavior.h
    Source/GameLogic/Object/Behavior/ShareExperienceBehavior.cpp
    Source/GameLogic/Object/Behavior/ShareExperienceBehavior.h
    Source/GameLogic/Object/Behavior/SiegeDockingBehavior.cpp
    Source/GameLogic/Object/Behavior/SiegeDockingBehavior.h
    Source/GameLogic/Object/Behavior/SlaveWatcherBehavior.cpp
    Source/GameLogic/Object/Behavior/SlaveWatcherBehavior.h
    Source/GameLogic/Object/Behavior/SpawnUnitBehavior.cpp
    Source/GameLogic/Object/Behavior/SpawnUnitBehavior.h
    Source/GameLogic/Object/Behavior/WargBehavior.cpp
    Source/GameLogic/Object/Behavior/WargBehavior.h
    Source/GameLogic/Object/Body/DelayedDeathBody.cpp
    Source/GameLogic/Object/Body/DelayedDeathBody.h
    Source/GameLogic/Object/Body/DetachableRiderBody.cpp
    Source/GameLogic/Object/Body/DetachableRiderBody.h
    Source/GameLogic/Object/Body/FreeLifeBody.cpp
    Source/GameLogic/Object/Body/FreeLifeBody.h
    Source/GameLogic/Object/Body/OathbreakerBody.cpp
    Source/GameLogic/Object/Body/OathbreakerBody.h
    Source/GameLogic/Object/Body/PorcupineFormationBodyModule.cpp
    Source/GameLogic/Object/Body/PorcupineFormationBodyModule.h
    Source/GameLogic/Object/Body/RespawnBody.cpp
    Source/GameLogic/Object/Body/RespawnBody.h
    Source/GameLogic/Object/Body/SymbioticStructureBody.cpp
    Source/GameLogic/Object/Body/SymbioticStructureBody.h
    Source/GameLogic/Object/Collide/AODCrushCollide.cpp
    Source/GameLogic/Object/Collide/AODCrushCollide.h
    Source/GameLogic/Object/Collide/CivilianSpawnCollide.cpp
    Source/GameLogic/Object/Collide/CivilianSpawnCollide.h
    Source/GameLogic/Object/Collide/HordeMemberCollide.cpp
    Source/GameLogic/Object/Collide/HordeMemberCollide.h
    Source/GameLogic/Object/Create/ExperienceLevelCreate.cpp
    Source/GameLogic/Object/Create/ExperienceLevelCreate.h
    Source/GameLogic/Object/Damage/EvacuateDamage.cpp
    Source/GameLogic/Object/Damage/EvacuateDamage.h
    Source/GameLogic/Object/Damage/ReflectDamage.cpp
    Source/GameLogic/Object/Damage/ReflectDamage.h
    Source/GameLogic/Object/Die/HeroDie.cpp
    Source/GameLogic/Object/Die/HeroDie.h
    Source/GameLogic/Object/Die/RefundDie.cpp
    Source/GameLogic/Object/Die/RefundDie.h
    Source/GameLogic/Object/SpecialPower/CloudBreakSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/CloudBreakSpecialPower.h
    Source/GameLogic/Object/SpecialPower/CombineHordeSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/CombineHordeSpecialPower.h
    Source/GameLogic/Object/SpecialPower/DarknessSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/DarknessSpecialPower.h
    Source/GameLogic/Object/SpecialPower/DeflectSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/DeflectSpecialPower.h
    Source/GameLogic/Object/SpecialPower/DevastatelSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/DevastatelSpecialPower.h
    Source/GameLogic/Object/SpecialPower/DominateEnemySpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/DominateEnemySpecialPower.h
    Source/GameLogic/Object/SpecialPower/ElvenWoodSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/ElvenWoodSpecialPower.h
    Source/GameLogic/Object/SpecialPower/FellBeastSwoopPower.cpp
    Source/GameLogic/Object/SpecialPower/FellBeastSwoopPower.h
    Source/GameLogic/Object/SpecialPower/FreezingRainSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/FreezingRainSpecialPower.h
    Source/GameLogic/Object/SpecialPower/GiveUpgradeUpdate.cpp
    Source/GameLogic/Object/SpecialPower/GiveUpgradeUpdate.h
    Source/GameLogic/Object/SpecialPower/GloriousChargeUpdate.cpp
    Source/GameLogic/Object/SpecialPower/GloriousChargeUpdate.h
    Source/GameLogic/Object/SpecialPower/GrabPassengerSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/GrabPassengerSpecialPower.h
    Source/GameLogic/Object/SpecialPower/HeroModeSpecialAbilityUpdate.cpp
    Source/GameLogic/Object/SpecialPower/HeroModeSpecialAbilityUpdate.h
    Source/GameLogic/Object/SpecialPower/LevelGrantSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/LevelGrantSpecialPower.h
    Source/GameLogic/Object/SpecialPower/ManTheWallsSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/ManTheWallsSpecialPower.h
    Source/GameLogic/Object/SpecialPower/PlayerHealSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/PlayerHealSpecialPower.h
    Source/GameLogic/Object/SpecialPower/PlayerUpgradeSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/PlayerUpgradeSpecialPower.h
    Source/GameLogic/Object/SpecialPower/ProductionSpeedBonus.cpp
    Source/GameLogic/Object/SpecialPower/ProductionSpeedBonus.h
    Source/GameLogic/Object/SpecialPower/RepairSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/RepairSpecialPower.h
    Source/GameLogic/Object/SpecialPower/RousingSpeechUpdate.cpp
    Source/GameLogic/Object/SpecialPower/RousingSpeechUpdate.h
    Source/GameLogic/Object/SpecialPower/ScavengerSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/ScavengerSpecialPower.h
    Source/GameLogic/Object/SpecialPower/SiegeDeployHordeSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/SiegeDeployHordeSpecialPower.h
    Source/GameLogic/Object/SpecialPower/SiegeDeploySpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/SiegeDeploySpecialPower.h
    Source/GameLogic/Object/SpecialPower/SpecialDisguiseUpdate.cpp
    Source/GameLogic/Object/SpecialPower/SpecialDisguiseUpdate.h
    Source/GameLogic/Object/SpecialPower/SplitHordeSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/SplitHordeSpecialPower.h
    Source/GameLogic/Object/SpecialPower/StopSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/StopSpecialPower.h
    Source/GameLogic/Object/SpecialPower/TaintSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/TaintSpecialPower.h
    Source/GameLogic/Object/SpecialPower/ToggleHiddenSpecialAbilityUpdate.cpp
    Source/GameLogic/Object/SpecialPower/ToggleHiddenSpecialAbilityUpdate.h
    Source/GameLogic/Object/SpecialPower/ToggleMountedSpecialAbilityUpdate.cpp
    Source/GameLogic/Object/SpecialPower/ToggleMountedSpecialAbilityUpdate.h
    Source/GameLogic/Object/SpecialPower/WeaponChangeSpecialPowerModule.cpp
    Source/GameLogic/Object/SpecialPower/WeaponChangeSpecialPowerModule.h
    Source/GameLogic/Object/SpecialPower/WeaponFireSpecialAbilityUpdate.cpp
    Source/GameLogic/Object/SpecialPower/WeaponFireSpecialAbilityUpdate.h
    Source/GameLogic/Object/SpecialPower/WeaponSetSpecialAbilityUpdate.cpp
    Source/GameLogic/Object/SpecialPower/WeaponSetSpecialAbilityUpdate.h
    Source/GameLogic/Object/SpecialPower/WoundArrowUpdate.cpp
    Source/GameLogic/Object/SpecialPower/WoundArrowUpdate.h
    Source/GameLogic/Object/Update/AIUpdate/AnimalAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/AnimalAIUpdate.h
    Source/GameLogic/Object/Update/AIUpdate/FoundationAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/FoundationAIUpdate.h
    Source/GameLogic/Object/Update/AIUpdate/GiantBirdAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/GiantBirdAIUpdate.h
    Source/GameLogic/Object/Update/AIUpdate/HordeAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/HordeAIUpdate.h
    Source/GameLogic/Object/Update/AIUpdate/HordeWorkerAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/HordeWorkerAIUpdate.h
    Source/GameLogic/Object/Update/AIUpdate/SiegeAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/SiegeAIUpdate.h
    Source/GameLogic/Object/Update/ArrowStormUpdate.cpp
    Source/GameLogic/Object/Update/ArrowStormUpdate.h
    Source/GameLogic/Object/Update/AttributeModifierAuraUpdate.cpp
    Source/GameLogic/Object/Update/AttributeModifierAuraUpdate.h
    Source/GameLogic/Object/Update/AttributeModifierPoolUpdate.cpp
    Source/GameLogic/Object/Update/AttributeModifierPoolUpdate.h
    Source/GameLogic/Object/Update/AutoPickUpUpdate.cpp
    Source/GameLogic/Object/Update/AutoPickUpUpdate.h
    Source/GameLogic/Object/Update/BannerCarrierUpdate.cpp
    Source/GameLogic/Object/Update/BannerCarrierUpdate.h
    Source/GameLogic/Object/Update/BloodthirstyUpdate.cpp
    Source/GameLogic/Object/Update/BloodthirstyUpdate.h
    Source/GameLogic/Object/Update/BroadcastStealthUpdate.cpp
    Source/GameLogic/Object/Update/BroadcastStealthUpdate.h
    Source/GameLogic/Object/Update/CivilianSpawnUpdate.cpp
    Source/GameLogic/Object/Update/CivilianSpawnUpdate.h
    Source/GameLogic/Object/Update/CritterEmitter.cpp
    Source/GameLogic/Object/Update/CritterEmitter.h
    Source/GameLogic/Object/Update/DelayedLuaEventUpdate.cpp
    Source/GameLogic/Object/Update/DelayedLuaEventUpdate.h
    Source/GameLogic/Object/Update/DestroyEnvironmentUpdate.cpp
    Source/GameLogic/Object/Update/DestroyEnvironmentUpdate.h
    Source/GameLogic/Object/Update/DetachableRiderUpdate.cpp
    Source/GameLogic/Object/Update/DetachableRiderUpdate.h
    Source/GameLogic/Object/Update/DockUpdate/MonsterDockUpdate.cpp
    Source/GameLogic/Object/Update/DockUpdate/MonsterDockUpdate.h
    Source/GameLogic/Object/Update/EmotionTrackerUpdate.cpp
    Source/GameLogic/Object/Update/EmotionTrackerUpdate.h
    Source/GameLogic/Object/Update/EntEnraged.cpp
    Source/GameLogic/Object/Update/EntEnraged.h
    Source/GameLogic/Object/Update/FadeAndDieOrnamentUpdate.cpp
    Source/GameLogic/Object/Update/FadeAndDieOrnamentUpdate.h
    Source/GameLogic/Object/Update/LargeGroupAudioUpdate.cpp
    Source/GameLogic/Object/Update/LargeGroupAudioUpdate.h
    Source/GameLogic/Object/Update/LargeGroupBonusUpdate.cpp
    Source/GameLogic/Object/Update/LargeGroupBonusUpdate.h
    Source/GameLogic/Object/Update/ModelConditionSpecialAbilityUpdate.cpp
    Source/GameLogic/Object/Update/ModelConditionSpecialAbilityUpdate.h
    Source/GameLogic/Object/Update/OneRingPenaltyUpdate.cpp
    Source/GameLogic/Object/Update/OneRingPenaltyUpdate.h
    Source/GameLogic/Object/Update/PartTheHeavensUpdate.cpp
    Source/GameLogic/Object/Update/PartTheHeavensUpdate.h
    Source/GameLogic/Object/Update/RainOfFireUpdate.cpp
    Source/GameLogic/Object/Update/RainOfFireUpdate.h
    Source/GameLogic/Object/Update/RespawnUpdate.cpp
    Source/GameLogic/Object/Update/RespawnUpdate.h
    Source/GameLogic/Object/Update/RubbleRiseUpdate.cpp
    Source/GameLogic/Object/Update/RubbleRiseUpdate.h
    Source/GameLogic/Object/Update/SpecialEnemySenseUpdate.cpp
    Source/GameLogic/Object/Update/SpecialEnemySenseUpdate.h
    Source/GameLogic/Object/Update/TemporarilyDefectUpdate.cpp
    Source/GameLogic/Object/Update/TemporarilyDefectUpdate.h
    Source/GameLogic/Object/Update/WallUpgradeUpdate.cpp
    Source/GameLogic/Object/Update/WallUpgradeUpdate.h
    Source/GameLogic/Object/Update/WeaponModeSpecialPowerUpdate.cpp
    Source/GameLogic/Object/Update/WeaponModeSpecialPowerUpdate.h
    Source/GameLogic/Object/Upgrade/AttributeModifierUpgrade.cpp
    Source/GameLogic/Object/Upgrade/AttributeModifierUpgrade.h
    Source/GameLogic/Object/Upgrade/AudioLoopUpgrade.cpp
    Source/GameLogic/Object/Upgrade/AudioLoopUpgrade.h
    Source/GameLogic/Object/Upgrade/BaseUpgrade.cpp
    Source/GameLogic/Object/Upgrade/BaseUpgrade.h
    Source/GameLogic/Object/Upgrade/CastleUpgrade.cpp
    Source/GameLogic/Object/Upgrade/CastleUpgrade.h
    Source/GameLogic/Object/Upgrade/GarrisonUpgrade.cpp
    Source/GameLogic/Object/Upgrade/GarrisonUpgrade.h
    Source/GameLogic/Object/Upgrade/GeometryUpgrade.cpp
    Source/GameLogic/Object/Upgrade/GeometryUpgrade.h
    Source/GameLogic/Object/Upgrade/LevelUpUpgrade.cpp
    Source/GameLogic/Object/Upgrade/LevelUpUpgrade.h
    Source/GameLogic/Object/Upgrade/TooltipUpgrade.cpp
    Source/GameLogic/Object/Upgrade/TooltipUpgrade.h
    Source/GameLogic/Object/Weapon.cpp
    Source/GameLogic/Object/WeaponEffects/DamageNugget.cpp
    Source/GameLogic/Object/WeaponEffects/MetaImpactNugget.cpp
    Source/GameLogic/Object/WeaponEffects/ProjectileNugget.cpp
    Source/GameLogic/System/EmotionNugget.cpp
    Source/GameLogic/System/EmotionNugget.h
)

# These differ between Generals and Zero Hour, so they are not in Common. BFME, which is based on
# Zero Hour, takes its version until it has its own or the file is shared.
set(zerohour "${PROJECT_SOURCE_DIR}/GeneralsMD/Code")
target_sources(b_gameengine PRIVATE
    "${zerohour}/GameEngine/Source/Common/CommandLine.cpp"
    "${zerohour}/GameEngine/Source/Common/RTS/ActionManager.cpp"
    "${zerohour}/GameEngine/Source/Common/RTS/Player.cpp"
    "${zerohour}/GameEngine/Source/Common/System/BuildAssistant.cpp"
    "${zerohour}/GameEngine/Source/Common/System/MemoryInit.cpp"
    "${zerohour}/GameEngine/Source/Common/UserPreferences.cpp"
    "${zerohour}/GameEngine/Source/GameClient/Drawable.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/ControlBar/ControlBar.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/ControlBar/ControlBarCommand.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/ControlBar/ControlBarCommandProcessing.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/LanGameOptionsMenu.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/MainMenu.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/PopupPlayerInfo.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/ScoreScreen.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/SkirmishGameOptionsMenu.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/WOLGameSetupMenu.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/WOLQuickMatchMenu.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/WOLWelcomeMenu.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GUI/LoadScreen.cpp"
    "${zerohour}/GameEngine/Source/GameClient/GameClient.cpp"
    "${zerohour}/GameEngine/Source/GameClient/InGameUI.cpp"
    "${zerohour}/GameEngine/Source/GameClient/MessageStream/CommandXlat.cpp"
    "${zerohour}/GameEngine/Source/GameClient/MessageStream/SelectionXlat.cpp"
    "${zerohour}/GameEngine/Source/GameClient/System/ParticleSys.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/AI/AIGroup.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/AI/AIGuard.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/AI/AIPathfind.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/AI/AIPlayer.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/AI/AIStates.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Behavior/CountermeasuresBehavior.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Behavior/GenerateMinefieldBehavior.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Behavior/ParkingPlaceBehavior.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Behavior/SpawnBehavior.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Body/ActiveBody.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Contain/GarrisonContain.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Contain/OpenContain.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Contain/OverlordContain.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Contain/TransportContain.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Contain/TunnelContain.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Create/LockWeaponCreate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Helper/StatusDamageHelper.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Helper/SubdualDamageHelper.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Helper/TempWeaponBonusHelper.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Object.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/PartitionManager.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/SpecialPower/SpecialPowerModule.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/AIUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/AIUpdate/ChinookAIUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/AIUpdate/DeployStyleAIUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/AIUpdate/JetAIUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/AIUpdate/MissileAIUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/AssistedTargetingUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/CommandButtonHuntUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/DockUpdate/SupplyCenterDockUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/LaserUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/OCLUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/ParticleUplinkCannonUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/PhysicsUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Update/SpecialAbilityUpdate.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/Object/Weapon.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/ScriptEngine/ScriptActions.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/ScriptEngine/ScriptConditions.cpp"
    "${zerohour}/GameEngine/Source/GameLogic/System/GameLogic.cpp"
)
# The headers of BFME are next to their sources.
target_include_directories(b_gameengine PUBLIC Source)
# For the headers of these files that only Zero Hour has.
target_include_directories(b_gameengine PUBLIC
    "${zerohour}/GameEngine/Include"
    # wwshade/...
    "${zerohour}/Libraries/Source/WWVegas"
)

# WW3D2/..., WWDownload/... (Common/Libraries/Source/WWVegas), also from public headers
# (GameNetwork/DownloadManager.h). The programs link the library themselves.
target_include_directories(b_gameengine PUBLIC $<TARGET_PROPERTY:c_wwdownload,INTERFACE_INCLUDE_DIRECTORIES>)

target_compile_definitions(b_gameengine PRIVATE
    _MBCS
    _LIB
    $<$<CONFIG:Debug>:BROWSER_DEBUG>
)

target_link_libraries(b_gameengine
    PUBLIC
        c_file
        c_subsystem
        c_string
        c_memorypool
        c_ini
        c_xfer
        c_wwlib
        gamespy-sdk::gamespy
        # Direct3D 8, and on Unix the Win32 functions from Common/Compat.
        rts_d3d8
        # The public header WebBrowser.h includes the generated BrowserDispatch.h. The
        # objects are only merged into this library.
        $<$<BOOL:${WIN32}>:c_eabrowserdispatch>
    PRIVATE
        rts_config
        c_compression
        nbench::benchmark
        $<$<BOOL:${WIN32}>:rts_dbghelp>
        safedisc-stub::safedisc
)

if(UNIX)
    # The tables of angles and colors have ints like 0xFFFFF001.
    target_compile_options(b_gameengine PRIVATE -Wno-narrowing)
endif()

# The library names of the original project.
set_target_properties(b_gameengine PROPERTIES
    OUTPUT_NAME GameEngine
    OUTPUT_NAME_DEBUG GameEngineDebug
    OUTPUT_NAME_INTERNAL GameEngineInternal
)

target_precompile_headers(b_gameengine PRIVATE ${PROJECT_SOURCE_DIR}/Common/GameEngine/Include/Precompiled/PreRTS.h)
