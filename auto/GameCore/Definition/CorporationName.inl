#pragma once
#include "GameCore/Definition/CorporationName.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CorporationName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CorporationName::SetID(int32 iD) {
    this->m_ID = iD;
}
inline void GameCore::Definition::CorporationName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CorporationName::SetNameType(const char * nameType) {
    if (nameType) {
        m_NameType = nameType;
    } else {
        m_NameType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CorporationName::SetTextKey(const char * textKey) {
    if (textKey) {
        m_TextKey = textKey;
    } else {
        m_TextKey.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CorporationName::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline CorporationName::~CorporationName() = default;
}
