#pragma once

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"
#include "Simulation/PlotYield/YieldRows.hpp"
#include <optional>
#include <vector>
#include <cstdint>
#include <string>

namespace GameCore::Definition {

struct Resource : IProperties {
    Simulation::PlotYield::Hash hash{};
    Simulation::PlotYield::Hash class_hash{};
    Simulation::PlotYield::Index tech = -1, civic = -1;
    // Synthetic maps may supply resolved values instead of catalog references.
    std::vector<std::optional<Simulation::PlotYield::ResourceYield>> changes{};
    std::vector<Simulation::PlotYield::Index> valid_terrains{};
    bool no_river = false, lake_eligible = false, requires_river = false, adjacent_land = false;

    std::uint32_t collection_index = 0;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const noexcept;
    [[nodiscard]] bool IsNoRiver() const;
    [[nodiscard]] bool IsLakeEligible() const;
    [[nodiscard]] bool IsRequiresRiver() const;
    [[nodiscard]] bool IsAdjacentToLand() const;

    Simulation::PlotYield::Index frequency = 0, happiness = 0, sea_frequency = 0;
    std::optional<Simulation::PlotYield::Index> peak_chronology{};
    bool present = true;  // False represents a null stockpile definition slot.
    [[nodiscard]] Simulation::PlotYield::Index GetHappinessInEra(std::optional<Simulation::PlotYield::Index> chronology) const noexcept;
    const Technology* tech_reference = nullptr;
    const Civic* civic_reference = nullptr;

    [[nodiscard]] Simulation::PlotYield::Index TechIndex() const;
    [[nodiscard]] Simulation::PlotYield::Index CivicIndex() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetTypeHash() const;
    [[nodiscard]] Simulation::PlotYield::Hash GetResourceTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetResourceType() const;
    [[nodiscard]] const char* GetResourceClassType() const;
    [[nodiscard]] const char* GetPeakEra() const;
    void SetResourceType(const char* value);
    void SetResourceClassType(const char* value);
    void SetPeakEra(const char* value);
    [[nodiscard]] Simulation::PlotYield::Index GetFrequency() const;
    void SetFrequency(Simulation::PlotYield::Index value);
    [[nodiscard]] Simulation::PlotYield::Index GetHappiness() const;
    void SetHappiness(Simulation::PlotYield::Index value);
    [[nodiscard]] Simulation::PlotYield::Index GetSeaFrequency() const;
    void SetSeaFrequency(Simulation::PlotYield::Index value);
    [[nodiscard]] const char* GetPrereqCivic() const;
    void SetPrereqCivic(const char* value);
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    void SetPrereqCivicReference(const Civic* value);
    [[nodiscard]] const char* GetPrereqTech() const;
    void SetPrereqTech(const char* value);
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    void SetPrereqTechReference(const Technology* value);
    [[nodiscard]] const GameCore::Definition::Resource_HarvestReferenceCollection& GetHarvests() const;
    [[nodiscard]] const GameCore::Definition::Improvement_ValidResourceReferenceCollection& GetImprovementCollection() const;
    [[nodiscard]] const GameCore::Definition::TerrainReferenceCollection& GetValidTerrains() const;
    [[nodiscard]] const GameCore::Definition::Resource_YieldChangeReferenceCollection& GetYieldChangeCollection() const;

public:
    [[nodiscard]] const GameCore::Definition::UnitReferenceCollection& GetStrategicUnitCollection() const;
    [[nodiscard]] const GameCore::Definition::ProjectReferenceCollection& GetResourceProjectCollection() const;
    void SetName(const char* value);
    // XP2 declaration 0x226b500
    Resource();
    Resource(Resource&&) noexcept = default;
    Resource& operator=(Resource&&) noexcept = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAdjacentToLand(bool value);
    void SetIsClumped(bool value);
    void SetIsLakeEligible(bool value);
    void SetIsNoRiver(bool value);
    void SetIsRequiresRiver(bool value);
    void SetRevealedEra(std::int32_t value);
    // XP2 declaration 0x227fb50
    // XP2 declaration 0x227fc10
    ~Resource() override;
    std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    void SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
    void SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
    void SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    void SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
    void SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    void SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
    const char* GetName() const;

    std::int32_t database_row_id{};
    bool clumped{};
    std::int32_t revealed_era{};
    std::string display_name{};
    std::string peak_era{};
    std::string class_name{};
    std::string name{};
    std::optional<std::string> prereq_civic{};
    std::optional<std::string> prereq_tech{};
    Resource_HarvestReferenceCollection harvests{};
    Improvement_ValidAdjacentResourceReferenceCollection improvement_adjacent_resource_collection{};
    Improvement_ValidResourceReferenceCollection improvements{};
    ProjectReferenceCollection resource_project_collection{};
    StartBiasResourceReferenceCollection start_bias_resource_collection{};
    UnitReferenceCollection strategic_unit_collection{};
    Resource_TradeRouteYieldReferenceCollection trade_route_yield_changes{};
    TerrainReferenceCollection valid_terrain_refs{};
    Resource_YieldChangeReferenceCollection yield_change_collection{};
};

} // namespace GameCore::Definition
