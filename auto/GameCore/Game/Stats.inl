#pragma once
#include "GameCore/Game/Stats.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "c6elems.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
inline int GameCore::Game::Stats::GetNumUnitsKilled() const { return m_NumUnitsKilled.get(); }
namespace GameCore::Game {
inline void Stats::IncrementNumUnitsConstructed(UnitTypes unit) {
    const auto count = Definitions::GetUnitDefinitions().GetCount();
    const auto index = static_cast<uint>(unit);
    if (count > index) ++m_aiNumUnitsConstructed.edit()[index];
}
}
namespace GameCore::Game {
inline void Stats::OnCombatOccuredBeforeSignal(const Combat::Results& result) {
    if ((result.GetUnit(Combat::MEMBER_ATTACKER) && result.GetUnit(Combat::MEMBER_ATTACKER)->IsDelayedDeath()) ||
        (result.GetUnit(Combat::MEMBER_DEFENDER) && result.GetUnit(Combat::MEMBER_DEFENDER)->IsDelayedDeath())) {
        int& killed = m_NumUnitsKilled.edit();
        killed = static_cast<int>(killed + 1u);
    }
}
}
namespace GameCore::Game {
inline int Stats::GetNumBuildingsBuilt(GameCore::BuildingTypes building) const {
    return m_wondersBuilt.get()[static_cast<int>(building)];
}
}
namespace GameCore::Game {
inline int Stats::GetNumUnitsConstructed(GameCore::UnitTypes eUnit) const {
    return m_aiNumUnitsConstructed.get()[static_cast<uint>(eUnit)];
}
}
inline void GameCore::Game::Stats::DoTurn() {
}
namespace GameCore::Game {
inline GameCore::Game::Instance & Stats::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}
}
inline int GameCore::Game::Stats::GetTotalAlliancesFormed() const { return m_TotalAlliancesFormed.get(); }
inline int GameCore::Game::Stats::GetTotalEmergencyAlliances() const { return m_TotalEmergencyAlliancesFormed.get(); }
inline int GameCore::Game::Stats::GetTotalFreeCities() const { return m_TotalFreeCities.get(); }
inline int GameCore::Game::Stats::GetSmallestEmergencyAllianceSize() const { return m_SmallestEmergencyAllianceSize.get(); }
inline int GameCore::Game::Stats::GetLargestEmergencyAllianceSize() const { return m_LargestEmergencyAllianceSize.get(); }
inline float GameCore::Game::Stats::GetAverageEmergencyAllianceSize() const {
    return m_AverageEmergencyAllianceSize.get();
}
namespace GameCore::Game {
inline void Stats::UnitConstructed(const Unit::Instance* unit) {
    if (unit) IncrementNumUnitsConstructed(unit->GetType());
}
}
