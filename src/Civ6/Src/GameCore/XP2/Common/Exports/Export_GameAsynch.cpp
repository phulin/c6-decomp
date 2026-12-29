#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameAsynch.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86bd0
GameAsynch::GameAsynch(GameCore::Game::Instance * pkGame)
    : m_pkGame(pkGame), m_pkCacheGame(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86c10
GameAsynch::GameAsynch(const GameCore::Cache::Game::Instance * pkGame)
    : m_pkGame(nullptr), m_pkCacheGame(pkGame), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86cc0
void GameAsynch::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c86bb0
void GameAsynch::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c86bc0
void * GameAsynch::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c86c60
void * GameAsynch::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameAsynch1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameAsynch1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c86d60
int GameAsynch::GetCurrentPhase() const {
    if (m_pkGame) return m_pkGame->GetCurrentTurnPhase();
    return 0;
}

// Linux XP2 RVA 0x2c86cd0
GameCore::PlayerTypes GameAsynch::GetLocalPlayer() const {
    if (m_pkGame) return m_pkGame->GetLocalPlayer();
    return m_pkCacheGame->GetLocalPlayer();
}

// Linux XP2 RVA 0x2c86cf0
bool GameAsynch::IsAiProcessing() const {
    if (m_pkGame) return m_pkGame->IsAiProcessing();
    return false;
}

// Linux XP2 RVA 0x2c86d80
bool GameAsynch::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const {
    if (m_pkGame) return m_pkGame->IsAllowStrategicCommands(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2c86da0
bool GameAsynch::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const {
    if (m_pkGame) return m_pkGame->IsAllowTacticalCommands(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2c86d30
bool GameAsynch::NeedsTurnAdvance() const {
    return GameCore::Game::Processor::NeedsTurnAdvance();
}

// Linux XP2 RVA 0x2c86e30
uint32 GameAsynch::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const {
    if (m_pkGame) return m_pkGame->CountSeqHumanTurnsUntilPlayerTurn(playerID, onlyCountFinishedPlayers);
    return 0;
}

// Linux XP2 RVA 0x2c86e50
uint32 GameAsynch::GetBasePhaseTimeLimit() const {
    if (m_pkGame) return m_pkGame->GetBasePhaseTimeLimit();
    return 0;
}

// Linux XP2 RVA 0x2c86dc0
GameCore::PlayerTypes GameAsynch::GetFirstTurnActiveHuman() const {
    if (m_pkGame) return m_pkGame->GetPlayerManager().GetFirstTurnActiveHuman();
    return static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x2c86e10
uint32 GameAsynch::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const {
    if (m_pkGame) return m_pkGame->GetPhaseTimeLimitForPlayer(playerID, scaleOffTurn);
    return 0;
}

// Linux XP2 RVA 0x2c86d40
bool GameAsynch::IsHumanFirstActivated() const {
    if (m_pkGame) return m_pkGame->IsHumanFirstActivated();
    return false;
}

// Linux XP2 RVA 0x2c86d10
bool GameAsynch::IsTurnProcessing() const {
    if (m_pkGame) return m_pkGame->IsTurnProcessing();
    return false;
}

// Linux XP2 RVA 0x2c86df0
int GameAsynch::GetCurrentTurn() const {
    if (m_pkGame) return m_pkGame->GetCurrentGameTurn();
    return m_pkCacheGame->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2c86de0
GameCore::PlayerTypes GameAsynch::GetPlayerProcessingAutomation() const {
    return GameCore::Player::Processor::GetPlayerProcessingAutomation();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

GameAsynch::~GameAsynch() = default;

} // namespace GameCore::Exports
