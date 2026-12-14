#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class Validation {
public:
    // XP2 declaration 0x2328ad0
    void PreInit_Database_CheckDynamicModifiers();
    // XP2 declaration 0x2328db0
    void PostInit_CheckCachedModifierDefinitions();
    // XP2 declaration 0x233d5c0
    ~Validation();
    // XP2 declaration 0x233d790
    int Check_NoCityReferences(GameCore::City::Instance * pCity);
    // XP2 declaration 0x233d8d0
    void LogAllReferences(const GameEffects::ModifierObjectReference & o);
    // XP2 declaration 0x233db60
    int Check_NoDistrictReferences(GameCore::District::Instance * pDistrict);
    // XP2 declaration 0x233dca0
    int Check_NoPlayerReferences(GameCore::Player::Instance * pPlayer);
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x0
};

} // namespace xp2::GameEffects
