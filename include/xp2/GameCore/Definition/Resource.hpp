#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20dff10
    const GameCore::Definition::UnitReferenceCollection & GetStrategicUnitCollection() const;
    // XP2 declaration 0x21d68a0
    const GameCore::Definition::ProjectReferenceCollection & GetResourceProjectCollection() const;
    // XP2 declaration 0x2215160
    void SetName(const char * name);
    // XP2 declaration 0x226b500
    Resource();
    // XP2 declaration 0x226b640
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226b650
    void SetIsAdjacentToLand(bool adjacentToLand);
    // XP2 declaration 0x226b660
    void SetIsClumped(bool clumped);
    // XP2 declaration 0x226b690
    void SetIsLakeEligible(bool lakeEligible);
    // XP2 declaration 0x226b6a0
    void SetIsNoRiver(bool noRiver);
    // XP2 declaration 0x226b6b0
    void SetIsRequiresRiver(bool requiresRiver);
    // XP2 declaration 0x226b6c0
    void SetRevealedEra(int32_t revealedEra);
    // XP2 declaration 0x227fb50
    // XP2 declaration 0x227fc10
    virtual ~Resource();
    // XP2 declaration 0x2283780
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fccb0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dd80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231fb50
    void SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
    // XP2 declaration 0x231fc10
    void SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
    // XP2 declaration 0x231fc40
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
    // XP2 declaration 0x231fcd0
    void SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
    // XP2 declaration 0x231fd00
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    // XP2 declaration 0x231fd30
    void SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
    // XP2 declaration 0x2320020
    void SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    // XP2 declaration 0x23200e0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x23203d0
    void SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
    // XP2 declaration 0x264cae0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ResourceClassTypeHash;  // 0x18
    uint32_t m_ResourceTypeHash;  // 0x1c
    int32_t m_Frequency;  // 0x20
    int32_t m_Happiness;  // 0x24
    int32_t m_RevealedEra;  // 0x28
    int32_t m_SeaFrequency;  // 0x2c
    String::Basic m_Name;  // 0x30
    String::Basic m_PeakEra;  // 0x38
    String::Basic m_ResourceClassType;  // 0x40
    String::Basic m_ResourceType;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x60
    bool m_AdjacentToLand;  // 0x70
    bool m_Clumped;  // 0x70
    bool m_LakeEligible;  // 0x70
    bool m_NoRiver;  // 0x70
    bool m_RequiresRiver;  // 0x70
    GameCore::Definition::Resource_HarvestReferenceCollection m_Harvests;  // 0x78
    GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection m_ImprovementAdjacentResourceCollection;  // 0x90
    GameCore::Definition::Improvement_ValidResourceReferenceCollection m_ImprovementCollection;  // 0xa8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0xc0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0xc8
    GameCore::Definition::ProjectReferenceCollection m_ResourceProjectCollection;  // 0xd0
    GameCore::Definition::StartBiasResourceReferenceCollection m_StartBiasResourceCollection;  // 0xe8
    GameCore::Definition::UnitReferenceCollection m_StrategicUnitCollection;  // 0x100
    GameCore::Definition::Resource_TradeRouteYieldReferenceCollection m_TradeRouteYieldChanges;  // 0x118
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // 0x130
    GameCore::Definition::Resource_YieldChangeReferenceCollection m_YieldChangeCollection;  // 0x148
};

} // namespace xp2::GameCore::Definition
