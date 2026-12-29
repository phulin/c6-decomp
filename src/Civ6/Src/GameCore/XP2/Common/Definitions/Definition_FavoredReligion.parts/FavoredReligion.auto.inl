#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_FavoredReligion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::FavoredReligion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::FavoredReligion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void FavoredReligion::SetReligionType(const char * religionType) {
    if (religionType) {
        m_ReligionType = religionType;
    } else {
        m_ReligionType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void FavoredReligion::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
