#include "String/BasicT.inl"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Government.hpp"

// Linux XP2 RVA 0x226fd40
void GameCore::Definition::StartingGovernment::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226fd50
void GameCore::Definition::StartingGovernment::SetIsChange(bool change) {
    this->m_Change = change;
}

// Linux XP2 RVA 0x2291e70
int32 GameCore::Definition::StartingGovernment::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2308230
void GameCore::Definition::StartingGovernment::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b2c4b0
bool GameCore::Definition::StartingGovernment::IsChange() const {
    return m_Change;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218aa0
void StartingGovernment::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x2218ac0
void StartingGovernment::SetGovernment(const char * government) {
    if (government) {
        m_Government = government;
    } else {
        m_Government.Empty();
    }
}

// Linux XP2 RVA 0x231e6e0
void StartingGovernment::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x23212f0
void StartingGovernment::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x2321320
void StartingGovernment::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) { m_GovernmentReference = governmentReference; }

// Linux XP2 RVA 0x2b2c4a0
const GameCore::Definition::Government * StartingGovernment::GetGovernmentReference() const { return m_GovernmentReference; }

// Linux XP2 RVA 0x226fce0
StartingGovernment::StartingGovernment() = default;

// Linux XP2 RVA 0x2280780
// Linux XP2 RVA 0x22807b0
StartingGovernment::~StartingGovernment() = default;

} // namespace GameCore::Definition
