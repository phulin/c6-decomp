#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

// Native base: public GameCore::City::IManager
class CManager {
public:
    // XP2 declaration 0x286e4d0
    static const char * GetTypeName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e520
    static const char * GetTypeName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e550
    static const char * GetOwnerName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e5d0
    static const char * GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e650
    static const char * GetName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e680
    static const char * GetOwnerName(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x286e6c0
    static const char * GetOwnerName(const GameCore::Player::ComponentID & kID);
};

} // namespace xp2::GameCore::City
