#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player::Remapping {

class Entry {
public:
    GameCore::PlayerTypes eTargetPlayer;
    uint uiWorldBuilderPlayerID;
    ::String::Basic szCivilizationType;
    ::String::Basic szLeaderType;
    ::String::Basic szCivilizationLevelType;
};

} // namespace GameCore::WorldBuilder::Player::Remapping
