#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d5550
bool GameCore::Definition::Feature_XP2::IsValidWonderPlacement() const {
    return m_ValidWonderPlacement;
}

// Linux XP2 RVA 0x21d5aa0
bool GameCore::Definition::Feature_XP2::IsValidDistrictPlacement() const {
    return m_ValidDistrictPlacement;
}

// Linux XP2 RVA 0x21d6c60
uint32 GameCore::Definition::Feature_XP2::GetTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x2234e70
void GameCore::Definition::Feature_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2234e80
void GameCore::Definition::Feature_XP2::SetIsEruptable(bool eruptable) {
    this->m_Eruptable = eruptable;
}

// Linux XP2 RVA 0x2234e90
void GameCore::Definition::Feature_XP2::SetIsValidDistrictPlacement(bool validDistrictPlacement) {
    this->m_ValidDistrictPlacement = validDistrictPlacement;
}

// Linux XP2 RVA 0x2234ea0
void GameCore::Definition::Feature_XP2::SetIsValidForReplacement(bool validForReplacement) {
    this->m_ValidForReplacement = validForReplacement;
}

// Linux XP2 RVA 0x2234eb0
void GameCore::Definition::Feature_XP2::SetIsValidWonderPlacement(bool validWonderPlacement) {
    this->m_ValidWonderPlacement = validWonderPlacement;
}

// Linux XP2 RVA 0x2234ec0
void GameCore::Definition::Feature_XP2::SetIsVolcano(bool volcano) {
    this->m_Volcano = volcano;
}

// Linux XP2 RVA 0x22cca70
void GameCore::Definition::Feature_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2974e10
bool GameCore::Definition::Feature_XP2::IsValidForReplacement() const {
    return m_ValidForReplacement;
}

// Linux XP2 RVA 0x2dd94b0
bool GameCore::Definition::Feature_XP2::IsEruptable() const {
    return m_Eruptable;
}

// Linux XP2 RVA 0x2dd9880
bool GameCore::Definition::Feature_XP2::IsVolcano() const {
    return m_Volcano;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9690
void Feature_XP2::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c030
void Feature_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c060
const char * Feature_XP2::GetTypeName() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x2234e30
Feature_XP2::Feature_XP2() = default;

// Linux XP2 RVA 0x227bff0
// Linux XP2 RVA 0x227c020
Feature_XP2::~Feature_XP2() = default;

} // namespace GameCore::Definition
