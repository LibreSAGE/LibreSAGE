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
