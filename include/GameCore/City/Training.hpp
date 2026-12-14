#pragma once

#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::City { struct Placement; }

namespace Simulation {

[[nodiscard]] std::int32_t NameToDomainType(std::uint32_t hash) noexcept;

// The map owns district keys. Player managers own the instances, including
// current completion and air capacity, also used for rebase and capture.
struct TrainingDistricts {
    const GameCore::Map::IInstance& map;
    std::span<const GameCore::Player::ComponentID> plots;
    std::map<std::int32_t, std::span<const CaptureDistrict>> players{};

    [[nodiscard]] GameCore::Player::ComponentID GetDistrict(PlotCoord) const;
    [[nodiscard]] GameCore::Player::ComponentID GetDistrict(std::uint32_t plot) const;
    [[nodiscard]] GameCore::Player::ComponentID GetDistrictXY(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const CaptureDistrict* GetDistrictAt(std::uint32_t plot) const;
    [[nodiscard]] const CaptureDistrict* GetDistrict(std::int32_t owner, std::uint32_t id) const;
    [[nodiscard]] const CaptureDistrict* GetDistrictAt(PlotCoord) const;
};

// Bound to one city. The owner, stats, queue and placement map share the
// same grants roster. Keep definition indices consistent across all views.
struct CityTraining {
    using Unit = GameCore::Unit::Instance;
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    Initialization::StartingGrants& grants;
    GameCore::Player::Stats& stats;
    Id owner;
    Hash city;
    PlotCoord center;
    const GameCore::City::Placement* territory = nullptr;
    bool coastal = false; // IsCoastalLand(-1) without a bound territory
    const GameCore::City::Religion* city_religion = nullptr;
    const GameCore::Game::Religion* religions = nullptr;
    Id game_escalation = 0;
    GameCore::ObjectPairing::Manager* pairing = nullptr;
    const TrainingDistricts* district_map = nullptr;
    std::function<bool(Id)> hero_at_holy_site{};
    std::function<void(Hash event, const Unit&)> formation_report{};
    std::function<void(const Unit&)> formation_signal{};
    std::function<void(Unit&, bool subscribe)> home_subscription{};
    std::function<void(Unit&, Hash city)> created{};
    std::span<const Hash> religion_hashes{};

    static void ChangeStoredPromotions(Unit&, Id delta) noexcept;
    void SetMilitaryFormation(Unit&, Id formation) const;
    static void SetHomeCityID(Unit&, Hash id) noexcept;
    void SetHomeCityCallback(Unit&) const;
    void SetHomeBuilding(Unit&, Id building) const;
    Id RecomputeCost(const UnitTraining&, Id type) const;

    [[nodiscard]] bool CanBuildUnitsOfDomain(const GameCore::City::Districts*, Id domain,
                                             bool sea_domain_valid = false) const;
    [[nodiscard]] bool Blocked(Id type, PlotCoord, bool stop_at_first) const;
    Unit* CreateUnit(const UnitTraining*, const GameCore::City::Districts*, Id type, PlotCoord location,
                     Id formation, bool use_replacement) const;
};

} // namespace Simulation
