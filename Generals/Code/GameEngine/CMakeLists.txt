# Game logic and client engine (Generals), from GameEngine.dsp.
add_library(g_gameengine STATIC)

target_sources(g_gameengine PRIVATE
    Source/Common/Thing/Module.cpp
    Source/Common/Thing/ModuleFactory.cpp
    Source/Common/Thing/ThingFactory.cpp
    Source/Common/Thing/ThingTemplate.cpp
    Source/Common/System/SaveGame/GameState.cpp
    Source/Common/System/SaveGame/GameStateMap.cpp
    Source/Common/System/BuildAssistant.cpp
    Source/Common/System/Debug.cpp
    Source/Common/System/FunctionLexicon.cpp
    Source/Common/System/GameMemory.cpp
    Source/Common/System/KindOf.cpp
    Source/Common/System/MemoryInit.cpp
    Source/Common/System/Radar.cpp
    Source/Common/System/registry.cpp
    Source/Common/System/Upgrade.cpp
    Source/Common/System/Xfer.cpp
    Source/Common/INI/INI.cpp
    Source/Common/INI/INICommandButton.cpp
    Source/Common/INI/INIMapCache.cpp
    Source/Common/INI/INIMultiplayer.cpp
    Source/Common/RTS/ActionManager.cpp
    Source/Common/RTS/Energy.cpp
    Source/Common/RTS/Money.cpp
    Source/Common/RTS/Player.cpp
    Source/Common/RTS/PlayerTemplate.cpp
    Source/Common/RTS/SpecialPower.cpp
    Source/Common/RTS/Team.cpp
    Source/Common/RTS/TunnelTracker.cpp
    Source/Common/BitFlags.cpp
    Source/Common/CommandLine.cpp
    Source/Common/GameEngine.cpp
    Source/Common/GlobalData.cpp
    Source/Common/MessageStream.cpp
    Source/Common/MultiplayerSettings.cpp
    Source/Common/SkirmishBattleHonors.cpp
    Source/Common/StateMachine.cpp
    Source/Common/UserPreferences.cpp
    Source/GameLogic/AI/AI.cpp
    Source/GameLogic/AI/AIGroup.cpp
    Source/GameLogic/AI/AIGuard.cpp
    Source/GameLogic/AI/AIPathfind.cpp
    Source/GameLogic/AI/AIPlayer.cpp
    Source/GameLogic/AI/AISkirmishPlayer.cpp
    Source/GameLogic/AI/AIStates.cpp
    Source/GameLogic/AI/AITNGuard.cpp
    Source/GameLogic/AI/TurretAI.cpp
    Source/GameLogic/Object/Behavior/AutoHealBehavior.cpp
    Source/GameLogic/Object/Behavior/DumbProjectileBehavior.cpp
    Source/GameLogic/Object/Behavior/FireWeaponWhenDeadBehavior.cpp
    Source/GameLogic/Object/Behavior/GenerateMinefieldBehavior.cpp
    Source/GameLogic/Object/Behavior/MinefieldBehavior.cpp
    Source/GameLogic/Object/Behavior/ParkingPlaceBehavior.cpp
    Source/GameLogic/Object/Update/PhysicsUpdate.cpp
    Source/GameLogic/Object/Behavior/PropagandaTowerBehavior.cpp
    Source/GameLogic/Object/Behavior/RebuildHoleBehavior.cpp
    Source/GameLogic/Object/Behavior/SlowDeathBehavior.cpp
    Source/GameLogic/Object/Behavior/SpawnBehavior.cpp
    Source/GameLogic/Object/Body/ActiveBody.cpp
    Source/GameLogic/Object/Body/HiveStructureBody.cpp
    Source/GameLogic/Object/Collide/CrateCollide/ConvertToCarBombCrateCollide.cpp
    Source/GameLogic/Object/Collide/CrateCollide/ConvertToHijackedVehicleCrateCollide.cpp
    Source/GameLogic/Object/Collide/CrateCollide/CrateCollide.cpp
    Source/GameLogic/Object/Collide/CrateCollide/SalvageCrateCollide.cpp
    Source/GameLogic/Object/Collide/FireWeaponCollide.cpp
    Source/GameLogic/Object/Contain/CaveContain.cpp
    Source/GameLogic/Object/Contain/GarrisonContain.cpp
    Source/GameLogic/Object/Contain/MobNexusContain.cpp
    Source/GameLogic/Object/Contain/OpenContain.cpp
    Source/GameLogic/Object/Contain/OverlordContain.cpp
    Source/GameLogic/Object/Contain/ParachuteContain.cpp
    Source/GameLogic/Object/Contain/TransportContain.cpp
    Source/GameLogic/Object/Contain/TunnelContain.cpp
    Source/GameLogic/Object/Create/GrantUpgradeCreate.cpp
    Source/GameLogic/Object/Damage/TransitionDamageFX.cpp
    Source/GameLogic/Object/Die/CreateObjectDie.cpp
    Source/GameLogic/Object/Die/DieModule.cpp
    Source/GameLogic/Object/Die/FXListDie.cpp
    Source/GameLogic/Object/Die/RebuildHoleExposeDie.cpp
    Source/GameLogic/Object/SpecialPower/DemoralizeSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/OCLSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/SpecialAbility.cpp
    Source/GameLogic/Object/SpecialPower/SpecialPowerModule.cpp
    Source/GameLogic/Object/Update/ProductionExitUpdate/SupplyCenterProductionExitUpdate.cpp
    Source/GameLogic/Object/Update/DockUpdate/DockUpdate.cpp
    Source/GameLogic/Object/Update/DockUpdate/RailedTransportDockUpdate.cpp
    Source/GameLogic/Object/Update/DockUpdate/SupplyCenterDockUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/ChinookAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/DeliverPayloadAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/DeployStyleAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/DozerAIUpdate.cpp
    Source/GameLogic/Object/Update/EMPUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/HackInternetAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/JetAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/MissileAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/RailroadGuideAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/SupplyTruckAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/WorkerAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate.cpp
    Source/GameLogic/Object/Update/AssistedTargetingUpdate.cpp
    Source/GameLogic/Object/Update/BattlePlanUpdate.cpp
    Source/GameLogic/Object/Update/BoneFXUpdate.cpp
    Source/GameLogic/Object/Update/CommandButtonHuntUpdate.cpp
    Source/GameLogic/Object/Update/DelayedWeaponSetUpgradeUpdate.cpp
    Source/GameLogic/Object/Update/DemoTrapUpdate.cpp
    Source/GameLogic/Object/Update/FireOCLAfterWeaponCooldownUpdate.cpp
    Source/GameLogic/Object/Update/FireWeaponUpdate.cpp
    Source/GameLogic/Object/Update/FlammableUpdate.cpp
    Source/GameLogic/Object/Update/HordeUpdate.cpp
    Source/GameLogic/Object/Update/MissileLauncherBuildingUpdate.cpp
    Source/GameLogic/Object/Update/OCLUpdate.cpp
    Source/GameLogic/Object/Update/ParticleUplinkCannonUpdate.cpp
    Source/GameLogic/Object/Update/ProductionUpdate.cpp
    Source/GameLogic/Object/Update/ProjectileStreamUpdate.cpp
    Source/GameLogic/Object/Update/SlavedUpdate.cpp
    Source/GameLogic/Object/Update/SpecialAbilityUpdate.cpp
    Source/GameLogic/Object/Update/SpyVisionUpdate.cpp
    Source/GameLogic/Object/Update/StealthDetectorUpdate.cpp
    Source/GameLogic/Object/Update/StealthUpdate.cpp
    Source/GameLogic/Object/Update/StickyBombUpdate.cpp
    Source/GameLogic/Object/Upgrade/ArmorUpgrade.cpp
    Source/GameLogic/Object/Upgrade/CommandSetUpgrade.cpp
    Source/GameLogic/Object/Upgrade/DelayedUpgrade.cpp
    Source/GameLogic/Object/Upgrade/StatusBitsUpgrade.cpp
    Source/GameLogic/Object/Upgrade/StealthUpgrade.cpp
    Source/GameLogic/Object/Upgrade/SubObjectsUpgrade.cpp
    Source/GameLogic/Object/Upgrade/UpgradeModule.cpp
    Source/GameLogic/Object/FiringTracker.cpp
    Source/GameLogic/Object/Locomotor.cpp
    Source/GameLogic/Object/Object.cpp
    Source/GameLogic/Object/ObjectCreationList.cpp
    Source/GameLogic/Object/PartitionManager.cpp
    Source/GameLogic/Object/Weapon.cpp
    Source/GameLogic/Object/WeaponSet.cpp
    Source/GameLogic/System/Damage.cpp
    Source/GameLogic/System/GameLogic.cpp
    Source/GameLogic/System/GameLogicDispatch.cpp
    Source/GameLogic/Map/PolygonTrigger.cpp
    Source/GameLogic/Map/SidesList.cpp
    Source/GameLogic/Map/TerrainLogic.cpp
    Source/GameLogic/ScriptEngine/ScriptActions.cpp
    Source/GameLogic/ScriptEngine/ScriptConditions.cpp
    Source/GameClient/MessageStream/CommandXlat.cpp
    Source/GameClient/MessageStream/LookAtXlat.cpp
    Source/GameClient/MessageStream/MetaEvent.cpp
    Source/GameClient/MessageStream/PlaceEventTranslator.cpp
    Source/GameClient/MessageStream/SelectionXlat.cpp
    Source/GameLogic/Object/Update/LaserUpdate.cpp
    Source/GameClient/System/CampaignManager.cpp
    Source/GameClient/System/ParticleSys.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/DisconnectWindow.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/LanGameOptionsMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/LanLobbyMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/MainMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/OptionsMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/PopupHostGame.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/PopupPlayerInfo.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/ScoreScreen.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/SkirmishGameOptionsMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLGameSetupMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLLobbyMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLMapSelectMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLQuickMatchMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLWelcomeMenu.cpp
    Source/GameClient/GUI/GUICallbacks/ControlBarCallback.cpp
    Source/GameClient/GUI/GUICallbacks/ControlBarPopupDescription.cpp
    Source/GameClient/GUI/ControlBar/ControlBar.cpp
    Source/GameClient/GUI/ControlBar/ControlBarCommand.cpp
    Source/GameClient/GUI/ControlBar/ControlBarCommandProcessing.cpp
    Source/GameClient/GUI/ControlBar/ControlBarMultiSelect.cpp
    Source/GameClient/GUI/ControlBar/ControlBarOCLTimer.cpp
    Source/GameClient/GUI/DisconnectMenu/DisconnectMenu.cpp
    Source/GameClient/GUI/GameWindowTransitionsStyles.cpp
    Source/GameClient/GUI/LoadScreen.cpp
    Source/GameClient/Drawable.cpp
    Source/GameClient/Eva.cpp
    Source/GameClient/GameClient.cpp
    Source/GameClient/InGameUI.cpp
    Source/GameClient/MapUtil.cpp
    Source/GameClient/SelectionInfo.cpp
    Source/GameNetwork/GameSpy/Thread/PeerThread.cpp
    Source/GameNetwork/GameSpy/Thread/PersistentStorageThread.cpp
    Source/GameNetwork/GameSpy/Chat.cpp
    Source/GameNetwork/GameSpy/LobbyUtils.cpp
    Source/GameNetwork/GameSpy/MainMenuUtils.cpp
    Source/GameNetwork/GameSpy/PeerDefs.cpp
    Source/GameNetwork/GameSpy/StagingRoomGameInfo.cpp
    Source/GameNetwork/ConnectionManager.cpp
    Source/GameNetwork/LANAPICallbacks.cpp
    Source/GameNetwork/LANAPIhandlers.cpp
    Source/GameNetwork/GameInfo.cpp
    Source/GameNetwork/GUIUtil.cpp
    Include/Common/BattleHonors.h
    Include/Common/BuildAssistant.h
    Include/Common/CustomMatchPreferences.h
    Include/Common/Energy.h
    Include/Common/GameCommon.h
    Include/Common/GlobalData.h
    Include/Common/INI.h
    Include/Common/KindOf.h
    Include/Common/MessageStream.h
    Include/Common/ModelState.h
    Include/Common/MultiplayerSettings.h
    Include/Common/Player.h
    Include/Common/PlayerTemplate.h
    Include/Common/SkirmishBattleHonors.h
    Include/Common/SpecialPowerType.h
    Include/Common/TerrainTypes.h
    Include/Common/ThingFactory.h
    Include/Common/ThingTemplate.h
    Include/Common/Upgrade.h
    Include/Common/UserPreferences.h
    Include/Common/WellKnownKeys.h
    Include/Common/Xfer.h
    Include/GameLogic/Module/ActiveBody.h
    Include/GameLogic/Module/AIUpdate.h
    Include/GameLogic/Module/AssistedTargetingUpdate.h
    Include/GameLogic/Module/AutoHealBehavior.h
    Include/GameLogic/Module/BattlePlanUpdate.h
    Include/GameLogic/Module/BehaviorModule.h
    Include/GameLogic/Module/BodyModule.h
    Include/GameLogic/Module/ChinookAIUpdate.h
    Include/GameLogic/Module/ContainModule.h
    Include/GameLogic/Module/CrateCollide.h
    Include/GameLogic/Module/DefaultProductionExitUpdate.h
    Include/GameLogic/Module/DelayedUpgrade.h
    Include/GameLogic/Module/DelayedWeaponSetUpgradeUpdate.h
    Include/GameLogic/Module/DeployStyleAIUpdate.h
    Include/GameLogic/Module/EMPUpdate.h
    Include/GameLogic/Module/FireOCLAfterWeaponCooldownUpdate.h
    Include/GameLogic/Module/FireWeaponCollide.h
    Include/GameLogic/Module/FireWeaponWhenDamagedBehavior.h
    Include/GameLogic/Module/FireWeaponWhenDeadBehavior.h
    Include/GameLogic/Module/FXListDie.h
    Include/GameLogic/Module/GarrisonContain.h
    Include/GameLogic/Module/GenerateMinefieldBehavior.h
    Include/GameLogic/Module/HackInternetAIUpdate.h
    Include/GameLogic/Module/JetAIUpdate.h
    Include/GameLogic/Module/MissileAIUpdate.h
    Include/GameLogic/Module/MissileLauncherBuildingUpdate.h
    Include/GameLogic/Module/OCLUpdate.h
    Include/GameLogic/Module/OpenContain.h
    Include/GameLogic/Module/OverlordContain.h
    Include/GameLogic/Module/ParkingPlaceBehavior.h
    Include/GameLogic/Module/ParticleUplinkCannonUpdate.h
    Include/GameLogic/Module/PhysicsUpdate.h
    Include/GameLogic/Module/RailroadGuideAIUpdate.h
    Include/GameLogic/Module/SpawnBehavior.h
    Include/GameLogic/Module/SpecialAbilityUpdate.h
    Include/GameLogic/Module/SpecialPowerModule.h
    Include/GameLogic/Module/SpyVisionUpdate.h
    Include/GameLogic/Module/StatusBitsUpgrade.h
    Include/GameLogic/Module/StealthUpdate.h
    Include/GameLogic/Module/StickyBombUpdate.h
    Include/GameLogic/Module/TransportContain.h
    Include/GameLogic/Module/TunnelContain.h
    Include/GameLogic/Module/UpdateModule.h
    Include/GameLogic/Module/UpgradeModule.h
    Include/GameLogic/AI.h
    Include/GameLogic/AIGuard.h
    Include/GameLogic/AIPathfind.h
    Include/GameLogic/AIPlayer.h
    Include/GameLogic/AIStateMachine.h
    Include/GameLogic/Damage.h
    Include/GameLogic/GameLogic.h
    Include/GameLogic/Locomotor.h
    Include/GameLogic/Object.h
    Include/GameLogic/ObjectCreationList.h
    Include/Common/ObjectStatusTypes.h
    Include/GameLogic/ObjectStatusBits.h
    Include/GameLogic/PartitionManager.h
    Include/GameLogic/PolygonTrigger.h
    Include/GameLogic/ScriptActions.h
    Include/GameLogic/Weapon.h
    Include/GameLogic/WeaponSet.h
    Include/GameLogic/WeaponSetType.h
    Include/GameLogic/Module/LaserUpdate.h
    Include/GameClient/CampaignManager.h
    Include/GameClient/ControlBar.h
    Include/GameClient/Drawable.h
    Include/GameClient/Eva.h
    Include/GameClient/GameClient.h
    Include/GameClient/GUICallbacks.h
    Include/GameClient/InGameUI.h
    Include/GameClient/LoadScreen.h
    Include/GameClient/ParticleSys.h
    Include/GameClient/View.h
    Include/GameNetwork/GameSpy/GSConfig.h
    Include/GameNetwork/GameSpy/MainMenuUtils.h
    Include/GameNetwork/GameInfo.h
)

