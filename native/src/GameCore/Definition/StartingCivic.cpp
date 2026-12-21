#include "String/BasicT.inl"
#include "GameCore/Definition/StartingCivic.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"

// Linux XP2 RVA 0x226fad0
void GameCore::Definition::StartingCivic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22892e0
int32 GameCore::Definition::StartingCivic::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2307f30
void GameCore::Definition::StartingCivic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22189a0
void StartingCivic::SetCivic(const char * civic) {
    if (civic) {
        m_Civic = civic;
    } else {
        m_Civic.Empty();
    }
}

// Linux XP2 RVA 0x22189c0
void StartingCivic::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x231e6b0
void StartingCivic::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2321290
void StartingCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }

// Linux XP2 RVA 0x23212c0
void StartingCivic::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x2b2c4f0
const GameCore::Definition::Civic * StartingCivic::GetCivicReference() const { return m_CivicReference; }

// Linux XP2 RVA 0x226fa70
StartingCivic::StartingCivic() = default;

// Linux XP2 RVA 0x2280730
// Linux XP2 RVA 0x2280760
StartingCivic::~StartingCivic() = default;

} // namespace GameCore::Definition
