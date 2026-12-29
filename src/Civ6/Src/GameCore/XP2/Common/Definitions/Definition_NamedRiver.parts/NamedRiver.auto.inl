#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedRiver::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedRiver::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedRiver::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedRiver::GetTypeHash() const {
    return m_NamedRiverTypeHash;
}

namespace GameCore::Definition {
inline void NamedRiver::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedRiver::GetTypeName() const {
    return m_NamedRiverType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedRiver::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline void NamedRiver::SetRiverCivilizations(CivilizationReferenceCollection && riverCivilizations) {
    m_RiverCivilizations = std::move(riverCivilizations);
}
}
