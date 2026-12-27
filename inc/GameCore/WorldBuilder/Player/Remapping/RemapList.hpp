#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder::Player::Remapping { class Entry; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/Remapping/RemapListType.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player::Remapping {

class RemapList : public GameCore::WorldBuilder::Player::Remapping::RemapListType {
public:
    // XP2 declaration 0x2d6eaf0
    bool Add(const GameCore::WorldBuilder::Player::Remapping::Entry & kEntry);
    // XP2 declaration 0x2d6eb30
    void RemoveTarget(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6eb60
    void RemoveSource(uint uiWBPlayerID);
    // XP2 declaration 0x2d6eb90
    const GameCore::WorldBuilder::Player::Remapping::Entry * FindTarget(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d6ebc0
    const GameCore::WorldBuilder::Player::Remapping::Entry * FindSource(uint uiWBPlayerID) const;
};

} // namespace GameCore::WorldBuilder::Player::Remapping
