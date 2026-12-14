#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribe_MapCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ea790
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21ea810
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x21ea850
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x21ea8d0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2222990
    BarbarianTribe_MapCondition();
    // XP2 declaration 0x2222a20
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222a30
    void SetIsInvert(bool invert);
    // XP2 declaration 0x2222a40
    void SetRange(int32_t range);
    // XP2 declaration 0x2278a10
    // XP2 declaration 0x2278a50
    virtual ~BarbarianTribe_MapCondition();
    // XP2 declaration 0x2283c20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2283ca0
    void SetMapConditionSetTypeReference(const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference);
    // XP2 declaration 0x22acc00
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ad70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x263d010
    uint32_t GetMapConditionSetTypeHash() const;
    // XP2 declaration 0x263d030
    int32_t GetRange() const;
    // XP2 declaration 0x263d040
    bool IsInvert() const;
    // XP2 declaration 0x263d050
    const char * GetTerrainType() const;
    // XP2 declaration 0x263d080
    uint32_t GetTerrainTypeHash() const;
    // XP2 declaration 0x263d090
    const char * GetFeatureType() const;
    // XP2 declaration 0x263d0c0
    uint32_t GetFeatureTypeHash() const;
    // XP2 declaration 0x263d0d0
    const char * GetResourceType() const;
    // XP2 declaration 0x263d100
    uint32_t GetResourceTypeHash() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MapConditionSetTypeHash;  // 0x18
    uint32_t m_FeatureTypeHash;  // 0x1c
    uint32_t m_ResourceTypeHash;  // 0x20
    uint32_t m_TerrainTypeHash;  // 0x24
    int32_t m_Range;  // 0x28
    String::Basic m_MapConditionSetType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_FeatureType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceType;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TerrainType;  // 0x58
    bool m_Invert;  // 0x68
    const GameCore::Definition::BarbarianTribe_MapConditionSet * m_MapConditionSetTypeReference;  // 0x70
};

} // namespace xp2::GameCore::Definition
