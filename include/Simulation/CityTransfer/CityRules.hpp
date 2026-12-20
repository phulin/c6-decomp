#pragma once

#include "Simulation/CityTransfer/Types.hpp"
#include "Simulation/Initialization/Types.hpp"

#include <functional>
#include <span>
#include <vector>

namespace GameCore::City { struct Instance; struct BuildQueue; }
namespace GameCore::Player { struct Governors; struct Instance; }
namespace Simulation {
struct DistrictWork;
struct PlayerBuildingProduction;
struct BuildingDefinition;
struct BuildingTraits;
namespace FoundCity { struct Player; }
}

namespace Simulation::CityTransfer {

struct CityRules {
    Int population_after_conquest = 0;
    PlayerBuildingProduction* buildings = nullptr;
    GameCore::Player::Governors* governors = nullptr;
    std::vector<Int> banned_projects{};
    std::uint64_t archive_id = Initialization::none;
    std::function<void(Hash, Int owner, Int value)> report{};
    std::function<void(GameCore::City::BuildQueue&, Int kind, Int removed)> report_order{};
    void Reset(FoundCity::Player&, std::span<const BuildingDefinition>, const BuildingTraits&);
    bool initialized = false;
    using LockHandler = std::function<void(bool)>;
    using Disconnect = std::function<void()>;
    Disconnect unsubscribe{};
    static void Clear(FoundCity::Player&);
    void Initialize(GameCore::Player::Instance&, FoundCity::Player&, std::span<const BuildingDefinition>,
                    const BuildingTraits&, const std::function<Disconnect(LockHandler)>& subscribe);
    void Uninitialize(FoundCity::Player&, std::span<const BuildingDefinition>, const BuildingTraits&,
                      const std::function<void(GameCore::City::Instance&)>& before_clear = {});
    static void OnGameStateLocked(FoundCity::Player&, bool locked);
    void SetCityUrbanDefenses(const FoundCity::Player&, Int value);
    void SetProjectProductionBanned(FoundCity::Player&, Int project, bool ban);
    [[nodiscard]] bool IsProjectProductionBanned(Int project) const;
    void SetDistrictProductionBanned(FoundCity::Player&, Int district, bool ban);
    bool JustRemoveDistrict(GameCore::City::Instance&, Int district);
    bool RemoveDistrict(GameCore::City::Instance&, Int district);
    void RemoveDistrict(GameCore::City::Instance&, DistrictWork*);
    void OnDistrictRemoved(GameCore::City::Instance&, DistrictWork*);
    void SetPopulationAfterConquest(Int percent);
    [[nodiscard]] Int CityPopulationAfterConquest(Int population, const Rules&) const;
};

} // namespace Simulation::CityTransfer
