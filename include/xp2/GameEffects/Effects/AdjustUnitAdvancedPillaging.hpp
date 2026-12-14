#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitAdvancedPillaging : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355260
    static const char * GetTypeName();
    // XP2 declaration 0x2355270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b70
    virtual ~AdjustUnitAdvancedPillaging();
    // XP2 declaration 0x24b0120
    AdjustUnitAdvancedPillaging();
private:
    bool m_UseAdvancedPillaging;  // 0x8
};

} // namespace xp2::GameEffects::Effects
