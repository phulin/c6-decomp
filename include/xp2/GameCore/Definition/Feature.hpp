#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Feature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f8940
    void SetAddCivic(const char * addCivic);
    // XP2 declaration 0x21f89c0
    void SetCustomPlacement(const char * customPlacement);
    // XP2 declaration 0x21f8a20
    void SetDescription(const char * description);
    // XP2 declaration 0x21f8ac0
    void SetName(const char * name);
    // XP2 declaration 0x21f8ae0
    void SetQuote(const char * quote);
    // XP2 declaration 0x21f8b50
    void SetQuoteAudio(const char * quoteAudio);
    // XP2 declaration 0x21f8bc0
    void SetRemoveTech(const char * removeTech);
    // XP2 declaration 0x2233700
    Feature();
    // XP2 declaration 0x22338a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22338b0
    void SetIsAddsFreshWater(bool addsFreshWater);
    // XP2 declaration 0x22338d0
    void SetIsAdjacent(bool adjacent);
    // XP2 declaration 0x22338f0
    void SetAntiquityPriority(int32_t antiquityPriority);
    // XP2 declaration 0x2233900
    void SetAppeal(int32_t appeal);
    // XP2 declaration 0x2233910
    void SetIsCoast(bool coast);
    // XP2 declaration 0x2233930
    void SetDangerValue(int32_t dangerValue);
    // XP2 declaration 0x2233940
    void SetDefenseModifier(int32_t defenseModifier);
    // XP2 declaration 0x2233970
    void SetIsFollowRulesInWB(bool followRulesInWB);
    // XP2 declaration 0x2233990
    void SetIsForest(bool forest);
    // XP2 declaration 0x22339b0
    void SetIsImpassable(bool impassable);
    // XP2 declaration 0x22339d0
    void SetIsLake(bool lake);
    // XP2 declaration 0x22339f0
    void SetMaxDistanceLand(int32_t maxDistanceLand);
    // XP2 declaration 0x2233a00
    void SetMinDistanceLand(int32_t minDistanceLand);
    // XP2 declaration 0x2233a10
    void SetMinDistanceNW(int32_t minDistanceNW);
    // XP2 declaration 0x2233a20
    void SetMovementChange(int32_t movementChange);
    // XP2 declaration 0x2233a50
    void SetIsNoAdjacentFeatures(bool noAdjacentFeatures);
    // XP2 declaration 0x2233a70
    void SetIsNoCoast(bool noCoast);
    // XP2 declaration 0x2233a90
    void SetIsNoResource(bool noResource);
    // XP2 declaration 0x2233ab0
    void SetIsNoRiver(bool noRiver);
    // XP2 declaration 0x2233ad0
    void SetIsNotCliff(bool notCliff);
    // XP2 declaration 0x2233af0
    void SetIsNotNearFeature(bool notNearFeature);
    // XP2 declaration 0x2233b10
    void SetIsRemovable(bool removable);
    // XP2 declaration 0x2233b30
    void SetIsRequiresRiver(bool requiresRiver);
    // XP2 declaration 0x2233b50
    void SetIsSettlement(bool settlement);
    // XP2 declaration 0x2233b70
    void SetSightThroughModifier(int32_t sightThroughModifier);
    // XP2 declaration 0x2233b80
    void SetTiles(int32_t tiles);
    // XP2 declaration 0x227bce0
    // XP2 declaration 0x227bdd0
    virtual ~Feature();
    // XP2 declaration 0x2281fe0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22929d0
    void SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference);
    // XP2 declaration 0x2292a00
    void SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
    // XP2 declaration 0x2292a30
    void SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
    // XP2 declaration 0x2292d20
    void SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
    // XP2 declaration 0x22930a0
    void SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
    // XP2 declaration 0x2293160
    void SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
    // XP2 declaration 0x2293190
    void SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
    // XP2 declaration 0x22931c0
    void SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference);
    // XP2 declaration 0x22931f0
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    // XP2 declaration 0x22934e0
    void SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
    // XP2 declaration 0x22935a0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x2293890
    void SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x22cac00
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bf00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x285fc90
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_FeatureTypeHash;  // 0x18
    uint32_t m_AddCivicHash;  // 0x1c
    uint32_t m_RemoveTechHash;  // 0x20
    int32_t m_AntiquityPriority;  // 0x24
    int32_t m_Appeal;  // 0x28
    int32_t m_DangerValue;  // 0x2c
    int32_t m_DefenseModifier;  // 0x30
    int32_t m_MaxDistanceLand;  // 0x34
    int32_t m_MinDistanceLand;  // 0x38
    int32_t m_MinDistanceNW;  // 0x3c
    int32_t m_MovementChange;  // 0x40
    int32_t m_SightThroughModifier;  // 0x44
    int32_t m_Tiles;  // 0x48
    String::Basic m_FeatureType;  // 0x50
    String::Basic m_Name;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AddCivic;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CustomPlacement;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x80
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Quote;  // 0x90
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_QuoteAudio;  // 0xa0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RemoveTech;  // 0xb0
    bool m_AddsFreshWater;  // 0xc0
    bool m_Adjacent;  // 0xc0
    bool m_Coast;  // 0xc0
    bool m_DoubleAdjacentTerrainYield;  // 0xc0
    bool m_FollowRulesInWB;  // 0xc0
    bool m_Forest;  // 0xc0
    bool m_Impassable;  // 0xc0
    bool m_Lake;  // 0xc0
    bool m_NaturalWonder;  // 0xc1
    bool m_NoAdjacentFeatures;  // 0xc1
    bool m_NoCoast;  // 0xc1
    bool m_NoResource;  // 0xc1
    bool m_NoRiver;  // 0xc1
    bool m_NotCliff;  // 0xc1
    bool m_NotNearFeature;  // 0xc1
    bool m_Removable;  // 0xc1
    bool m_RequiresRiver;  // 0xc2
    bool m_Settlement;  // 0xc2
    const GameCore::Definition::Civic * m_AddCivicReference;  // 0xc8
    GameCore::Definition::FeatureReferenceCollection m_AdjacentFeatures;  // 0xd0
    GameCore::Definition::TerrainReferenceCollection m_AdjacentTerrains;  // 0xe8
    GameCore::Definition::Feature_AdjacentYieldReferenceCollection m_AdjacentYields;  // 0x100
    GameCore::Definition::Feature_RemoveReferenceCollection m_FeatureRemoveCollection;  // 0x118
    GameCore::Definition::TerrainReferenceCollection m_NotAdjacentTerrains;  // 0x130
    GameCore::Definition::FeatureReferenceCollection m_NotNearFeatures;  // 0x148
    const GameCore::Definition::Technology * m_RemoveTechReference;  // 0x160
    GameCore::Definition::StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection;  // 0x168
    GameCore::Definition::Feature_UnitMovementReferenceCollection m_UnitMovements;  // 0x180
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // 0x198
    GameCore::Definition::Feature_YieldChangeReferenceCollection m_YieldChanges;  // 0x1b0
};

} // namespace xp2::GameCore::Definition
