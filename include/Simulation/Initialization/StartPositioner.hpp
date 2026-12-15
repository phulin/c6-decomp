#pragma once

#include "Simulation/Initialization/Types.hpp"

#include <map>
#include <set>

namespace Simulation::Initialization {

enum class StartType : Id { empty, player, leader, civilization, random_major, random_minor };
struct StartPosInfo {
    StartType type;
    Id index = -1;
    bool operator==(const StartPosInfo&) const noexcept;
};

struct StartPositioner {
    std::map<Id, StartPosInfo> positions;
    std::set<Id> starting_plots;
    [[nodiscard]] Id GetStartPosition(StartPosInfo info) const;
    [[nodiscard]] Id GetStartPositionCount(StartPosInfo info) const;
    [[nodiscard]] Id GetStartPositionByIndex(Id index, StartPosInfo info) const;
};

} // namespace Simulation::Initialization
