#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class ImprovementReference {
public:
    // XP2 declaration 0x23de010
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x23de0a0
    bool operator<(const GameEffects::ImprovementReference & other) const;
    // XP2 declaration 0x242fe30
    ImprovementReference(const GameEffects::ImprovementReference &);
private:
    xp2::Type<"GameCore::Player::CityID"> CityId;  // 0x0
    int PlotIndex;  // 0x8
    GameCore::ImprovementTypes eImprovement;  // 0xc
    GameCore::PlayerTypes ePlayerId;  // 0x10
};

} // namespace xp2::GameEffects
