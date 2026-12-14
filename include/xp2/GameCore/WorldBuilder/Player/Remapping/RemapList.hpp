#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Player::Remapping {

// Native base: public GameCore::WorldBuilder::Player::Remapping::RemapListType
class RemapList {
public:
    // XP2 declaration 0x2d6eaf0
    bool Add(const GameCore::WorldBuilder::Player::Remapping::Entry & kEntry);
    // XP2 declaration 0x2d6eb30
    void RemoveTarget(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6eb60
    void RemoveSource(unsigned int uiWBPlayerID);
    // XP2 declaration 0x2d6eb90
    const GameCore::WorldBuilder::Player::Remapping::Entry * FindTarget(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d6ebc0
    const GameCore::WorldBuilder::Player::Remapping::Entry * FindSource(unsigned int uiWBPlayerID) const;
    // XP2 declaration 0x2d6eea0
    RemapList();
    // XP2 declaration 0x2d6ef60
    GameCore::WorldBuilder::Player::Remapping::RemapList & operator=(const GameCore::WorldBuilder::Player::Remapping::RemapList &);
};

} // namespace xp2::GameCore::WorldBuilder::Player::Remapping
