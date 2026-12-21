#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x21d67c0
int32 GameCore::Definition::Feature_Remove::GetYield() const {
    return m_Yield;
}

// Linux XP2 RVA 0x2234ba0
void GameCore::Definition::Feature_Remove::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2234bb0
void GameCore::Definition::Feature_Remove::SetYield(int32 yield) {
    this->m_Yield = yield;
}

// Linux XP2 RVA 0x2292e60
int32 GameCore::Definition::Feature_Remove::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22cbf20
void GameCore::Definition::Feature_Remove::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d67b0
const GameCore::Definition::Yield * Feature_Remove::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x21f9430
void Feature_Remove::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x21f9450
void Feature_Remove::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x22939c0
void Feature_Remove::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }

// Linux XP2 RVA 0x22939f0
void Feature_Remove::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231bfa0
void Feature_Remove::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2234b40
Feature_Remove::Feature_Remove() = default;

// Linux XP2 RVA 0x227bf50
// Linux XP2 RVA 0x227bf80
Feature_Remove::~Feature_Remove() = default;

} // namespace GameCore::Definition
