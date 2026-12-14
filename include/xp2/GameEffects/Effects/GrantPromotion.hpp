#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPromotion : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236c770
    static const char * GetTypeName();
    // XP2 declaration 0x236c780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434790
    // XP2 declaration 0x24347c0
    virtual ~GrantPromotion();
    // XP2 declaration 0x24ecd10
    GrantPromotion();
private:
    xp2::Type<"Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> >"> m_Promotions;  // 0x8
};

} // namespace xp2::GameEffects::Effects
