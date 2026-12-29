#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::UnitPromotion::GetLevel() const {
    return m_Level;
}
inline void GameCore::Definition::UnitPromotion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitPromotion::SetColumn(int32 column) {
    this->m_Column = column;
}
inline void GameCore::Definition::UnitPromotion::SetLevel(int32 level) {
    this->m_Level = level;
}
inline void GameCore::Definition::UnitPromotion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitPromotion::GetTypeHash() const {
    return m_UnitPromotionTypeHash;
}
inline int32 GameCore::Definition::UnitPromotion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetUnitPromotionType() const { return m_UnitPromotionType.c_str(); }
}
namespace GameCore::Definition {
inline void UnitPromotion::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitPromotion::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitPromotion::SetUnitPromotionType(const char * unitPromotionType) {
    if (unitPromotionType) {
        m_UnitPromotionType = unitPromotionType;
        m_UnitPromotionTypeHash = GameCore::Utilities::MakeHash(unitPromotionType);
    } else {
        m_UnitPromotionType.Empty();
        m_UnitPromotionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitPromotion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetTypeName() const { return m_UnitPromotionType.c_str(); }
}
namespace GameCore::Definition {
inline void UnitPromotion::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) { m_PromotionClassReference = promotionClassReference; }
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetPromotionClass() const { return m_PromotionClass.IsValid() ? m_PromotionClass.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void UnitPromotion::SetPrereqUnitPromotionCollection(UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    m_PrereqUnitPromotionCollection = std::move(prereqUnitPromotionCollection);
}
}
