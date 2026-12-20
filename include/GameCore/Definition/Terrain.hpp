#pragma once

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"
#include "Simulation/PlotYield/Types.hpp"
#include <vector>
#include <cstdint>
#include <string>

namespace GameCore::Definition {

struct Terrain : IProperties {
    Simulation::PlotYield::Hash hash{};
    bool water = false;
    std::vector<Simulation::PlotYield::Index> classes{}; // Synthetic terrain classes.
    Simulation::PlotYield::Index sight_modifier = 0, sight_through_modifier = 0;

    [[nodiscard]] bool IsHills() const;
    [[nodiscard]] Simulation::PlotYield::Index GetSightModifier() const;
    [[nodiscard]] Simulation::PlotYield::Index GetSightThroughModifier() const;
    Simulation::PlotYield::Index appeal = 0;
    [[nodiscard]] Simulation::PlotYield::Index GetAppeal() const;
    bool hills = false;
    [[nodiscard]] const char* GetTerrainType() const;

    std::uint32_t collection_index = 0;
    Simulation::PlotYield::Index antiquity_priority = 0, defense_modifier = 0;
    bool impassable = false, shallow_water = false;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] Simulation::PlotYield::Index GetAntiquityPriority() const;
    [[nodiscard]] Simulation::PlotYield::Index GetDefenseModifier() const;
    [[nodiscard]] bool IsImpassable() const;
    [[nodiscard]] bool IsShallowWater() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTerrainTypeHash() const;
    [[nodiscard]] bool IsWater() const;
    [[nodiscard]] const GameCore::Definition::TerrainClassReferenceCollection& GetTerrainClasses() const;

    bool mountain = false;
    void SetTerrainType(const char* value);
    [[nodiscard]] bool IsMountain() const;
    void SetIsMountain(bool value);

public:
    // XP2 declaration 0x2194cd0
    const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & GetImprovementCollection() const;
    void SetName(const char* value);
    // XP2 declaration 0x2271ee0
    Terrain();
    Terrain(Terrain&&) noexcept = default;
    Terrain& operator=(Terrain&&) noexcept = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetAntiquityPriority(std::int32_t value);
    void SetAppeal(std::int32_t value);
    void SetDefenseModifier(std::int32_t value);
    void SetIsHills(bool value);
    void SetIsImpassable(bool value);
    void SetInfluenceCost(std::int32_t value);
    void SetMovementCost(std::int32_t value);
    void SetIsShallowWater(bool value);
    void SetSightModifier(std::int32_t value);
    void SetSightThroughModifier(std::int32_t value);
    void SetIsWater(bool value);
    // XP2 declaration 0x2280d00
    // XP2 declaration 0x2280d70
    ~Terrain() override;
    std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    void SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    void SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
    void SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources);
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::int32_t influence_cost{};
    std::int32_t movement_cost{};
    std::string display_name{};
    std::string name{};
    Improvement_ValidAdjacentTerrainReferenceCollection improvement_adjacent_terrain_collection{};
    Improvement_ValidTerrainReferenceCollection improvement_collection{};
    StartBiasTerrainReferenceCollection start_bias_terrain_collection{};
    TerrainClassReferenceCollection terrain_classes{};
    ResourceReferenceCollection valid_resources{};
};

} // namespace GameCore::Definition
