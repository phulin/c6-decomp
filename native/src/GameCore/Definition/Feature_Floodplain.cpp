#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2234b30
void GameCore::Definition::Feature_Floodplain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22cb710
void GameCore::Definition::Feature_Floodplain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22cbc40
uint32 GameCore::Definition::Feature_Floodplain::GetTypeHash() const {
    return m_FeatureTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9350
void Feature_Floodplain::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bf60
void Feature_Floodplain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bf90
const char * Feature_Floodplain::GetTypeName() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x2234af0
Feature_Floodplain::Feature_Floodplain() = default;

// Linux XP2 RVA 0x227bf00
// Linux XP2 RVA 0x227bf30
Feature_Floodplain::~Feature_Floodplain() = default;

} // namespace GameCore::Definition
