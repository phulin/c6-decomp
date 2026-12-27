#pragma once
#include "GameCore/Definition/Continent.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Continent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Continent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Continent::GetTypeHash() const {
    return m_ContinentTypeHash;
}
namespace GameCore::Definition {
inline void Continent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Continent::GetTypeName() const {
    return m_ContinentType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Continent::GetContinentType() const { return m_ContinentType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Continent::GetDescription() const { return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline Continent::~Continent() = default;
}
