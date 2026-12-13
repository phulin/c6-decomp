#pragma once

#include "c6/definition/definition_i_properties.hpp"

#include "c6/definition/references.hpp"

namespace GameCore::Definition {
class Map_GreatPersonClass;
class Map : public IProperties {
public:
    DefinitionReferenceCollection<Map_GreatPersonClass> m_GreatPersonClassesReference{};

    // Linux XP2 RVA 0x29d4120
    [[nodiscard]] const DefinitionReferenceCollection<Map_GreatPersonClass>& GetGreatPersonClassesReference() const { return m_GreatPersonClassesReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MapSizeTypeHash{};
    std::int32_t m_Continents{};
    std::int32_t m_GridHeight{};
    std::int32_t m_GridWidth{};

    // Linux XP2 RVA 0x295bcd0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2d199c0
    [[nodiscard]] std::int32_t GetContinents() const { return m_Continents; }
    // Linux XP2 RVA 0x2974ba0
    [[nodiscard]] std::int32_t GetGridHeight() const { return m_GridHeight; }
    // Linux XP2 RVA 0x2974b90
    [[nodiscard]] std::int32_t GetGridWidth() const { return m_GridWidth; }
    // Linux XP2 RVA 0x2973e20
    [[nodiscard]] std::uint32_t GetMapSizeTypeHash() const { return m_MapSizeTypeHash; }
    // Linux XP2 RVA 0x22e4620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MapSizeTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Map
    // XP2 declaration 0x223e600
    Map();
    // XP2 declaration 0x227dda0
    // XP2 declaration 0x227dde0
    virtual ~Map();  // virtual slot 0
    // No separate body
    Map(const GameCore::Definition::Map &);
    // No separate body
    Map(GameCore::Definition::Map &&);
    // No separate body
    GameCore::Definition::Map & operator=(const GameCore::Definition::Map &);
    // No separate body
    GameCore::Definition::Map & operator=(GameCore::Definition::Map &&);
    // XP2 declaration 0x22998b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e690
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22e40f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231ce00
    const char * GetTypeName() const;
    // XP2 declaration 0x223e6a0
    void SetContinents(int32 continents);
    // No separate body
    int32 GetDefaultPlayers() const;
    // XP2 declaration 0x223e6b0
    void SetDefaultPlayers(int32 defaultPlayers);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2201e50
    void SetDescription(const char * description);
    // No separate body
    int32 GetEstimatedNumCities() const;
    // XP2 declaration 0x223e6c0
    void SetEstimatedNumCities(int32 estimatedNumCities);
    // No separate body
    int32 GetFeatureGrainChange() const;
    // XP2 declaration 0x223e6d0
    void SetFeatureGrainChange(int32 featureGrainChange);
    // No separate body
    int32 GetFogTilesPerBarbarianCamp() const;
    // XP2 declaration 0x223e6e0
    void SetFogTilesPerBarbarianCamp(int32 fogTilesPerBarbarianCamp);
    // XP2 declaration 0x223e6f0
    void SetGridHeight(int32 gridHeight);
    // XP2 declaration 0x223e700
    void SetGridWidth(int32 gridWidth);
    // XP2 declaration 0x2907330
    const char * GetMapSizeType() const;
    // XP2 declaration 0x2201eb0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x295bce0
    const char * GetName() const;
    // XP2 declaration 0x2201ef0
    void SetName(const char * name);
    // No separate body
    int32 GetNumCitiesPolicyCostMod() const;
    // XP2 declaration 0x223e710
    void SetNumCitiesPolicyCostMod(int32 numCitiesPolicyCostMod);
    // No separate body
    int32 GetNumCitiesTechCostMod() const;
    // XP2 declaration 0x223e720
    void SetNumCitiesTechCostMod(int32 numCitiesTechCostMod);
    // No separate body
    int32 GetNumCitiesUnhealthPercent() const;
    // XP2 declaration 0x223e730
    void SetNumCitiesUnhealthPercent(int32 numCitiesUnhealthPercent);
    // No separate body
    int32 GetNumNaturalWonders() const;
    // XP2 declaration 0x223e740
    void SetNumNaturalWonders(int32 numNaturalWonders);
    // No separate body
    int32 GetPlateValue() const;
    // XP2 declaration 0x223e750
    void SetPlateValue(int32 plateValue);
    // No separate body
    int32 GetResearchPercent() const;
    // XP2 declaration 0x223e760
    void SetResearchPercent(int32 researchPercent);
    // No separate body
    int32 GetTargetNumCities() const;
    // XP2 declaration 0x223e770
    void SetTargetNumCities(int32 targetNumCities);
    // No separate body
    int32 GetTerrainGrainChange() const;
    // XP2 declaration 0x223e780
    void SetTerrainGrainChange(int32 terrainGrainChange);
    // No separate body
    int32 GetUnitNameModifier() const;
    // XP2 declaration 0x223e790
    void SetUnitNameModifier(int32 unitNameModifier);
    // XP2 declaration 0x2299b90
    void SetGreatPersonClassesReference(GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference);
    // XP2 declaration 0x231cdd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_DefaultPlayers;  // offset 0x20
    int32 m_EstimatedNumCities;  // offset 0x24
    int32 m_FeatureGrainChange;  // offset 0x28
    int32 m_FogTilesPerBarbarianCamp;  // offset 0x2c
    int32 m_NumCitiesPolicyCostMod;  // offset 0x38
    int32 m_NumCitiesTechCostMod;  // offset 0x3c
    int32 m_NumCitiesUnhealthPercent;  // offset 0x40
    int32 m_NumNaturalWonders;  // offset 0x44
    int32 m_PlateValue;  // offset 0x48
    int32 m_ResearchPercent;  // offset 0x4c
    int32 m_TargetNumCities;  // offset 0x50
    int32 m_TerrainGrainChange;  // offset 0x54
    int32 m_UnitNameModifier;  // offset 0x58
    String::Basic m_MapSizeType;  // offset 0x60
    String::Basic m_Name;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x70
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::MapCollectionBuilder
namespace GameCore::Definition {
class MapCollectionBuilder {
public:
    // XP2 declaration 0x2201f10
    static GameCore::Definition::Map * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22021c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22021d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder
namespace GameCore::Definition {
class MapGreatPersonClassesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> > {
public:
    // XP2 declaration 0x2299880
    static const char * GetPropertySql();
    // XP2 declaration 0x2299940
    static void AssignProperty(GameCore::Definition::Map * map, GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference);
};
}
#endif // XP2 scaffold
