#include "String/BasicT.inl"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"

// Linux XP2 RVA 0x226f140
void GameCore::Definition::StartingBoostedCivic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2291740
int32 GameCore::Definition::StartingBoostedCivic::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2307630
void GameCore::Definition::StartingBoostedCivic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218540
void StartingBoostedCivic::SetCivic(const char * civic) {
    if (civic) {
        m_Civic = civic;
    } else {
        m_Civic.Empty();
    }
}

// Linux XP2 RVA 0x2218560
void StartingBoostedCivic::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x231e620
void StartingBoostedCivic::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2321110
void StartingBoostedCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }

// Linux XP2 RVA 0x2321140
void StartingBoostedCivic::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x2b2c540
const GameCore::Definition::Civic * StartingBoostedCivic::GetCivicReference() const { return m_CivicReference; }

// Linux XP2 RVA 0x226f0e0
StartingBoostedCivic::StartingBoostedCivic() = default;

// Linux XP2 RVA 0x2280630
// Linux XP2 RVA 0x2280660
StartingBoostedCivic::~StartingBoostedCivic() = default;

} // namespace GameCore::Definition
