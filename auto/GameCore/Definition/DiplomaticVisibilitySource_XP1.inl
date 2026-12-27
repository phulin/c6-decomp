#pragma once
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::DiplomaticVisibilitySource_XP1::GetTypeHash() const {
    return m_VisibilitySourceTypeHash;
}
inline void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticVisibilitySource_XP1::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticVisibilitySource_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource_XP1::SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference) { m_TradePostTraitReference = tradePostTraitReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1() = default;
}
