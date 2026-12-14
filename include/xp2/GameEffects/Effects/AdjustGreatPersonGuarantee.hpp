#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGreatPersonGuarantee : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234cf70
    static const char * GetTypeName();
    // XP2 declaration 0x234cf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431de0
    virtual ~AdjustGreatPersonGuarantee();
    // XP2 declaration 0x248e040
    AdjustGreatPersonGuarantee();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;  // 0x8
    GameCore::EraTypes m_Era;  // 0xc
};

} // namespace xp2::GameEffects::Effects
