#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DealItem::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DealItem::SetIsAllowDurationTrade(bool allowDurationTrade) {
    this->m_AllowDurationTrade = allowDurationTrade;
}
inline void GameCore::Definition::DealItem::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DealItem::GetTypeHash() const {
    return m_DealItemTypeHash;
}
inline bool GameCore::Definition::DealItem::IsAllowDurationTrade() const {
    return m_AllowDurationTrade;
}
namespace GameCore::Definition {
inline void DealItem::SetDealItemType(const char * dealItemType) {
    if (dealItemType) {
        m_DealItemType = dealItemType;
        m_DealItemTypeHash = GameCore::Utilities::MakeHash(dealItemType);
    } else {
        m_DealItemType.Empty();
        m_DealItemTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DealItem::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DealItem::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DealItem::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DealItem::GetTypeName() const {
    return m_DealItemType.c_str();
}
}
namespace GameCore::Definition {
inline const char * DealItem::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
