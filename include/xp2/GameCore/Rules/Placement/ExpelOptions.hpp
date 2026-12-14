#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Rules::Placement {

class ExpelOptions {
public:
    // XP2 declaration 0x2882f80
    ~ExpelOptions();
private:
    xp2::Type<"GameCore::Rules::Placement::ExpelOptions::ExpelFailedHandlerFunc"> ExpelFailedHandler;  // 0x0
    xp2::Type<"GameCore::Rules::Placement::ExpelOptions::ExpelTerrioryCheckFunction"> ExpelTerrioryCheckHandler;  // 0x30
    xp2::Type<"GameCore::Rules::Placement::ExpelOptions::FailureAction"> eOnFailureAction;  // 0x60
    GameCore::Map::UnitLayers eMapLayer;  // 0x64
    xp2::Type<"GameCore::Rules::Placement::ExpelOptions::ExpelReason"> eReason;  // 0x68
    xp2::Type<"GameCore::Player::ComponentID"> kExpeller;  // 0x70
    xp2::Type<"GameCore::Player::ComponentID"> kExpellee;  // 0x78
};

} // namespace xp2::GameCore::Rules::Placement
