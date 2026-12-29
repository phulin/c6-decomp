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
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerChoices1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerScores1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerThresholds1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameAsynch.inl"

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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
