#include "String/BasicT.inl"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"

// Linux XP2 RVA 0x22297c0
void GameCore::Definition::CivicRandomCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22297d0
void GameCore::Definition::CivicRandomCost::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x22896a0
int32 GameCore::Definition::CivicRandomCost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b71e0
void GameCore::Definition::CivicRandomCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x297ace0
int32 GameCore::Definition::CivicRandomCost::GetCost() const {
    return m_Cost;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef720
void CivicRandomCost::SetCivicType(const char * value) {
        m_CivicType = value ? value : "";
    }

// Linux XP2 RVA 0x22896c0
void CivicRandomCost::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }

// Linux XP2 RVA 0x231b320
void CivicRandomCost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x297acc0
const GameCore::Definition::Civic * CivicRandomCost::GetCivicReference() const { return m_CivicReference; }

// Linux XP2 RVA 0x2229780
CivicRandomCost::CivicRandomCost() = default;

// Linux XP2 RVA 0x2279c80
// Linux XP2 RVA 0x2279cb0
CivicRandomCost::~CivicRandomCost() = default;

} // namespace GameCore::Definition
