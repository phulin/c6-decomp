#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
inline int GameCore::Game::Stats::GetNumUnitsKilled() const { return m_NumUnitsKilled.get(); }
namespace GameCore::Game {
inline void Stats::IncrementNumUnitsConstructed(UnitTypes unit) {
    const auto count = Definitions::GetUnitDefinitions().GetCount();
    const auto index = static_cast<uint>(unit);
    if (count > index) ++m_aiNumUnitsConstructed.edit()[index];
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
