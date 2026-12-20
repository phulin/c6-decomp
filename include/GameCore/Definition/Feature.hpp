#pragma once

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"
#include "Simulation/PlotYield/YieldRows.hpp"
#include <optional>
#include <vector>
#include <cstdint>
#include <string>

namespace GameCore::Definition {

struct Feature : IProperties {
    Simulation::PlotYield::Hash hash{};
    bool natural_wonder = false;
    bool double_adjacent_terrain = false;
    std::vector<Simulation::PlotYield::AdjacentYield> adjacent{}; // Synthetic yield changes.
    bool no_resource = false;
    Simulation::PlotYield::Index sight_through_modifier = 0;

    [[nodiscard]] Simulation::PlotYield::Index GetSightThroughModifier() const;

    [[nodiscard]] bool IsNoResource() const;
    [[nodiscard]] bool IsAddsFreshWater() const;
    Simulation::PlotYield::Index appeal = 0;
    [[nodiscard]] Simulation::PlotYield::Index GetAppeal() const;
    bool adds_fresh_water = false;
    bool forest = false;
    [[nodiscard]] const char* GetFeatureType() const;
    [[nodiscard]] bool IsForest() const;

    std::uint32_t collection_index = 0;
    Simulation::PlotYield::Index antiquity_priority = 0, danger_value = 0, defense_modifier = 0, movement_change = 0;
    Simulation::PlotYield::Index tiles = 1, max_distance_land = 0, min_distance_land = 0, min_distance_wonder = 0;
    bool coast = false, follow_rules_in_wb = false, impassable = false, lake = false;
    bool no_adjacent_features = false, no_coast = false, no_river = false;
    bool removable = false, requires_river = false, settlement = false;
    const Technology* remove_tech = nullptr;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] Simulation::PlotYield::Index GetAntiquityPriority() const;
    [[nodiscard]] bool IsCoast() const;
    [[nodiscard]] const char* GetCustomPlacement() const;
    [[nodiscard]] Simulation::PlotYield::Index GetDangerValue() const;
    [[nodiscard]] Simulation::PlotYield::Index GetDefenseModifier() const;
    [[nodiscard]] bool IsDoubleAdjacentTerrainYield() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetFeatureTypeHash() const;
    [[nodiscard]] bool IsFollowRulesInWB() const;
    [[nodiscard]] bool IsImpassable() const;
    [[nodiscard]] bool IsLake() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMaxDistanceLand() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMinDistanceLand() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMinDistanceNW() const;
    [[nodiscard]] Simulation::PlotYield::Index GetMovementChange() const;
    [[nodiscard]] bool IsNaturalWonder() const;
    [[nodiscard]] bool IsNoAdjacentFeatures() const;
    [[nodiscard]] bool IsNoCoast() const;
    [[nodiscard]] bool IsNoRiver() const;
    [[nodiscard]] bool IsRemovable() const;
    [[nodiscard]] bool IsRequiresRiver() const;
    [[nodiscard]] bool IsSettlement() const;
    [[nodiscard]] Simulation::PlotYield::Index GetTiles() const;
    [[nodiscard]] const GameCore::Definition::FeatureReferenceCollection& GetAdjacentFeatures() const;
    [[nodiscard]] const GameCore::Definition::TerrainReferenceCollection& GetAdjacentTerrains() const;
    [[nodiscard]] const GameCore::Definition::Feature_AdjacentYieldReferenceCollection& GetAdjacentYields() const;
    [[nodiscard]] const GameCore::Definition::Feature_RemoveReferenceCollection& GetFeatureRemoveCollection() const;
    [[nodiscard]] const GameCore::Definition::TerrainReferenceCollection& GetNotAdjacentTerrains() const;
    [[nodiscard]] const GameCore::Definition::FeatureReferenceCollection& GetNotNearFeatures() const;
    [[nodiscard]] const Technology* GetRemoveTechReference() const;
    [[nodiscard]] const GameCore::Definition::TerrainReferenceCollection& GetValidTerrains() const;

    void SetFeatureType(const char* value);
    void SetIsDoubleAdjacentTerrainYield(bool value);
    void SetIsNaturalWonder(bool value);
    [[nodiscard]] const GameCore::Definition::Feature_YieldChangeReferenceCollection& GetYieldChanges() const;

public:
    void SetAddCivic(const char* value);
    void SetCustomPlacement(const char* value);
    void SetDescription(const char* value);
    void SetName(const char* value);
    void SetQuote(const char* value);
    void SetQuoteAudio(const char* value);
    void SetRemoveTech(const char* value);
    // XP2 declaration 0x2233700
    Feature();
    Feature(Feature&&) noexcept = default;
    Feature& operator=(Feature&&) noexcept = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAddsFreshWater(bool value);
    void SetIsAdjacent(bool value);
    void SetAntiquityPriority(std::int32_t value);
    void SetAppeal(std::int32_t value);
    void SetIsCoast(bool value);
    void SetDangerValue(std::int32_t value);
    void SetDefenseModifier(std::int32_t value);
    void SetIsFollowRulesInWB(bool value);
    void SetIsForest(bool value);
    void SetIsImpassable(bool value);
    void SetIsLake(bool value);
    void SetMaxDistanceLand(std::int32_t value);
    void SetMinDistanceLand(std::int32_t value);
    void SetMinDistanceNW(std::int32_t value);
    void SetMovementChange(std::int32_t value);
    void SetIsNoAdjacentFeatures(bool value);
    void SetIsNoCoast(bool value);
    void SetIsNoResource(bool value);
    void SetIsNoRiver(bool value);
    void SetIsNotCliff(bool value);
    void SetIsNotNearFeature(bool value);
    void SetIsRemovable(bool value);
    void SetIsRequiresRiver(bool value);
    void SetIsSettlement(bool value);
    void SetSightThroughModifier(std::int32_t value);
    void SetTiles(std::int32_t value);
    // XP2 declaration 0x227bce0
    // XP2 declaration 0x227bdd0
    ~Feature() override;
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::Civic* add_civic_reference{};
    void SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference);
    void SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
    void SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
    void SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
    void SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
    void SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
    void SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
    void SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference);
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    void SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    void SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::uint32_t add_civic_hash{};
    bool is_adjacent{};
    bool not_cliff{};
    bool not_near_feature{};
    std::uint32_t remove_tech_hash{};
    std::string name{};
    std::string display_name{};
    std::optional<std::string> add_civic{};
    std::optional<std::string> custom_placement{};
    std::optional<std::string> description{};
    std::optional<std::string> quote{};
    std::optional<std::string> quote_audio{};
    std::optional<std::string> remove_tech_name{};
    FeatureReferenceCollection adjacent_feature_refs{};
    TerrainReferenceCollection adjacent_terrain_refs{};
    Feature_AdjacentYieldReferenceCollection adjacent_yields{};
    Feature_RemoveReferenceCollection removal_yields{};
    TerrainReferenceCollection not_adjacent_terrain_refs{};
    FeatureReferenceCollection not_near_feature_refs{};
    StartBiasFeatureReferenceCollection start_bias_feature_collection{};
    Feature_UnitMovementReferenceCollection unit_movements{};
    TerrainReferenceCollection valid_terrain_refs{};
    Feature_YieldChangeReferenceCollection yield_changes{};
};

} // namespace GameCore::Definition
