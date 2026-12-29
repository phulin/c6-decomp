#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CorporationName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
}
