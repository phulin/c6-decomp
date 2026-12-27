#pragma once
#include "GameCore/Definition/NamedLake.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedLake::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedLake::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedLake::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedLake::GetTypeHash() const {
    return m_NamedLakeTypeHash;
}
namespace GameCore::Definition {
inline void NamedLake::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedLake::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
        m_NamedLakeTypeHash = GameCore::Utilities::MakeHash(namedLakeType);
    } else {
        m_NamedLakeType.Empty();
        m_NamedLakeTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedLake::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedLake::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline NamedLake::~NamedLake() = default;
}
namespace GameCore::Definition {
inline void NamedLake::SetLakeCivilizations(CivilizationReferenceCollection && lakeCivilizations) {
    m_LakeCivilizations = std::move(lakeCivilizations);
}
}
