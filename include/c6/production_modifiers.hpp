#pragma once

#include "c6/production.hpp"

namespace c6::production_modifiers {

using Index = std::int32_t;

// Resolved argument processor results. Scalar Amount and the Amount list are raw Q8.
struct Arguments {
    Index amount_q8 = 0;
    bool not_specialty = false;
    std::optional<bool> is_wonder{};
    Index district = -1, project = -1, feature = -1;
    std::span<const Index> buildings{}, districts{}, units{}, amounts_q8{};
    Index start_era = -1, end_era = -1, era = -1;
    std::string promotion_class = "XXX_NO_PROMOTION_CLASS_GIVEN_XXX";
    std::string domain{}, unit_domain{}, unit_promotion_class{};
};

struct UnitTarget {
    // A present city interface with a null instance still takes priority.
    std::optional<CityBuildQueue*> city{};
    const UnitTraining* player = nullptr;
};

[[nodiscard]] Index GetEra(const TrainingDefinition*, const initialization::Configuration&,
    bool has_context = true);

struct AdjustAllDistrictProductionModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustRiverDistrictProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustRiverWonderProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustWonderProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustAllUnitProductionModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustAdjacentCityRiverBuildingProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustAdjacentCityRiverDistrictProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustCityStrategicResourceRequirementModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustAllBuildingProductionModifier {
    Index amount = 0;
    bool is_wonder = true;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustCityProductionBuilding {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;
};

struct AdjustCityProductionDistrict {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;
};

struct AdjustCityProductionUnit {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;
};

struct AdjustDistrictAdjacentNaturalWonderProduction {
    Index feature = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustWonderAdjacentNaturalWonderProduction {
    Index feature = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustDistrictBuildingProduction {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustAllProjectsProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustSpaceRaceProjectsProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustProjectProduction {
    Index project = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustDistrictProduction {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue);
    bool Remove(CityBuildQueue& queue);
};

struct AdjustAllDistrictsProduction {
    Index amount = 0;
    bool not_specialty = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustBuildingProduction {
    Index amount = 0;
    std::vector<Index> buildings{}, districts{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustWonderEraProduction {
    Index amount = 0, start_era = -1, end_era = -1;
    bool is_wonder = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;
};

struct AdjustCityAllMilitaryUnitsProduction {
    Index amount = 0, start_era = -1, end_era = -1;
    std::string promotion_class{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;
};

struct AdjustUnitDomainProduction {
    std::string domain{};
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustCityCorpsArmyProduction {
    Index amount = 0;
    std::string unit_domain{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
};

struct AdjustUnitTagEraProduction {
    std::string unit_promotion_class{};
    Index era = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;
};

struct AdjustUnitProduction {
    std::vector<Index> units{}, amounts{};
    bool Initialize(const Arguments& args);
    bool Apply(UnitTarget target) const;
    bool Apply(CityBuildQueue& queue) const;
    bool Apply(const UnitTraining& training) const;
    bool Remove(UnitTarget target) const;
    bool Remove(CityBuildQueue& queue) const;
    bool Remove(const UnitTraining& training) const;
};

} // namespace c6::production_modifiers
