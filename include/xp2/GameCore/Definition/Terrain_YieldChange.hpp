#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Terrain_YieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2219fe0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x221a020
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x22727e0
    Terrain_YieldChange();
    // XP2 declaration 0x2272840
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2272850
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2280e80
    // XP2 declaration 0x2280eb0
    virtual ~Terrain_YieldChange();
    // XP2 declaration 0x230bca0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e9d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23232d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23232f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TerrainTypeHash;  // 0x18
    uint32_t m_YieldTypeHash;  // 0x1c
    int32_t m_YieldChange;  // 0x20
    String::Basic m_TerrainType;  // 0x28
    String::Basic m_YieldType;  // 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
