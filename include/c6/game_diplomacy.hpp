#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>
namespace GameCore::Game {
struct DiplomaticRelationship<GameCore::PlayerTypes> {
public:
    /* template argument T = GameCore::PlayerTypes */
    GameCore::PlayerTypes Value;  // offset 0x0
    int GameTurn;  // offset 0x4
    // XP2 declaration 0x29874b0
    DiplomaticRelationship();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>
namespace GameCore::Game {
struct DiplomaticRelationship<GameCore::TechTypes> {
public:
    /* template argument T = GameCore::TechTypes */
    GameCore::TechTypes Value;  // offset 0x0
    int GameTurn;  // offset 0x4
    // XP2 declaration 0x2987cb0
    DiplomaticRelationship();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>
namespace GameCore::Game {
struct DiplomaticRelationship<GameCore::WarTypes> {
public:
    /* template argument T = GameCore::WarTypes */
    GameCore::WarTypes Value;  // offset 0x0
    int GameTurn;  // offset 0x4
    // XP2 declaration 0x2987d60
    DiplomaticRelationship();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelationship<bool>
namespace GameCore::Game {
struct DiplomaticRelationship<bool> {
public:
    /* template argument T = bool */
    bool Value;  // offset 0x0
    int GameTurn;  // offset 0x4
    // XP2 declaration 0x2987c40
    DiplomaticRelationship();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelationship<int>
namespace GameCore::Game {
struct DiplomaticRelationship<int> {
public:
    /* template argument T = int */
    int Value;  // offset 0x0
    int GameTurn;  // offset 0x4
    // XP2 declaration 0x2987e80
    DiplomaticRelationship();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GrievanceLogItem
namespace GameCore::Game {
struct GrievanceLogItem {
public:
    // XP2 declaration 0x298a490  stock constructor
    GrievanceLogItem(const GameCore::Game::GrievanceLogItem &);
    // XP2 declaration 0x298a560  stock constructor
    GrievanceLogItem(GameCore::Game::GrievanceLogItem &&);
    // XP2 declaration 0x298a660
    ~GrievanceLogItem();
    // XP2 declaration 0x2992700
    GrievanceLogItem();
    // XP2 declaration 0x2988a30
    AutoVariableString toString() const;
    GameCore::PlayerTypes m_eTarget;  // offset 0x0
    GameCore::PlayerTypes m_eInitiator;  // offset 0x4
    int m_iGameTurn;  // offset 0x8
    int m_iAmount;  // offset 0xc
    String::Basic m_szDescriptionKey;  // offset 0x10
    String::Basic m_szDescArgKey;  // offset 0x18
};
}
#endif // XP2 scaffold
