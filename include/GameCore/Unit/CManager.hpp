#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/IManager.hpp"

namespace GameCore::Unit {

class CManager : public GameCore::Unit::IManager {
public:
    CManager();
    ~CManager() override = 0;
    // XP2 declaration 0x2c158d0
    static const char * GetTypeName(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c15930
    static const char * GetTypeName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2c15960
    static const char * GetOwnerName(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c159b0
    static const char * GetOwnerName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2c15a00
    static const char * GetOwnerCivilizationAdjective(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c15a50
    static const char * GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID);
};

} // namespace GameCore::Unit
