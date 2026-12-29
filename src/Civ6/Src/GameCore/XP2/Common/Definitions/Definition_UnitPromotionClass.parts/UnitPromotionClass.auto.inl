#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::UnitPromotionClass::GetTypeHash() const {
    return m_PromotionClassTypeHash;
}
inline int32 GameCore::Definition::UnitPromotionClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::UnitPromotionClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitPromotionClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitPromotionClass::GetPromotionClassTypeHash() const {
    return m_PromotionClassTypeHash;
}
namespace GameCore::Definition {
inline const char * UnitPromotionClass::GetTypeName() const { return m_PromotionClassType.c_str(); }
}
namespace GameCore::Definition {
inline void UnitPromotionClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitPromotionClass::SetPromotionClassType(const char * promotionClassType) {
    if (promotionClassType) {
        m_PromotionClassType = promotionClassType;
        m_PromotionClassTypeHash = GameCore::Utilities::MakeHash(promotionClassType);
    } else {
        m_PromotionClassType.Empty();
        m_PromotionClassTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitPromotionClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * UnitPromotionClass::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * UnitPromotionClass::GetPromotionClassType() const { return m_PromotionClassType.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void UnitPromotionClass::SetPromotionCollection(UnitPromotionReferenceCollection && promotionCollection) {
    m_PromotionCollection = std::move(promotionCollection);
}
}
namespace GameCore::Definition {
inline void UnitPromotionClass::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}
}
