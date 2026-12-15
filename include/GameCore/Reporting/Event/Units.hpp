#pragma once

#include "XP2/Types.hpp"
#include <map>
#include <variant>

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Reporting::Event {

class UnitMoved {
public:
    using ParameterMap = std::map<std::uint32_t, std::variant<GameCore::Player::ComponentID, Simulation::PlotCoord, bool, std::uint32_t>>;
    UnitMoved(GameCore::Player::ComponentID unit, Simulation::PlotCoord location, bool from_visible, bool to_visible,
              std::uint32_t state_change, GameCore::Player::ComponentID parent);
    [[nodiscard]] const ParameterMap& Get() const;
private:
    ParameterMap parameters;

public:
    // XP2 declaration 0x2c439e0
    void Destruct();
};

} // namespace GameCore::Reporting::Event
