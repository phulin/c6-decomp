#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x22349d0
void GameCore::Definition::Feature_AdjacentYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22349e0
void GameCore::Definition::Feature_AdjacentYield::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x2292ae0
int32 GameCore::Definition::Feature_AdjacentYield::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22cb3f0
void GameCore::Definition::Feature_AdjacentYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2bf6ad0
int32 GameCore::Definition::Feature_AdjacentYield::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9220
void Feature_AdjacentYield::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x21f9240
void Feature_AdjacentYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2293970
void Feature_AdjacentYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231bf30
void Feature_AdjacentYield::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2bf6ac0
const GameCore::Definition::Yield * Feature_AdjacentYield::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2234970
Feature_AdjacentYield::Feature_AdjacentYield() = default;

// Linux XP2 RVA 0x227beb0
// Linux XP2 RVA 0x227bee0
Feature_AdjacentYield::~Feature_AdjacentYield() = default;

} // namespace GameCore::Definition
