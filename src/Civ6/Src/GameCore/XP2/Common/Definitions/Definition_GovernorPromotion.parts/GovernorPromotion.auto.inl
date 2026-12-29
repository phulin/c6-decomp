#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::GovernorPromotion::GetTypeHash() const {
    return m_GovernorPromotionTypeHash;
}
inline int32 GameCore::Definition::GovernorPromotion::GetLevel() const {
    return m_Level;
}
inline void GameCore::Definition::GovernorPromotion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotion::SetIsBaseAbility(bool baseAbility) {
    this->m_BaseAbility = baseAbility;
}
inline void GameCore::Definition::GovernorPromotion::SetColumn(int32 column) {
    this->m_Column = column;
}
inline void GameCore::Definition::GovernorPromotion::SetLevel(int32 level) {
    this->m_Level = level;
}
inline int32 GameCore::Definition::GovernorPromotion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernorPromotion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::GovernorPromotion::IsBaseAbility() const {
    return m_BaseAbility;
}
inline uint32 GameCore::Definition::GovernorPromotion::GetGovernorPromotionTypeHash() const {
    return m_GovernorPromotionTypeHash;
}
namespace GameCore::Definition {
inline const char * GovernorPromotion::GetGovernorPromotionType() const {
    return m_GovernorPromotionType.c_str();
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
        m_GovernorPromotionTypeHash = GameCore::Utilities::MakeHash(governorPromotionType);
    } else {
        m_GovernorPromotionType.Empty();
        m_GovernorPromotionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotion::GetTypeName() const { return m_GovernorPromotionType.c_str(); }
}
namespace GameCore::Definition {
inline const char * GovernorPromotion::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const GovernorReferenceCollection & GovernorPromotion::GetGovernorCollection() const {
    return m_GovernorCollection;
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::SetGovernorCollection(GovernorReferenceCollection && governorCollection) {
    m_GovernorCollection = std::move(governorCollection);
}
}
namespace GameCore::Definition {
inline const GovernorPromotionReferenceCollection & GovernorPromotion::GetPrereqGovernorPromotions() const {
    return m_PrereqGovernorPromotions;
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::SetPrereqGovernorPromotions(GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    m_PrereqGovernorPromotions = std::move(prereqGovernorPromotions);
}
}
