#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::Operations::HandlerEntry
namespace GameCore::Player::Operations {
struct HandlerEntry {
public:
    // XP2 declaration 0x2b598f0
    HandlerEntry();
    // XP2 declaration 0x2b59a30
    GameCore::Player::Operations::HandlerEntry & operator=(const GameCore::Player::Operations::HandlerEntry &);
    // XP2 declaration 0x2b59a70
    ~HandlerEntry();
    // XP2 declaration 0x2b5a3e0  stock constructor
    HandlerEntry(const GameCore::Player::Operations::HandlerEntry &);
    GameCore::Player::Operations::Types::TypeHash m_uiID;  // offset 0x0
    String::BasicA m_szID;  // offset 0x8
    GameCore::Player::Operations::CreateHandlerFunc m_kCreator;  // offset 0x10
};
}
#endif // XP2 scaffold
