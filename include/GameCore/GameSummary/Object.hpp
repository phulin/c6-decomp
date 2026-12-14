#pragma once

#include "GameCore/GameSummary/InternedString.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "XP2/Types.hpp"

namespace GameCore::GameSummary {

class Object {
public:
    // XP2 declaration 0x2a280d0
    Object(const GameCore::GameSummary::Object &);
    // XP2 declaration 0x2d37280
    Object();
    // XP2 declaration 0x2d384c0
    Object(GameCore::GameSummary::Object &&);

    static const int InvalidId = 0;
    int Id;  // 0x0
    GameCore::PlayerTypes OwnerPlayer;  // 0x4
    InternedString Type;  // 0x8
    InternedString Name;  // 0x10
    int PlotIndex;  // 0x18
    InternedString ExtraData;  // 0x20
    InternedString Icon;  // 0x28
    Player::ComponentID ComponentId;  // 0x30
};

} // namespace GameCore::GameSummary