# The sources and headers both games share (Common/GameEngine).
rts_add_shared_sources(g_gameengine c_gameengine)

target_include_directories(g_gameengine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
)
# WW3D2/..., WWDownload/... (Common/Libraries/Source/WWVegas), also from public headers
# (GameNetwork/DownloadManager.h). The programs link the library themselves.
target_include_directories(g_gameengine PUBLIC $<TARGET_PROPERTY:c_wwdownload,INTERFACE_INCLUDE_DIRECTORIES>)

target_compile_definitions(g_gameengine PRIVATE
    _MBCS
    _LIB
    $<$<CONFIG:Debug>:BROWSER_DEBUG>
)

target_link_libraries(g_gameengine
    PUBLIC
        c_wwlib
        gamespy-sdk::gamespy
        $<$<BOOL:${WIN32}>:min-dx8-sdk::dx8>
        # Elsewhere: Direct3D 8 and the Win32 functions from Common/Compat.
        $<$<BOOL:${UNIX}>:rts_d3d8>
        # The public header WebBrowser.h includes the generated BrowserDispatch.h. The
        # objects are only merged into this library.
        $<$<BOOL:${WIN32}>:c_eabrowserdispatch>
    PRIVATE
        rts_config
        c_compression_lib
        nbench::benchmark
        $<$<BOOL:${WIN32}>:rts_dbghelp>
        safedisc-stub::safedisc
)

if(UNIX)
    # The tables of angles and colors have ints like 0xFFFFF001.
    target_compile_options(g_gameengine PRIVATE -Wno-narrowing)
endif()

# The library names of the original project.
set_target_properties(g_gameengine PROPERTIES
    OUTPUT_NAME GameEngine
    OUTPUT_NAME_DEBUG GameEngineDebug
    OUTPUT_NAME_INTERNAL GameEngineInternal
)

target_precompile_headers(g_gameengine PRIVATE ${PROJECT_SOURCE_DIR}/Common/GameEngine/Include/Precompiled/PreRTS.h)

# VC6 code generation as in the original project (browse information).
rts_target_vc6_browse_info(g_gameengine)

# GameMemory.cpp links the library by name (#pragma comment(lib, ...)), to have its
# operator new/delete linked ahead of the C runtime's.
target_link_directories(g_gameengine INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
