#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player::Operations {

class Manager {
public:
    // XP2 declaration 0x2b562f0
    // DWARF: static AutoVariableString toString(const GameCore::Player::Operations::Request & kRequest);
    static xp2::Type<"AutoVariableString"> toString(const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2b567e0
    static const char * GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize);
    // XP2 declaration 0x2b56970
    static const char * GetSafeKeyName(unsigned int uiKey);
    // XP2 declaration 0x2b56d50
    static void Uninitialize();
};

} // namespace xp2::GameCore::Player::Operations
