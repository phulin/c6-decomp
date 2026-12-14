#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Map : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2201e50
    void SetDescription(const char * description);
    // XP2 declaration 0x2201eb0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x2201ef0
    void SetName(const char * name);
    // XP2 declaration 0x223e600
    Map();
    // XP2 declaration 0x223e690
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223e6a0
    void SetContinents(int32_t continents);
    // XP2 declaration 0x223e6b0
    void SetDefaultPlayers(int32_t defaultPlayers);
    // XP2 declaration 0x223e6c0
    void SetEstimatedNumCities(int32_t estimatedNumCities);
    // XP2 declaration 0x223e6d0
    void SetFeatureGrainChange(int32_t featureGrainChange);
    // XP2 declaration 0x223e6e0
    void SetFogTilesPerBarbarianCamp(int32_t fogTilesPerBarbarianCamp);
    // XP2 declaration 0x223e6f0
    void SetGridHeight(int32_t gridHeight);
    // XP2 declaration 0x223e700
    void SetGridWidth(int32_t gridWidth);
    // XP2 declaration 0x223e710
    void SetNumCitiesPolicyCostMod(int32_t numCitiesPolicyCostMod);
    // XP2 declaration 0x223e720
    void SetNumCitiesTechCostMod(int32_t numCitiesTechCostMod);
    // XP2 declaration 0x223e730
    void SetNumCitiesUnhealthPercent(int32_t numCitiesUnhealthPercent);
    // XP2 declaration 0x223e740
    void SetNumNaturalWonders(int32_t numNaturalWonders);
    // XP2 declaration 0x223e750
    void SetPlateValue(int32_t plateValue);
    // XP2 declaration 0x223e760
    void SetResearchPercent(int32_t researchPercent);
    // XP2 declaration 0x223e770
    void SetTargetNumCities(int32_t targetNumCities);
    // XP2 declaration 0x223e780
    void SetTerrainGrainChange(int32_t terrainGrainChange);
    // XP2 declaration 0x223e790
    void SetUnitNameModifier(int32_t unitNameModifier);
    // XP2 declaration 0x227dda0
    // XP2 declaration 0x227dde0
    virtual ~Map();
    // XP2 declaration 0x22998b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299b90
    void SetGreatPersonClassesReference(GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference);
    // XP2 declaration 0x22e40f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cdd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ce00
    const char * GetTypeName() const;
    // XP2 declaration 0x2907330
    const char * GetMapSizeType() const;
    // XP2 declaration 0x295bce0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MapSizeTypeHash;  // 0x18
    int32_t m_Continents;  // 0x1c
    int32_t m_DefaultPlayers;  // 0x20
    int32_t m_EstimatedNumCities;  // 0x24
    int32_t m_FeatureGrainChange;  // 0x28
    int32_t m_FogTilesPerBarbarianCamp;  // 0x2c
    int32_t m_GridHeight;  // 0x30
    int32_t m_GridWidth;  // 0x34
    int32_t m_NumCitiesPolicyCostMod;  // 0x38
    int32_t m_NumCitiesTechCostMod;  // 0x3c
    int32_t m_NumCitiesUnhealthPercent;  // 0x40
    int32_t m_NumNaturalWonders;  // 0x44
    int32_t m_PlateValue;  // 0x48
    int32_t m_ResearchPercent;  // 0x4c
    int32_t m_TargetNumCities;  // 0x50
    int32_t m_TerrainGrainChange;  // 0x54
    int32_t m_UnitNameModifier;  // 0x58
    String::Basic m_MapSizeType;  // 0x60
    String::Basic m_Name;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x70
    GameCore::Definition::Map_GreatPersonClassReferenceCollection m_GreatPersonClassesReference;  // 0x80
};

} // namespace xp2::GameCore::Definition
