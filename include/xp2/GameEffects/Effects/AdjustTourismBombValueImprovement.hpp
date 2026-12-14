#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTourismBombValueImprovement : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d74d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d74e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438420
    virtual ~AdjustTourismBombValueImprovement();
    // XP2 declaration 0x260f820
    AdjustTourismBombValueImprovement();
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
