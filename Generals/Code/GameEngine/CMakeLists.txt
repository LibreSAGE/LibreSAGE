# Game logic and client engine (Generals), from GameEngine.dsp.
add_library(g_gameengine STATIC)

target_sources(g_gameengine PRIVATE
    Source/Common/Thing/Module.cpp
    Source/Common/Thing/ModuleFactory.cpp
    Source/Common/Thing/ThingTemplate.cpp
    Source/Common/System/BuildAssistant.cpp
    Source/Common/System/Debug.cpp
    Source/Common/System/MemoryInit.cpp
    Source/Common/System/Radar.cpp
    Source/Common/RTS/ActionManager.cpp
    Source/Common/RTS/Player.cpp
    Source/Common/CommandLine.cpp
    Source/Common/GameEngine.cpp
    Source/Common/GlobalData.cpp
    Source/Common/MessageStream.cpp
    Source/Common/SkirmishBattleHonors.cpp
    Source/Common/StateMachine.cpp
    Source/Common/UserPreferences.cpp
    Source/GameLogic/AI/AIGroup.cpp
    Source/GameLogic/AI/AIGuard.cpp
    Source/GameLogic/AI/AIPathfind.cpp
    Source/GameLogic/AI/AIPlayer.cpp
    Source/GameLogic/AI/AISkirmishPlayer.cpp
    Source/GameLogic/AI/AIStates.cpp
    Source/GameLogic/Object/Behavior/GenerateMinefieldBehavior.cpp
    Source/GameLogic/Object/Behavior/ParkingPlaceBehavior.cpp
    Source/GameLogic/Object/Update/PhysicsUpdate.cpp
    Source/GameLogic/Object/Behavior/SpawnBehavior.cpp
    Source/GameLogic/Object/Body/ActiveBody.cpp
    Source/GameLogic/Object/Collide/CrateCollide/CrateCollide.cpp
    Source/GameLogic/Object/Collide/CrateCollide/SalvageCrateCollide.cpp
    Source/GameLogic/Object/Contain/GarrisonContain.cpp
    Source/GameLogic/Object/Contain/OpenContain.cpp
    Source/GameLogic/Object/Contain/OverlordContain.cpp
    Source/GameLogic/Object/Contain/ParachuteContain.cpp
    Source/GameLogic/Object/Contain/TransportContain.cpp
    Source/GameLogic/Object/Contain/TunnelContain.cpp
    Source/GameLogic/Object/Die/CreateObjectDie.cpp
    Source/GameLogic/Object/Die/FXListDie.cpp
    Source/GameLogic/Object/SpecialPower/OCLSpecialPower.cpp
    Source/GameLogic/Object/SpecialPower/SpecialPowerModule.cpp
    Source/GameLogic/Object/Update/DockUpdate/SupplyCenterDockUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/ChinookAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/DeliverPayloadAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/DeployStyleAIUpdate.cpp
    Source/GameLogic/Object/Update/EMPUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/HackInternetAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/JetAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/MissileAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/RailroadGuideAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate/SupplyTruckAIUpdate.cpp
    Source/GameLogic/Object/Update/AIUpdate.cpp
    Source/GameLogic/Object/Update/AssistedTargetingUpdate.cpp
    Source/GameLogic/Object/Update/CommandButtonHuntUpdate.cpp
    Source/GameLogic/Object/Update/DelayedWeaponSetUpgradeUpdate.cpp
    Source/GameLogic/Object/Update/OCLUpdate.cpp
    Source/GameLogic/Object/Update/ParticleUplinkCannonUpdate.cpp
    Source/GameLogic/Object/Update/ProjectileStreamUpdate.cpp
    Source/GameLogic/Object/Update/SpecialAbilityUpdate.cpp
    Source/GameLogic/Object/Update/SpyVisionUpdate.cpp
    Source/GameLogic/Object/Update/StealthDetectorUpdate.cpp
    Source/GameLogic/Object/Update/StealthUpdate.cpp
    Source/GameLogic/Object/Update/StickyBombUpdate.cpp
    Source/GameLogic/Object/Upgrade/DelayedUpgrade.cpp
    Source/GameLogic/Object/Locomotor.cpp
    Source/GameLogic/Object/Object.cpp
    Source/GameLogic/Object/ObjectCreationList.cpp
    Source/GameLogic/Object/PartitionManager.cpp
    Source/GameLogic/Object/Weapon.cpp
    Source/GameLogic/Object/WeaponSet.cpp
    Source/GameLogic/System/GameLogic.cpp
    Source/GameLogic/System/GameLogicDispatch.cpp
    Source/GameLogic/Map/TerrainLogic.cpp
    Source/GameLogic/ScriptEngine/ScriptActions.cpp
    Source/GameLogic/ScriptEngine/ScriptConditions.cpp
    Source/GameClient/MessageStream/CommandXlat.cpp
    Source/GameClient/MessageStream/MetaEvent.cpp
    Source/GameClient/MessageStream/PlaceEventTranslator.cpp
    Source/GameClient/MessageStream/SelectionXlat.cpp
    Source/GameLogic/Object/Update/LaserUpdate.cpp
    Source/GameClient/System/CampaignManager.cpp
    Source/GameClient/System/ParticleSys.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/LanGameOptionsMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/LanLobbyMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/MainMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/OptionsMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/PopupHostGame.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/PopupPlayerInfo.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/ScoreScreen.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/SkirmishGameOptionsMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLGameSetupMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLQuickMatchMenu.cpp
    Source/GameClient/GUI/GUICallbacks/Menus/WOLWelcomeMenu.cpp
    Source/GameClient/GUI/GUICallbacks/ControlBarPopupDescription.cpp
    Source/GameClient/GUI/ControlBar/ControlBar.cpp
    Source/GameClient/GUI/ControlBar/ControlBarCommand.cpp
    Source/GameClient/GUI/ControlBar/ControlBarCommandProcessing.cpp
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
    Source/GameNetwork/GameSpy/LobbyUtils.cpp
    Source/GameNetwork/GameSpy/MainMenuUtils.cpp
    Source/GameNetwork/ConnectionManager.cpp
    Source/GameNetwork/GameInfo.cpp
    Source/GameNetwork/GUIUtil.cpp
    Include/Common/BattleHonors.h
    Include/Common/GameMath.h
    Include/Common/MessageStream.h
    Include/Common/TerrainTypes.h
    Include/GameLogic/Module/DelayedUpgrade.h
    Include/GameLogic/Module/DelayedWeaponSetUpgradeUpdate.h
    Include/GameLogic/Module/EMPUpdate.h
    Include/GameLogic/Module/FXListDie.h
    Include/GameLogic/Module/SpyVisionUpdate.h
    Include/GameLogic/Module/StealthUpdate.h
    Include/GameLogic/AI.h
    Include/GameLogic/AIPathfind.h
    Include/GameLogic/AIStateMachine.h
    Include/GameLogic/ObjectCreationList.h
    Include/GameLogic/ScriptActions.h
    Include/GameClient/ControlBar.h
    Include/GameClient/Drawable.h
    Include/GameClient/Eva.h
    Include/GameClient/InGameUI.h
    Include/GameClient/LoadScreen.h
    Include/GameClient/View.h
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
        c_file
        c_subsystem
        c_string
        c_memorypool
        c_ini
        c_xfer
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
