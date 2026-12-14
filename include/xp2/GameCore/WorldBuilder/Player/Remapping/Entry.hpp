#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Player::Remapping {

class Entry {
public:
    // XP2 declaration 0x2d6f000
    ~Entry();
    // XP2 declaration 0x2d6f0c0
    GameCore::WorldBuilder::Player::Remapping::Entry & operator=(const GameCore::WorldBuilder::Player::Remapping::Entry &);
    // XP2 declaration 0x2d6f2f0
    Entry(const GameCore::WorldBuilder::Player::Remapping::Entry &);
    // XP2 declaration 0x2d70b80
    Entry();
private:
    GameCore::PlayerTypes eTargetPlayer;  // 0x0
    unsigned int uiWorldBuilderPlayerID;  // 0x4
    String::Basic szCivilizationType;  // 0x8
    String::Basic szLeaderType;  // 0x10
    String::Basic szCivilizationLevelType;  // 0x18
};

} // namespace xp2::GameCore::WorldBuilder::Player::Remapping
