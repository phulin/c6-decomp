#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/City/Growth.hpp"

#include <array>

namespace Simulation::Trade {

using Int = std::int32_t;
using CityID = WorkerCityID;
constexpr CityID no_city{-1, 0xffffffffu};

struct UnitID {
    Int owner = -1;
    std::uint32_t id = 0xffffffffu;
    bool operator==(const UnitID&) const = default;
};

}

namespace GameCore::Trade { struct Manager; }

namespace GameCore::Unit {

struct Trade {
    Trade();
    Trade(const Trade&) = default;
    Trade(Trade&&) = default;
    Trade& operator=(const Trade&) = default;
    Trade& operator=(Trade&&);
    Trade(Simulation::Trade::UnitID parent, Simulation::Trade::Int location = -1, Simulation::Trade::CityID from = Simulation::Trade::no_city, Simulation::Trade::CityID to = Simulation::Trade::no_city)
        : Trade() {
        Initialize(parent);
        plot = location;
        origin = from;
        destination = to;
    }
    void Initialize(Simulation::Trade::UnitID parent);
    void Reset();
    [[nodiscard]] Simulation::Trade::CityID GetLastOriginTradeCity() const;
    Simulation::Trade::UnitID key;
    Simulation::Trade::Int plot = -1;
    Simulation::Trade::CityID origin = Simulation::Trade::no_city, destination = Simulation::Trade::no_city;
    bool delayed_death = false, dead = false, definition = true, trader = true;
    bool formation = true, can_move = true;

    std::array<Simulation::Trade::Int, 5> plunder_immunity{};

    std::uint32_t type_hash = 0xffffffffu;
    [[nodiscard]] Simulation::Trade::CityID GetLastDestinationTradeCity() const;
    bool IsImmuneToPlunder(Simulation::Trade::Int domain) const;
    void IncrementPlunderImmunity(Simulation::Trade::Int domain);
    void DecrementPlunderImmunity(Simulation::Trade::Int domain);
    bool IsOnActiveRoute(const GameCore::Trade::Manager* game) const;
    void SetActiveRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const std::function<void(Simulation::Trade::UnitID)>& report);

public:
    // XP2 declaration 0x2c3e040
    void Destruct();
    // XP2 declaration 0x2c48860
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
