#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::CoastalLowland::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CoastalLowland::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CoastalLowland::GetTypeHash() const {
    return m_CoastalLowlandTypeHash;
}
inline uint32 GameCore::Definition::CoastalLowland::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::CoastalLowland::GetFloodedEventHash() const {
    return m_FloodedEventHash;
}
inline uint32 GameCore::Definition::CoastalLowland::GetSubmergedEventHash() const {
    return m_SubmergedEventHash;
}

namespace GameCore::Definition {
inline void CoastalLowland::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * CoastalLowland::GetTypeName() const {
    return m_CoastalLowlandType.c_str();
}
}
namespace GameCore::Definition {
inline const char * CoastalLowland::GetName() const { return m_Name.c_str(); }
}
