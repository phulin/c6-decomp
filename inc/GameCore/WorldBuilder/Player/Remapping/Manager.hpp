#pragma once

#include "Libraries.hpp"

namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore::WorldBuilder::Player::Remapping { class Entry; }
namespace GameCore::WorldBuilder::Player::Remapping { class RemapList; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/IDatabasePtr.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player::Remapping {

class Manager {
public:
    // XP2 declaration 0x2d6ebf0
    static void ClearList();
    // XP2 declaration 0x2d6ec00
    static void SetList(const GameCore::WorldBuilder::Player::Remapping::RemapList & kList);
    // XP2 declaration 0x2d6ec20
    static const GameCore::WorldBuilder::Player::Remapping::RemapList & GetList();
    // XP2 declaration 0x2d6ec30
    static GameCore::WorldBuilder::Player::Remapping::RemapList & EditList();
    // XP2 declaration 0x2d6ec40
    static const GameCore::WorldBuilder::Player::Remapping::Entry * FindTarget(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6ec50
    static const GameCore::WorldBuilder::Player::Remapping::Entry * FindSource(uint eWBPlayerID);
    // XP2 declaration 0x2d6ec60
    static bool ReadFromSerializationDatabase(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d6ecc0
    static bool ResolveRemapping(const GameCore::Configuration::Game::Instance & kConfig);
};

} // namespace GameCore::WorldBuilder::Player::Remapping
