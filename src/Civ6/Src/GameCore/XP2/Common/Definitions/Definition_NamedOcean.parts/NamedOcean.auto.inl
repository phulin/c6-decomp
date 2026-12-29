#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedOcean::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedOcean::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedOcean::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedOcean::GetTypeHash() const {
    return m_NamedOceanTypeHash;
}
namespace GameCore::Definition {
inline void NamedOcean::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedOcean::SetNamedOceanType(const char * namedOceanType) {
    if (namedOceanType) {
        m_NamedOceanType = namedOceanType;
        m_NamedOceanTypeHash = GameCore::Utilities::MakeHash(namedOceanType);
    } else {
        m_NamedOceanType.Empty();
        m_NamedOceanTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedOcean::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedOcean::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedOcean::SetOceanCivilizations(CivilizationReferenceCollection && oceanCivilizations) {
    m_OceanCivilizations = std::move(oceanCivilizations);
}
}
