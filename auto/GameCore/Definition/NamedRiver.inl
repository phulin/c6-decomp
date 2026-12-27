#pragma once
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiver.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline void NamedRiver::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedRiver::SetNamedRiverType(const char * namedRiverType) {
    if (namedRiverType) {
        m_NamedRiverType = namedRiverType;
        m_NamedRiverTypeHash = GameCore::Utilities::MakeHash(namedRiverType);
    } else {
        m_NamedRiverType.Empty();
        m_NamedRiverTypeHash = 0;
    }
}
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
inline NamedRiver::~NamedRiver() = default;
}
namespace GameCore::Definition {
inline void NamedRiver::SetRiverCivilizations(CivilizationReferenceCollection && riverCivilizations) {
    m_RiverCivilizations = std::move(riverCivilizations);
}
}
