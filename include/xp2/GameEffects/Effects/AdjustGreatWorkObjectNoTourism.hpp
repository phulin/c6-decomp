#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGreatWorkObjectNoTourism : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d12a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d12b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437a40
    virtual ~AdjustGreatWorkObjectNoTourism();
    // XP2 declaration 0x25f5310
    AdjustGreatWorkObjectNoTourism();
private:
    GameCore::GreatWorkObjectTypes m_greatWorkObjectType;  // 0x8
    bool m_noTourism;  // 0xc
};

} // namespace xp2::GameEffects::Effects
