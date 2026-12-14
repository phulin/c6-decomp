#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictGreatPersonPoints : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x23a4a10
    static const char * GetTypeName();
    // XP2 declaration 0x23a4a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435de0
    virtual ~AdjustDistrictGreatPersonPoints();
    // XP2 declaration 0x2581ed0
    AdjustDistrictGreatPersonPoints();
private:
    GameCore::FixedPoint m_Amount;  // 0x8
    bool m_Type;  // 0xc
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;  // 0x10
};

} // namespace xp2::GameEffects::Effects
