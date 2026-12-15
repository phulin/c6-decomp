#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/ComponentID.hpp"

#include <cstdint>
#include <functional>

namespace Simulation::Initialization { struct UnitType; }

namespace GameCore::Rules::Placement {

struct ExpelOptions {
    using Failure = std::function<std::int32_t(GameCore::Unit::Instance*, Simulation::PlotCoord, ExpelOptions*)>;
    using Check = std::function<bool(ExpelOptions*, const GameCore::Map::IInstance::Plot*, const GameCore::Unit::Instance*,
                                     const Simulation::Initialization::UnitType*)>;
    std::int32_t mode, filter, reason;
    Failure failure{};
    Check check{};
    GameCore::Player::ComponentID expeller{-1, 0, UINT32_MAX}, expelled{-1, 0, UINT32_MAX};
    ExpelOptions();
    void SetExpeller(GameCore::Player::ComponentID);
    void SetFailureAction(std::int32_t);
    void Clear();

public:
    // XP2 declaration 0x2882f80
    void Destruct();
};

} // namespace GameCore::Rules::Placement
