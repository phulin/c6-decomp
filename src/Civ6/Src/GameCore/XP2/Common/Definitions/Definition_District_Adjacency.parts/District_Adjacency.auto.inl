#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::District_Adjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::District_Adjacency::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::District_Adjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void District_Adjacency::SetDistrictType(const char * type) {
    if (type) {
        m_DistrictType = type;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_Adjacency::SetYieldChangeId(const char * id) {
    if (id) {
        m_YieldChangeId = id;
    } else {
        m_YieldChangeId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * change) {
    m_YieldChangeReference = change;
}
}
namespace GameCore::Definition {
inline void District_Adjacency::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
