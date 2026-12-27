#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/TerrainReferenceCollection.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~TerrainClass();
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
