#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class TerrainClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NameHash;
    uint32 m_TerrainClassTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_TerrainClassType;
    GameCore::Definition::TerrainReferenceCollection m_Terrains;
public:
    // XP2 declaration 0x2272630
    TerrainClass() = default;
    // XP2 declaration 0x2280e20
    // XP2 declaration 0x2280e60
    TerrainClass(const GameCore::Definition::TerrainClass &);
    TerrainClass(GameCore::Definition::TerrainClass &&);
    GameCore::Definition::TerrainClass & operator=(const GameCore::Definition::TerrainClass &);
    GameCore::Definition::TerrainClass & operator=(GameCore::Definition::TerrainClass &&);
    // XP2 declaration 0x2322c90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22726a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295bb20
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230bfc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230c4f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ea30
    const char * GetTypeName() const;
    // XP2 declaration 0x295bc90
    const char * GetName() const;
    uint32 GetNameHash() const;
    // XP2 declaration 0x2219e90
    void SetName(const char * name);
    const char * GetTerrainClassType() const;
    // XP2 declaration 0x24272a0
    uint32 GetTerrainClassTypeHash() const;
    // XP2 declaration 0x2219ed0
    void SetTerrainClassType(const char * terrainClassType);
    const GameCore::Definition::TerrainReferenceCollection & GetTerrains() const;
    // XP2 declaration 0x23232b0
    void SetTerrains(GameCore::Definition::TerrainReferenceCollection && terrains);
    // XP2 declaration 0x231ea00
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TerrainClass; }

namespace GameCore::Definition {

class TerrainClassCollectionBuilder {
public:
    // XP2 declaration 0x2219f10
    static GameCore::Definition::TerrainClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219fc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219fd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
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
inline void TerrainClass::SetTerrains(TerrainReferenceCollection && terrains) {
    m_Terrains = std::move(terrains);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x295bb20
inline uint32 TerrainClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2211dd0
void ResolveReferences_TerrainClassTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainClassCollection & terrainClass, const GameCore::Definition::TerrainCollection & terrainDefinitions);

} // namespace GameCore::Definition
