#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentTerrain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2200660
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200680
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x223c6e0
    Improvement_ValidAdjacentTerrain();
    // XP2 declaration 0x223c740
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d820
    // XP2 declaration 0x227d850
    virtual ~Improvement_ValidAdjacentTerrain();
    // XP2 declaration 0x2297bf0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298d00
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298d30
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x22dfcf0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb40
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ImprovementType;  // 0x18
    String::Basic m_TerrainType;  // 0x20
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x28
    const GameCore::Definition::Terrain * m_TerrainReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
