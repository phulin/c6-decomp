#pragma once
#include "GameCore/Definition/NamedSea.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedSea::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedSea::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedSea::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedSea::GetTypeHash() const {
    return m_NamedSeaTypeHash;
}
namespace GameCore::Definition {
inline void NamedSea::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedSea::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
        m_NamedSeaTypeHash = GameCore::Utilities::MakeHash(namedSeaType);
    } else {
        m_NamedSeaType.Empty();
        m_NamedSeaTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedSea::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedSea::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline NamedSea::~NamedSea() = default;
}
namespace GameCore::Definition {
inline void NamedSea::SetSeaCivilizations(CivilizationReferenceCollection && seaCivilizations) {
    m_SeaCivilizations = std::move(seaCivilizations);
}
}
