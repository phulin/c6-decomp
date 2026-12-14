#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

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
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CivilizationTypeHash;  // 0x18
    std::int32_t m_Tier;  // 0x1c
    std::string m_CivilizationType;  // 0x20
    std::string m_TerrainType;  // 0x28
    const Civilization* m_CivilizationReference;  // 0x30
    const Terrain* m_TerrainReference;  // 0x38
};

} // namespace GameCore::Definition
