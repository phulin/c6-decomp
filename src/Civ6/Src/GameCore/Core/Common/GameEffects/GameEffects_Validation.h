#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class Validation {
    GameEffects::Instance & m_GameEffects;
public:
    // XP2 declaration 0x233d5b0
    Validation(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x233d5c0
    ~Validation() = default;
    // XP2 declaration 0x2328ad0
    void PreInit_Database_CheckDynamicModifiers();
    // XP2 declaration 0x2328db0
    void PostInit_CheckCachedModifierDefinitions();
    // XP2 declaration 0x233d790
    int Check_NoCityReferences(GameCore::City::Instance * pCity);
    // XP2 declaration 0x233db60
    int Check_NoDistrictReferences(GameCore::District::Instance * pDistrict);
    // XP2 declaration 0x233dca0
    int Check_NoPlayerReferences(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x233dde0
    int Check_NoUnitReferences(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x233d8d0
    void LogAllReferences(const GameEffects::ModifierObjectReference & o);
private:
    Validation(const GameEffects::Validation &);
    Validation(GameEffects::Validation &&);
    GameEffects::Validation & operator=(const GameEffects::Validation &);
    GameEffects::Validation & operator=(GameEffects::Validation &&);
};

} // namespace GameEffects
