#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/Unit_IManager.h"

namespace GameCore::Unit {

class CManager : public GameCore::Unit::IManager {
public:
    // XP2 declaration 0x2c15810
    static const GameCore::Unit::Instance * GetUnit(const GameCore::Player::ComponentID & kUnitID);
    // XP2 declaration 0x2c15870
    static GameCore::Unit::Instance * EditUnit(const GameCore::Player::ComponentID & kUnitID);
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
