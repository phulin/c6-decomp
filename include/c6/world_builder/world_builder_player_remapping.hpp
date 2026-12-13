#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Remapping::Entry
namespace GameCore::WorldBuilder::Player::Remapping {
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
    GameCore::PlayerTypes eTargetPlayer;  // offset 0x0
    uint uiWorldBuilderPlayerID;  // offset 0x4
    String::Basic szCivilizationType;  // offset 0x8
    String::Basic szLeaderType;  // offset 0x10
    String::Basic szCivilizationLevelType;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Remapping::Manager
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
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Remapping::RemapList
namespace GameCore::WorldBuilder::Player::Remapping {
class RemapList : public GameCore::WorldBuilder::Player::Remapping::RemapListType {
public:
    // XP2 declaration 0x2d6eea0
    RemapList();
    // XP2 declaration 0x2d6ef60
    GameCore::WorldBuilder::Player::Remapping::RemapList & operator=(const GameCore::WorldBuilder::Player::Remapping::RemapList &);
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
}
#endif // XP2 scaffold
