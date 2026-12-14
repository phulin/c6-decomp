#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

class Object {
public:
    // XP2 declaration 0x2a280d0
    Object(const GameCore::GameSummary::Object &);
    // XP2 declaration 0x2d37280
    Object();
    // XP2 declaration 0x2d384c0
    Object(GameCore::GameSummary::Object &&);
private:
    xp2::Type<"const int"> InvalidId;
    int Id;  // 0x0
    GameCore::PlayerTypes OwnerPlayer;  // 0x4
    xp2::Type<"GameCore::GameSummary::InternedString"> Type;  // 0x8
    xp2::Type<"GameCore::GameSummary::InternedString"> Name;  // 0x10
    int PlotIndex;  // 0x18
    xp2::Type<"GameCore::GameSummary::InternedString"> ExtraData;  // 0x20
    xp2::Type<"GameCore::GameSummary::InternedString"> Icon;  // 0x28
    xp2::Type<"GameCore::Player::ComponentID"> ComponentId;  // 0x30
};

} // namespace xp2::GameCore::GameSummary
