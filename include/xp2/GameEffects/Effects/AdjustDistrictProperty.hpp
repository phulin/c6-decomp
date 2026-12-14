#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234aa20
    static const char * GetTypeName();
    // XP2 declaration 0x234aa30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234aa40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ab30
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234ab80
    virtual bool Remove(GameEffects::DistrictReference object);
    // XP2 declaration 0x2431980
    virtual ~AdjustDistrictProperty();
    // XP2 declaration 0x2483eb0
    AdjustDistrictProperty();
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
