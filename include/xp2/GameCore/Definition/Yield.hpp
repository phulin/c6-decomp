#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Yield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x206f3a0
    float GetDefaultValue() const;
    // XP2 declaration 0x2110120
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x221f7d0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x221f7f0
    void SetName(const char * name);
    // XP2 declaration 0x221f810
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2277a70
    Yield();
    // XP2 declaration 0x2277b20
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277b30
    void SetDefaultValue(float defaultValue);
    // XP2 declaration 0x2277b40
    void SetOccupiedCityChange(float occupiedCityChange);
    // XP2 declaration 0x2281e60
    // XP2 declaration 0x2281ec0
    virtual ~Yield();
    // XP2 declaration 0x231a190
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f490
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2325830
    void SetFeatureChange_Refs(GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
    // XP2 declaration 0x2325860
    void SetImprovementChange_Refs(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
    // XP2 declaration 0x2325890
    void SetResourceChange_Refs(GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
    // XP2 declaration 0x2325b70
    void SetTerrainChange_Refs(GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_YieldTypeHash;  // 0x18
    float m_DefaultValue;  // 0x1c
    float m_OccupiedCityChange;  // 0x20
    String::Basic m_IconString;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_YieldType;  // 0x38
    GameCore::Definition::Feature_YieldChangeReferenceCollection m_FeatureChange_Refs;  // 0x40
    GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection m_ImprovementChange_Refs;  // 0x58
    GameCore::Definition::Resource_YieldChangeReferenceCollection m_ResourceChange_Refs;  // 0x70
    GameCore::Definition::Terrain_YieldChangeReferenceCollection m_TerrainChange_Refs;  // 0x88
};

} // namespace xp2::GameCore::Definition
