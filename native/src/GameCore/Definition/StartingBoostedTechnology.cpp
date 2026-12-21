#include "String/BasicT.inl"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"

// Linux XP2 RVA 0x226f3b0
void GameCore::Definition::StartingBoostedTechnology::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22921f0
int32 GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2307930
void GameCore::Definition::StartingBoostedTechnology::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218640
void StartingBoostedTechnology::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x2218660
void StartingBoostedTechnology::SetTechnology(const char * technology) {
    if (technology) {
        m_Technology = technology;
    } else {
        m_Technology.Empty();
    }
}

// Linux XP2 RVA 0x231e650
void StartingBoostedTechnology::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2321170
void StartingBoostedTechnology::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x23211a0
void StartingBoostedTechnology::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }

// Linux XP2 RVA 0x2b2c580
const GameCore::Definition::Technology * StartingBoostedTechnology::GetTechnologyReference() const { return m_TechnologyReference; }

// Linux XP2 RVA 0x226f350
StartingBoostedTechnology::StartingBoostedTechnology() = default;

// Linux XP2 RVA 0x2280680
// Linux XP2 RVA 0x22806b0
StartingBoostedTechnology::~StartingBoostedTechnology() = default;

} // namespace GameCore::Definition
