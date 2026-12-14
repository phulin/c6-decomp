#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerValidImprovement : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352150
    static const char * GetTypeName();
    // XP2 declaration 0x2352160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432630
    // XP2 declaration 0x2432660
    virtual ~AdjustPlayerValidImprovement();
    // XP2 declaration 0x24a37e0
    AdjustPlayerValidImprovement();
private:
    xp2::Type<"Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >"> m_Improvements;  // 0x8
};

} // namespace xp2::GameEffects::Effects
