#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedDesert::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedDesert::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedDesert::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedDesert::GetTypeHash() const {
    return m_NamedDesertTypeHash;
}
namespace GameCore::Definition {
inline void NamedDesert::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedDesert::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
        m_NamedDesertTypeHash = GameCore::Utilities::MakeHash(namedDesertType);
    } else {
        m_NamedDesertType.Empty();
        m_NamedDesertTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedDesert::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedDesert::GetTypeName() const {
    return m_NamedDesertType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedDesert::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedDesert::SetDesertCivilizations(CivilizationReferenceCollection && desertCivilizations) {
    m_DesertCivilizations = std::move(desertCivilizations);
}
}
