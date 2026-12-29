#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline bool GameCore::Definition::Feature_XP2::IsValidWonderPlacement() const {
    return m_ValidWonderPlacement;
}
inline bool GameCore::Definition::Feature_XP2::IsValidDistrictPlacement() const {
    return m_ValidDistrictPlacement;
}
inline uint32 GameCore::Definition::Feature_XP2::GetTypeHash() const {
    return m_FeatureTypeHash;
}
inline void GameCore::Definition::Feature_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_XP2::SetIsEruptable(bool eruptable) {
    this->m_Eruptable = eruptable;
}
inline void GameCore::Definition::Feature_XP2::SetIsValidDistrictPlacement(bool validDistrictPlacement) {
    this->m_ValidDistrictPlacement = validDistrictPlacement;
}
inline void GameCore::Definition::Feature_XP2::SetIsValidForReplacement(bool validForReplacement) {
    this->m_ValidForReplacement = validForReplacement;
}
inline void GameCore::Definition::Feature_XP2::SetIsValidWonderPlacement(bool validWonderPlacement) {
    this->m_ValidWonderPlacement = validWonderPlacement;
}
inline void GameCore::Definition::Feature_XP2::SetIsVolcano(bool volcano) {
    this->m_Volcano = volcano;
}
inline void GameCore::Definition::Feature_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Feature_XP2::IsVolcano() const {
    return m_Volcano;
}
namespace GameCore::Definition {
inline void Feature_XP2::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Feature_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
