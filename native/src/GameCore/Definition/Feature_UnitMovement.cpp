#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2234e00
void GameCore::Definition::Feature_UnitMovement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2234e10
void GameCore::Definition::Feature_UnitMovement::SetIsAllowDestination(bool allowDestination) {
    this->m_AllowDestination = allowDestination;
}

// Linux XP2 RVA 0x2234e20
void GameCore::Definition::Feature_UnitMovement::SetIsAllowPassthrough(bool allowPassthrough) {
    this->m_AllowPassthrough = allowPassthrough;
}

// Linux XP2 RVA 0x22932a0
int32 GameCore::Definition::Feature_UnitMovement::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22cc240
void GameCore::Definition::Feature_UnitMovement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22cc770
uint32 GameCore::Definition::Feature_UnitMovement::GetTypeHash() const {
    return m_FeatureTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9570
void Feature_UnitMovement::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bfd0
void Feature_UnitMovement::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c000
const char * Feature_UnitMovement::GetTypeName() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x2234dc0
Feature_UnitMovement::Feature_UnitMovement() = default;

// Linux XP2 RVA 0x227bfa0
// Linux XP2 RVA 0x227bfd0
Feature_UnitMovement::~Feature_UnitMovement() = default;

// Linux XP2 RVA 0x294ada0
bool Feature_UnitMovement::IsAllowDestination() const {
    return m_AllowDestination;
}

// Linux XP2 RVA 0x294ad90
bool Feature_UnitMovement::IsAllowPassthrough() const {
    return m_AllowPassthrough;
}

} // namespace GameCore::Definition
