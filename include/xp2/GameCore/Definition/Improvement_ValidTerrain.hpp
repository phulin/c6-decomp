#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidTerrain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2194d00
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2200c80
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200ca0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2200d00
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2200d60
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x223d100
    Improvement_ValidTerrain();
    // XP2 declaration 0x223d190
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d970
    // XP2 declaration 0x227d9b0
    virtual ~Improvement_ValidTerrain();
    // XP2 declaration 0x2298f00
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298f20
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298f50
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2298f80
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2298fb0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x22e08f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ImprovementType;  // 0x18
    String::Basic m_TerrainType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x38
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x48
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x50
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x58
    const GameCore::Definition::Terrain * m_TerrainReference;  // 0x60
};

} // namespace xp2::GameCore::Definition
