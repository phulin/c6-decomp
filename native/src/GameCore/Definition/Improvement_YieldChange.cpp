#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x21d5da0
int32 GameCore::Definition::Improvement_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

// Linux XP2 RVA 0x223d690
void GameCore::Definition::Improvement_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223d6a0
void GameCore::Definition::Improvement_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x22986d0
int32 GameCore::Definition::Improvement_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e1420
void GameCore::Definition::Improvement_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5db0
const GameCore::Definition::Yield * Improvement_YieldChange::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2201050
void Improvement_YieldChange::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2201070
void Improvement_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2299000
void Improvement_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x2299030
void Improvement_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231cbf0
void Improvement_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223d630
Improvement_YieldChange::Improvement_YieldChange() = default;

// Linux XP2 RVA 0x227da20
// Linux XP2 RVA 0x227da50
Improvement_YieldChange::~Improvement_YieldChange() = default;

} // namespace GameCore::Definition
