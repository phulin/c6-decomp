#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x210ad50
uint32 GameCore::Definition::AiBuildSpecialization::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x210ad60
int32 GameCore::Definition::AiBuildSpecialization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2221220
void GameCore::Definition::AiBuildSpecialization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2221230
void GameCore::Definition::AiBuildSpecialization::SetIsIncludeDefense(bool includeDefense) {
    this->m_IncludeDefense = includeDefense;
}

// Linux XP2 RVA 0x2221240
void GameCore::Definition::AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool includeMilitaryUnits) {
    this->m_IncludeMilitaryUnits = includeMilitaryUnits;
}

// Linux XP2 RVA 0x2221250
void GameCore::Definition::AiBuildSpecialization::SetIsIncludePopulation(bool includePopulation) {
    this->m_IncludePopulation = includePopulation;
}

// Linux XP2 RVA 0x2221260
void GameCore::Definition::AiBuildSpecialization::SetIsIncludeTradeUnits(bool includeTradeUnits) {
    this->m_IncludeTradeUnits = includeTradeUnits;
}

// Linux XP2 RVA 0x2221270
void GameCore::Definition::AiBuildSpecialization::SetPriorityOffset(int32 priorityOffset) {
    this->m_PriorityOffset = priorityOffset;
}

// Linux XP2 RVA 0x22a8450
void GameCore::Definition::AiBuildSpecialization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8510
void AiBuildSpecialization::SetBuildingYield(const char * buildingYield) {
    if (buildingYield) m_BuildingYield = buildingYield;
    else m_BuildingYield.Clear();
}

// Linux XP2 RVA 0x21e8570
void AiBuildSpecialization::SetPrioritizationYield(const char * prioritizationYield) {
    if (prioritizationYield) {
        m_PrioritizationYield = prioritizationYield;
    } else {
        m_PrioritizationYield.Empty();
    }
}

// Linux XP2 RVA 0x21e8590
void AiBuildSpecialization::SetSpecializationType(const char * specializationType) {
    if (specializationType) {
        m_SpecializationType = specializationType;
    } else {
        m_SpecializationType.Empty();
    }
}

// Linux XP2 RVA 0x2282e70
void AiBuildSpecialization::SetPriorityReference(const GameCore::Definition::Yield * priorityReference) { m_PriorityReference = priorityReference; }

// Linux XP2 RVA 0x2282ea0
void AiBuildSpecialization::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231aa50
void AiBuildSpecialization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22211a0
AiBuildSpecialization::AiBuildSpecialization() = default;

// Linux XP2 RVA 0x2278390
// Linux XP2 RVA 0x22783d0
AiBuildSpecialization::~AiBuildSpecialization() = default;

} // namespace GameCore::Definition
