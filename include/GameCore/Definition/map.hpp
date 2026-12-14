#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include "GameCore/Definition/references.hpp"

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

public:
    // XP2 declaration 0x2201e50
    void SetDescription(const char * description);
    // XP2 declaration 0x2201eb0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x2201ef0
    void SetName(const char * name);
    // XP2 declaration 0x223e600
    static void Construct();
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
    void Destruct();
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
};
}
