#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void TerrainClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
        m_NameHash = GameCore::Utilities::MakeHash(name);
    } else {
        m_Name.Empty();
        m_NameHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TerrainClass::SetTerrainClassType(const char * terrainClassType) {
    if (terrainClassType) {
        m_TerrainClassType = terrainClassType;
        m_TerrainClassTypeHash = GameCore::Utilities::MakeHash(terrainClassType);
    } else {
        m_TerrainClassType.Empty();
        m_TerrainClassTypeHash = 0;
    }
}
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
}
namespace GameCore::Definition {
inline void TerrainClass::SetTerrains(TerrainReferenceCollection && terrains) {
    m_Terrains = std::move(terrains);
}
}
