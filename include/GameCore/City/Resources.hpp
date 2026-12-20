#pragma once

#include "GameCore/City/GrowthSources.hpp"
#include "Simulation/FoundCity/Types.hpp"
#include "Simulation/YieldIndexList.hpp"

#include <optional>
#include <span>
#include <vector>

class AutoVariableString;
namespace Simulation { struct WorkerCityID; struct CityYields; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Map::Plot { struct CityAttributes; }

namespace GameCore::City {

struct Resources {
    Resources(const Simulation::WorkerCityID&, const std::optional<Simulation::CityYields>&, int& amenity);
    const Simulation::WorkerCityID& city;
    const std::optional<Simulation::CityYields>& rates;
    Instance* parent = nullptr;
    Simulation::FoundCity::Id harvest_bonus = 0, extra = 0, diversity_bonus = 0;
    int& extra_amenity; // Shared with the growth inputs of this component.
    std::vector<Simulation::FoundCity::Id> terrain_modifiers{}, specific_modifiers{};
    Simulation::YieldIndexList by_count{}, by_type{};
    std::optional<Simulation::GrowthPlots> area{};

    void Initialize(Instance&, std::span<const GameCore::Map::Plot::CityAttributes> plots);
    [[nodiscard]] const Instance& GetCity() const;
    [[nodiscard]] Simulation::FoundCity::Id CountLocalResources(Simulation::FoundCity::Hash resource_class) const;
    void ChangeResourceYieldByCount(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta);
    void ChangeYieldByNumberOfResources(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetResourceYieldByCount(Simulation::FoundCity::Id yield) const;
    [[nodiscard]] Simulation::FoundCity::Id GetYieldByNumberOfResources(Simulation::FoundCity::Id yield) const;
    [[nodiscard]] Simulation::FoundCity::Id GetHarvestBonusModifier() const;
    void ChangeHarvestBonusModifier(Simulation::FoundCity::Id delta);
    void ChangeExtraAmenityModifier(int delta);
    void ChangeExtraAccumulationModifier(Simulation::FoundCity::Id delta);
    void ChangeExtraAccumulationForStrategicDiversityModifier(Simulation::FoundCity::Id delta);
    void ChangeExtraAccumulationSpecificResourceModifier(Simulation::FoundCity::Id resource, Simulation::FoundCity::Id delta);
    void ChangeExtraAccumulationTerrainModifier(Simulation::FoundCity::Id terrain, Simulation::FoundCity::Id delta);

public:
    // XP2 declaration 0x28b2d10
    Resources& operator=(const Resources&);
    // XP2 declaration 0x28c6740
    ~Resources();
    // DWARF: void GetLocalResourceTypes(Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const;
    void GetLocalResourceTypes(std::vector<int> & resourceCounts, bool improved) const;
    // XP2 declaration 0x28c6d10
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
