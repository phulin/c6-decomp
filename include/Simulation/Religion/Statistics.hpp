#pragma once

#include "Simulation/Religion/Types.hpp"

#include <cstdint>

namespace GameCore::Game { struct Religion; }
namespace GameCore::Player { struct Religion; }

namespace Simulation::Religion {

struct ReligionStats {
    const GameCore::Player::Religion& owner;
    const GameCore::Game::Religion& game;

    [[nodiscard]] Id GetNumBeliefsInReligion() const;
    [[nodiscard]] std::int32_t GetNumCitiesFollowingReligion(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumFollowers(bool founded_only, bool include_minorities) const;
    [[nodiscard]] std::int32_t GetNumForeignCitiesFollowingReligion(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumForeignFollowers(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumDistrictsFollowingReligion(Id district, bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumCitiesFollowingReligionWithWonder(bool founded_only) const;
};

}
