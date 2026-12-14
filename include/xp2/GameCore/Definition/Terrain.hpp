#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Terrain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2194cd0
    const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x2219be0
    void SetName(const char * name);
    // XP2 declaration 0x2271ee0
    Terrain();
    // XP2 declaration 0x2271f70
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2271f80
    void SetAntiquityPriority(int32_t antiquityPriority);
    // XP2 declaration 0x2271f90
    void SetAppeal(int32_t appeal);
    // XP2 declaration 0x2271fa0
    void SetDefenseModifier(int32_t defenseModifier);
    // XP2 declaration 0x2271fb0
    void SetIsHills(bool hills);
    // XP2 declaration 0x2271fc0
    void SetIsImpassable(bool impassable);
    // XP2 declaration 0x2271fd0
    void SetInfluenceCost(int32_t influenceCost);
    // XP2 declaration 0x2271ff0
    void SetMovementCost(int32_t movementCost);
    // XP2 declaration 0x2272000
    void SetIsShallowWater(bool shallowWater);
    // XP2 declaration 0x2272010
    void SetSightModifier(int32_t sightModifier);
    // XP2 declaration 0x2272020
    void SetSightThroughModifier(int32_t sightThroughModifier);
    // XP2 declaration 0x2272030
    void SetIsWater(bool water);
    // XP2 declaration 0x2280d00
    // XP2 declaration 0x2280d70
    virtual ~Terrain();
    // XP2 declaration 0x22821c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x230b4b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e980
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2322840
    void SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
    // XP2 declaration 0x2322b20
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
    // XP2 declaration 0x2322be0
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    // XP2 declaration 0x2322ed0
    void SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
    // XP2 declaration 0x23231f0
    void SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources);
    // XP2 declaration 0x295ba70
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TerrainTypeHash;  // 0x18
    int32_t m_AntiquityPriority;  // 0x1c
    int32_t m_Appeal;  // 0x20
    int32_t m_DefenseModifier;  // 0x24
    int32_t m_InfluenceCost;  // 0x28
    int32_t m_MovementCost;  // 0x2c
    int32_t m_SightModifier;  // 0x30
    int32_t m_SightThroughModifier;  // 0x34
    String::Basic m_Name;  // 0x38
    String::Basic m_TerrainType;  // 0x40
    bool m_Hills;  // 0x48
    bool m_Impassable;  // 0x48
    bool m_Mountain;  // 0x48
    bool m_ShallowWater;  // 0x48
    bool m_Water;  // 0x48
    GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection m_ImprovementAdjacentTerrainCollection;  // 0x50
    GameCore::Definition::Improvement_ValidTerrainReferenceCollection m_ImprovementCollection;  // 0x68
    GameCore::Definition::StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection;  // 0x80
    GameCore::Definition::TerrainClassReferenceCollection m_TerrainClasses;  // 0x98
    GameCore::Definition::ResourceReferenceCollection m_ValidResources;  // 0xb0
};

} // namespace xp2::GameCore::Definition
