#include "GameCore/Definition/Resource_Distribution.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x226c900
void GameCore::Definition::Resource_Distribution::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226c910
void GameCore::Definition::Resource_Distribution::SetAverage(int32 average) {
    this->m_Average = average;
}

// Linux XP2 RVA 0x226c920
void GameCore::Definition::Resource_Distribution::SetContinents(int32 continents) {
    this->m_Continents = continents;
}

// Linux XP2 RVA 0x226c930
void GameCore::Definition::Resource_Distribution::SetPercentAdjusted(int32 percentAdjusted) {
    this->m_PercentAdjusted = percentAdjusted;
}

// Linux XP2 RVA 0x226c940
void GameCore::Definition::Resource_Distribution::SetPlentiful(int32 plentiful) {
    this->m_Plentiful = plentiful;
}

// Linux XP2 RVA 0x226c950
void GameCore::Definition::Resource_Distribution::SetScarce(int32 scarce) {
    this->m_Scarce = scarce;
}

// Linux XP2 RVA 0x22fe4f0
void GameCore::Definition::Resource_Distribution::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231de90
void Resource_Distribution::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x226c8e0
Resource_Distribution::Resource_Distribution() = default;

// Linux XP2 RVA 0x227fe20
Resource_Distribution::~Resource_Distribution() = default;

} // namespace GameCore::Definition
