#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartBiasTerrain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2217f80
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2217fc0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x226eb70
    StartBiasTerrain();
    // XP2 declaration 0x226ebd0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226ebe0
    void SetTier(int32_t tier);
    // XP2 declaration 0x2280540
    // XP2 declaration 0x2280570
    virtual ~StartBiasTerrain();
    // XP2 declaration 0x228aca0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23062d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e510
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2321080
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // XP2 declaration 0x23210b0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivilizationTypeHash;  // 0x18
    int32_t m_Tier;  // 0x1c
    String::Basic m_CivilizationType;  // 0x20
    String::Basic m_TerrainType;  // 0x28
    const GameCore::Definition::Civilization * m_CivilizationReference;  // 0x30
    const GameCore::Definition::Terrain * m_TerrainReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
