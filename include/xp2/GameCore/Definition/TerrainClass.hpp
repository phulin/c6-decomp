#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TerrainClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2219e90
    void SetName(const char * name);
    // XP2 declaration 0x2219ed0
    void SetTerrainClassType(const char * terrainClassType);
    // XP2 declaration 0x2272630
    TerrainClass();
    // XP2 declaration 0x22726a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280e20
    // XP2 declaration 0x2280e60
    virtual ~TerrainClass();
    // XP2 declaration 0x230bfc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ea00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2322c90
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23232b0
    void SetTerrains(GameCore::Definition::TerrainReferenceCollection && terrains);
    // XP2 declaration 0x295bc90
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NameHash;  // 0x18
    uint32_t m_TerrainClassTypeHash;  // 0x1c
    String::Basic m_Name;  // 0x20
    String::Basic m_TerrainClassType;  // 0x28
    GameCore::Definition::TerrainReferenceCollection m_Terrains;  // 0x30
};

} // namespace xp2::GameCore::Definition
