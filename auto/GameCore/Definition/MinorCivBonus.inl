#pragma once
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::MinorCivBonus::GetTypeHash() const {
    return m_MinorCivBonusTypeHash;
}
inline uint32 GameCore::Definition::MinorCivBonus::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::MinorCivBonus::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MinorCivBonus::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MinorCivBonus::GetMinorCivBonusTypeHash() const {
    return m_MinorCivBonusTypeHash;
}
namespace GameCore::Definition {
inline void MinorCivBonus::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) {
        m_MinorCivBonusType = minorCivBonusType;
        m_MinorCivBonusTypeHash = GameCore::Utilities::MakeHash(minorCivBonusType);
    } else {
        m_MinorCivBonusType.Empty();
        m_MinorCivBonusTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MinorCivBonus::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MinorCivBonus::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * MinorCivBonus::GetTypeName() const { return m_MinorCivBonusType.c_str(); }
}
namespace GameCore::Definition {
inline const char * MinorCivBonus::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * MinorCivBonus::GetMinorCivBonusType() const { return m_MinorCivBonusType.c_str(); }
}
namespace GameCore::Definition {
inline MinorCivBonus::~MinorCivBonus() = default;
}
