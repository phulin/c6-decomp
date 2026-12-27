#pragma once
#include "GameCore/Definition/TerrainClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::TerrainClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TerrainClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::TerrainClass::GetTypeHash() const {
    return m_TerrainClassTypeHash;
}
inline int32 GameCore::Definition::TerrainClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::TerrainClass::GetTerrainClassTypeHash() const {
    return m_TerrainClassTypeHash;
}
namespace GameCore::Definition {
inline void TerrainClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * TerrainClass::GetTypeName() const { return m_TerrainClassType.c_str(); }
}
namespace GameCore::Definition {
inline const char * TerrainClass::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline TerrainClass::~TerrainClass() = default;
}
namespace GameCore::Definition {
inline void TerrainClass::SetTerrains(TerrainReferenceCollection && terrains) {
    m_Terrains = std::move(terrains);
}
}
