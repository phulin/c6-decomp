#pragma once

#include "Libraries.hpp"

#include "GameCore/GameSummary/InternedString.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::GameSummary {

class Object {
public:
    static const int InvalidId = 0;
    int Id;
    GameCore::PlayerTypes OwnerPlayer;
    GameCore::GameSummary::InternedString Type;
    GameCore::GameSummary::InternedString Name;
    int PlotIndex;
    GameCore::GameSummary::InternedString ExtraData;
    GameCore::GameSummary::InternedString Icon;
    GameCore::Player::ComponentID ComponentId;
};

} // namespace GameCore::GameSummary
