#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/City/Growth.hpp"

#include <array>

namespace c6::trade {

using Int = std::int32_t;
using CityID = WorkerCityID;
constexpr CityID no_city{-1, 0xffffffffu};

struct UnitID {
    Int owner = -1;
    std::uint32_t id = 0xffffffffu;
    bool operator==(const UnitID&) const = default;
};

struct Manager;

struct Unit {
    Unit();
    Unit(const Unit&) = default;
    Unit(Unit&&) = default;
    Unit& operator=(const Unit&) = default;
    Unit& operator=(Unit&&);
    Unit(UnitID parent, Int location = -1, CityID from = no_city, CityID to = no_city)
        : Unit() {
        Initialize(parent);
        plot = location;
        origin = from;
        destination = to;
    }
    void Initialize(UnitID parent);
    void Reset();
    [[nodiscard]] CityID GetLastOriginTradeCity() const;
    UnitID key;
    Int plot = -1;
    CityID origin = no_city, destination = no_city;
    bool delayed_death = false, dead = false, definition = true, trader = true;
    bool formation = true, can_move = true;

    std::array<Int, 5> plunder_immunity{};

    std::uint32_t type_hash = 0xffffffffu;
    [[nodiscard]] CityID GetLastDestinationTradeCity() const;
    bool IsImmuneToPlunder(Int domain) const;
    void IncrementPlunderImmunity(Int domain);
    void DecrementPlunderImmunity(Int domain);
    bool IsOnActiveRoute(const Manager* game) const;
    void SetActiveRoute(CityID from, CityID to, const std::function<void(UnitID)>& report);

public:
    // XP2 declaration 0x2c3e040
    void Destruct();
    // XP2 declaration 0x2c48860
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace c6::trade
