#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGovernmentSlots : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d0a30
    static const char * GetTypeName();
    // XP2 declaration 0x23d0a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437990
    // XP2 declaration 0x24379c0
    virtual ~AdjustGovernmentSlots();
    // XP2 declaration 0x25f3b80
    AdjustGovernmentSlots();
private:
    GameCore::GovernmentTypes m_GovernmentType;  // 0x8
    xp2::Type<"Types::Vector<GameCore::GovernmentSlotTypes, Types::LinearAlloc::Default<1, 0> >"> m_GovernmentSlotTypes;  // 0x10
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_Amounts;  // 0x28
};

} // namespace xp2::GameEffects::Effects
