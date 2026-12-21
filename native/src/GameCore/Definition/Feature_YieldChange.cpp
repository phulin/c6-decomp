#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d6750
int32 GameCore::Definition::Feature_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

// Linux XP2 RVA 0x2234f30
void GameCore::Definition::Feature_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2234f40
void GameCore::Definition::Feature_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x2293650
int32 GameCore::Definition::Feature_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22cd270
void GameCore::Definition::Feature_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2bf6a40
uint32 GameCore::Definition::Feature_YieldChange::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x2bf6a50
uint32 GameCore::Definition::Feature_YieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6760
const GameCore::Definition::Yield * Feature_YieldChange::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x21f9800
void Feature_YieldChange::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f9840
void Feature_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2293a40
void Feature_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231c070
void Feature_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2234ed0
Feature_YieldChange::Feature_YieldChange() = default;

// Linux XP2 RVA 0x227c040
// Linux XP2 RVA 0x227c070
Feature_YieldChange::~Feature_YieldChange() = default;

} // namespace GameCore::Definition
