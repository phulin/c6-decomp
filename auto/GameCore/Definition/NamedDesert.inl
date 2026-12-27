#pragma once
#include "GameCore/Definition/NamedDesert.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
inline NamedDesert::~NamedDesert() = default;
}
namespace GameCore::Definition {
inline void NamedDesert::SetDesertCivilizations(CivilizationReferenceCollection && desertCivilizations) {
    m_DesertCivilizations = std::move(desertCivilizations);
}
}
