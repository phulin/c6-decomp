#pragma once
#include "GameCore/Definition/Flavor.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Flavor::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Flavor::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Flavor::GetTypeHash() const {
    return m_FlavorTypeHash;
}
namespace GameCore::Definition {
inline void Flavor::SetFlavorType(const char * flavorType) {
    if (flavorType) {
        m_FlavorType = flavorType;
        m_FlavorTypeHash = GameCore::Utilities::MakeHash(flavorType);
    } else {
        m_FlavorType.Empty();
        m_FlavorTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Flavor::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Flavor::~Flavor() = default;
}
