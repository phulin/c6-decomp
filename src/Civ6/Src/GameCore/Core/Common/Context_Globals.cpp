#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Reconstruction/src/GameCore/Interfaces/IErrorResults1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/MSVC2012.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

// Linux XP2 RVA 0x290b920
GameCore::Player::Manager & GameCore::Context::Globals::GetPlayerManager() {
    return ms_pkCurrentGame->GetPlayerManager();
}

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x290b8c0
GameCore::Interfaces::ILogFile1 * Globals::GetLogFile() {
    auto* loggingManager = ms_pkLoggingManager;
    if (loggingManager) return loggingManager->GetLogFile(0x2a318542);
    return nullptr;
}

// Linux XP2 RVA 0x290b8f0
::Database::IDatabaseConnection1 * Globals::GetGameplayDatabase() {
    return GetContext()->GetGameplayDatabase();
}

// Linux XP2 RVA 0x290b900
const GameCore::Definition::Repository * Globals::GetDefinitions() {
    return GetContext()->GetDefinitions();
}

// Linux XP2 RVA 0x290b910
const GameCore::Tag::Repository * Globals::GetTags() {
    return GetContext()->GetTags();
}

// Linux XP2 RVA 0x290b9d0
const GameCore::Map::Player::Visibility::Manager & Globals::GetPlayerVisibility() {
    return GetMap()->GetPlayerVisibility();
}

// Linux XP2 RVA 0x290b9e0
GameCore::Map::Player::Visibility::Manager & Globals::EditPlayerVisibility() {
    return EditMap()->GetPlayerVisibility();
}

} // namespace GameCore::Context

// XP2 .bss 0x3c051a0
GameCore::Context::Instance* GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
GameCore::Game::Instance* GameCore::Context::Globals::ms_pkCurrentGame = nullptr;

// Linux XP2 RVA 0x290b8a0
const GameCore::Map::Instance* GameCore::Context::Globals::GetMap() {
#ifdef _WIN32
    if (GetGame()) return &GetGame()->GetMap();
    return nullptr;
#else
    return &GetGame()->GetMap();
#endif
}

namespace GameCore::Context {

// Linux XP2 RVA 0x290b930
GameCore::Player::Instance& Globals::GetPlayer(PlayerTypes ePlayer) {
    return ms_pkCurrentGame->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x290b950
GameCore::Player::Instance& Globals::EditPlayer(PlayerTypes ePlayer) {
    return ms_pkCurrentGame->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x290b9b0
const GameCore::Map::Player::Visibility::Instance& Globals::GetPlayerVisibility(PlayerTypes ePlayer) {
    return GetMap()->GetPlayerVisibility(ePlayer);
}

// Linux XP2 RVA 0x290b8b0
GameCore::Map::Instance * Globals::EditMap() {
#ifdef _WIN32
    if (EditGame()) return &EditGame()->EditMap();
    return nullptr;
#else
    return &EditGame()->EditMap();
#endif
}

// Linux XP2 RVA 0x290ba20
GameCore::PlayerTypes Globals::GetLocalPlayer() {
#ifdef _WIN32
    if (ms_pkCurrentGame) return ms_pkCurrentGame->GetLocalPlayer();
    return PlayerTypes::NO_PLAYER;
#else
    return ms_pkCurrentGame->GetLocalPlayer();
#endif
}

// Linux XP2 RVA 0x290ba30
GameCore::PlayerTypes Globals::GetLocalObserver() {
#ifdef _WIN32
    if (ms_pkCurrentGame) return ms_pkCurrentGame->GetLocalObserver();
    return PlayerTypes::NO_PLAYER;
#else
    return ms_pkCurrentGame->GetLocalObserver();
#endif
}

// Linux XP2 RVA 0x290b9f0
const GameCore::Map::Player::Visibility::Instance& Globals::GetLocalPlayerVisibility() {
    auto player = GetLocalPlayer();
    if (player == PlayerTypes::NO_PLAYER) player = GetLocalObserver();
    return GetMap()->GetPlayerVisibility(player);
}

// Linux XP2 RVA 0x290ba40
const GameCore::Map::Player::Visibility::Instance& Globals::GetLocalObserverVisibility() {
    return GetMap()->GetPlayerVisibility(GetLocalObserver());
}

// Linux XP2 RVA 0x290ba60
bool Globals::ObserverCanSeePlayer(PlayerTypes ePlayer) {
    return GetLocalObserver() == ePlayer || GetLocalObserver() == PlayerTypes::OBSERVER_ID;
}

// Linux XP2 RVA 0x290ba80
void Globals::SetEngineUtility(GameCore::Interfaces::IEngineUtility1 * pkInterface) {
    if (ms_pkEngineUtility) {
        GameCore::Interfaces::ICvUnknown::operator delete(ms_pkEngineUtility);
    }

    ms_pkEngineUtility = pkInterface
        ? static_cast<GameCore::Interfaces::IEngineUtility1 *>(
              pkInterface->QueryInterface(GameCore::Interfaces::IEngineUtility1::GetInterfaceId()))
        : nullptr;
    if (ms_pkEngineUtility) {
        if (ms_pkEngineUtility) {
            ms_pkScriptSystem = ms_pkEngineUtility->GetScriptSystem();
            ms_pkLoggingManager = ms_pkEngineUtility->GetLoggingManager();
        } else {
            ms_pkScriptSystem = ms_pkEngineUtility->GetScriptSystem();
            ms_pkLoggingManager = nullptr;
        }
    } else {
        ms_pkScriptSystem = nullptr;
        ms_pkLoggingManager = nullptr;
    }

    if (ms_pkEngineUtility) GameCore::Events::Register();
}

// Linux XP2 RVA 0x290bb30
bool Globals::IsUnserializing() {
    bool isUnserializing = WorldBuilder::Manager::GetInstance().IsUnserializing();
    if (GetContext()) isUnserializing |= GetContext()->IsLoading();
    return isUnserializing;
}

// Linux XP2 RVA 0x290bb60
bool Globals::IsGenerating() {
    const bool generating = WorldBuilder::Manager::GetInstance().IsGenerating();
    return Game::Initializer::IsGenerating() | generating;
}

// Linux XP2 RVA 0x290bb80
bool Globals::IsShuttingDown() {
    const auto* game = GetGame();
    if (game) return game->IsUninitializing();
    return true;
}

const Game::GlobalParameters* Globals::ms_pkParameters = nullptr;
Configuration::Game::Instance* Globals::ms_pkConfiguration = nullptr;
Interfaces::IScriptSystem1* Globals::ms_pkScriptSystem = nullptr;
Interfaces::ILoggingManager1* Globals::ms_pkLoggingManager = nullptr;

Interfaces::IEngineUtility1* Globals::ms_pkEngineUtility = nullptr;

// Linux XP2 RVA 0x290b8e0
::Database::IDatabaseConnection1 * Globals::GetConfigurationDatabase() {
    return GetContext()->GetConfigurationDatabase();
}

// Linux XP2 RVA 0x290b990
bool Globals::IsPlayerAlive(PlayerTypes ePlayer) {
    return ms_pkCurrentGame->GetPlayer(ePlayer).IsAlive();
}

} // namespace GameCore::Context
