#pragma once

#include "c6/improvement_capture.hpp"
#include "c6/production.hpp"
#include "c6/starting_grants.hpp"
#include "c6/stats.hpp"

namespace c6 {
namespace found_city { struct World; }

[[nodiscard]] std::int32_t NameToDomainType(std::uint32_t hash) noexcept;

// The map owns district keys. Player managers own the instances, including
// current completion and air capacity, also used for rebase and capture.
struct TrainingDistricts {
    const Map& map;
    std::span<const NotificationTarget> plots;
    std::map<std::int32_t, std::span<const CaptureDistrict>> players{};

    [[nodiscard]] NotificationTarget GetDistrict(PlotCoord) const;
    [[nodiscard]] NotificationTarget GetDistrict(std::uint32_t plot) const;
    [[nodiscard]] NotificationTarget GetDistrictXY(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const CaptureDistrict* GetDistrictAt(std::uint32_t plot) const;
    [[nodiscard]] const CaptureDistrict* GetDistrict(std::int32_t owner, std::uint32_t id) const;
    [[nodiscard]] const CaptureDistrict* GetDistrictAt(PlotCoord) const;
};

// Bound to one city. The owner, stats, queue and placement map share the
// same grants roster. Keep definition indices consistent across all views.
struct CityTraining {
    using Unit = initialization::StartingUnit;
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    initialization::StartingGrants& grants;
    stats::Stats& stats;
    Id owner;
    Hash city;
    PlotCoord center;
    const found_city::World* territory = nullptr;
    bool coastal = false; // IsCoastalLand(-1) without a bound territory
    const religion::CityReligion* city_religion = nullptr;
    const religion::GameReligion* religions = nullptr;
    Id extra_promotions = 0, game_escalation = 0;
    ObjectPairing* pairing = nullptr;
    const TrainingDistricts* district_map = nullptr;
    std::function<bool(Id)> hero_at_holy_site{};
    std::function<void(Hash event, const Unit&)> formation_report{};
    std::function<void(const Unit&)> formation_signal{};
    std::function<void(Unit&, bool subscribe)> home_subscription{};
    std::function<void(Unit&, Hash city)> created{};
    std::span<const Hash> religion_hashes{};

    [[nodiscard]] Id GetNumExtraPromotions() const noexcept;
    static void ChangeStoredPromotions(Unit&, Id delta) noexcept;
    void SetMilitaryFormation(Unit&, Id formation) const;
    static void SetHomeCityID(Unit&, Hash id) noexcept;
    void SetHomeCityCallback(Unit&) const;
    void SetHomeBuilding(Unit&, Id building) const;
    Id RecomputeCost(const UnitTraining&, Id type) const;

    [[nodiscard]] bool CanBuildUnitsOfDomain(const DistrictProduction*, Id domain,
                                             bool sea_domain_valid = false) const;
    [[nodiscard]] bool Blocked(Id type, PlotCoord, bool stop_at_first) const;
    Unit* CreateUnit(const UnitTraining*, const DistrictProduction*, Id type, PlotCoord location,
                     Id formation, bool use_replacement) const;
};

} // namespace c6
