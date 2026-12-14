#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTourismFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5510
    static const char * GetTypeName();
    // XP2 declaration 0x23d5520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24380e0
    virtual ~AdjustPlayerTourismFavor();
    // XP2 declaration 0x2606c60
    AdjustPlayerTourismFavor();
private:
    int m_iTourism;  // 0x8
    int m_iFavor;  // 0xc
};

} // namespace xp2::GameEffects::Effects
