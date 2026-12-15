#pragma once

#include "Simulation/Religion/Types.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <span>

namespace Simulation { struct City; }
namespace Simulation::World { struct Religion; }
namespace GameCore::City { struct Religion; }
namespace GameCore::Game { struct Religion; }
namespace GameCore::Player { struct Religion; }

namespace Simulation::Religion {

struct Site {
    bool allows_holy_city;
    bool present; // HasDistrict(type, true, false) or HasBuilding(type)
};

// The parent and its referenced city and player must outlive the component.
struct CityView {
    const Simulation::City& city;
    const GameCore::Player::Religion& owner;
    Simulation::PlotCoord location;
    std::span<const Site> districts{};
    std::span<const Site> buildings{};
    std::int32_t project_modifier = 0; // Active Project_XP2 row, zero if absent.
    // GetNumDistrictsOfType(type, true, true) by district ID. Missing means zero.
    std::span<const std::int32_t> district_counts{};
    bool has_wonder = false;
};

struct Effects {
    virtual ~Effects() = default;
    virtual void GiveFreeTokenToPlayer(Id sender, Id recipient) = 0;
    virtual void CityChangedReligion(GameCore::City::Religion&, Id previous, Id current) = 0;
    virtual void ReportReligion(const GameCore::City::Religion&, Id current) = 0; // 0x51c84cba
    virtual void PlayerSignal(Id responsible, Id owner, Id current) = 0;
    virtual void SetHasCityConvertedBy(Id owner, Id responsible, const GameCore::City::Religion&) = 0;
    virtual void ReportFollowers(const GameCore::City::Religion&) = 0; // 0x99e85ec6

    // True on a matching alliance definition (hash 0xd71225de) between founders.
    virtual bool ReligiousAlliance(Id first, Id second) const = 0;
    // Pressure from source to target. A reverse route originates at the target.
    // Return zero if the requested directed route does not exist.
    virtual Q8 TradePressure(const GameCore::City::Religion& source, const GameCore::City::Religion& target,
        Id type, bool reverse) const = 0;
};

struct Rules {
    std::int32_t atheism_per_pop = 50;
    std::int32_t holy_city_per_pop = 200;
    std::int32_t adjacent_per_turn = 1;
    std::int32_t holy_city_multiplier = 4;
    std::int32_t holy_site_multiplier = 2;
    std::int32_t adjacent_distance = 10;
    std::int32_t speed_percent = 100;
    bool found_pantheons = true;
    bool found_religions = true;
    Id faith_yield = 5;
    Id pantheon_min_faith = 25;

    [[nodiscard]] Q8 AdjustForGameSpeedInverted(Q8 amount) const;
};

}
