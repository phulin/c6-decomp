#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::AiBuildSpecialization::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::AiBuildSpecialization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AiBuildSpecialization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludeDefense(bool includeDefense) {
    this->m_IncludeDefense = includeDefense;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool includeMilitaryUnits) {
    this->m_IncludeMilitaryUnits = includeMilitaryUnits;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludePopulation(bool includePopulation) {
    this->m_IncludePopulation = includePopulation;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludeTradeUnits(bool includeTradeUnits) {
    this->m_IncludeTradeUnits = includeTradeUnits;
}
inline void GameCore::Definition::AiBuildSpecialization::SetPriorityOffset(int32 priorityOffset) {
    this->m_PriorityOffset = priorityOffset;
}
inline void GameCore::Definition::AiBuildSpecialization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AiBuildSpecialization::SetPrioritizationYield(const char * prioritizationYield) {
    if (prioritizationYield) {
        m_PrioritizationYield = prioritizationYield;
    } else {
        m_PrioritizationYield.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AiBuildSpecialization::SetSpecializationType(const char * specializationType) {
    if (specializationType) {
        m_SpecializationType = specializationType;
    } else {
        m_SpecializationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AiBuildSpecialization::SetPriorityReference(const GameCore::Definition::Yield * priorityReference) { m_PriorityReference = priorityReference; }
}
namespace GameCore::Definition {
inline void AiBuildSpecialization::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void AiBuildSpecialization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
