#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

namespace GameCore::WorldBuilder::Player::Remapping { class Entry; }

namespace GameCore::WorldBuilder::Player::Remapping {

using RemapListType = std::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >;

} // namespace GameCore::WorldBuilder::Player::Remapping

namespace GameCore::WorldBuilder::Player::Remapping { class Entry; }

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

namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore::WorldBuilder::Player::Remapping { class Entry; }
namespace GameCore::WorldBuilder::Player::Remapping { class RemapList; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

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
