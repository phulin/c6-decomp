#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/DistrictReference.hpp"
#include "GameEffects/Effects/DistrictEffect.hpp"

namespace GameEffects::Effects {

class AdjustDistrictExtraRegionalRange final : public GameEffects::Effects::DistrictEffect {
    int m_Amount;
public:
    // XP2 declaration 0x234a580
    static const char * GetTypeName();
    // XP2 declaration 0x234a590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234a5a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234a620
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234a640
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
