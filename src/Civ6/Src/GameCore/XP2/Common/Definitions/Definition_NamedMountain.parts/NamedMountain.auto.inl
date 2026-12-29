#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedMountain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedMountain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedMountain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedMountain::GetTypeHash() const {
    return m_NamedMountainTypeHash;
}
namespace GameCore::Definition {
inline void NamedMountain::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedMountain::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
        m_NamedMountainTypeHash = GameCore::Utilities::MakeHash(namedMountainType);
    } else {
        m_NamedMountainType.Empty();
        m_NamedMountainTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedMountain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedMountain::GetTypeName() const {
    return m_NamedMountainType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedMountain::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedMountain::SetMountainCivilizations(CivilizationReferenceCollection && mountainCivilizations) {
    m_MountainCivilizations = std::move(mountainCivilizations);
}
}
