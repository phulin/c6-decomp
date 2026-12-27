#pragma once
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline UnitPromotionClass::~UnitPromotionClass() = default;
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
