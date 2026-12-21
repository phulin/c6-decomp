#include "String/BasicT.inl"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x20592f0
int32 GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

// Linux XP2 RVA 0x22396a0
void GameCore::Definition::GreatWork_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22396b0
void GameCore::Definition::GreatWork_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x22965a0
int32 GameCore::Definition::GreatWork_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22da3b0
void GameCore::Definition::GreatWork_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2059300
const GameCore::Definition::Yield * GreatWork_YieldChange::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x21fe280
void GreatWork_YieldChange::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
    } else {
        m_GreatWorkType.Empty();
    }
}

// Linux XP2 RVA 0x21fe2a0
void GreatWork_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2296a30
void GreatWork_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231c850
void GreatWork_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2239640
GreatWork_YieldChange::GreatWork_YieldChange() = default;

// Linux XP2 RVA 0x227d090
// Linux XP2 RVA 0x227d0c0
GreatWork_YieldChange::~GreatWork_YieldChange() = default;

} // namespace GameCore::Definition
