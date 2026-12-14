#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class GrantCityOwnerInfluenceTokenWonder : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2369bd0
    static const char * GetTypeName();
    // XP2 declaration 0x2369be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369bf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2369c70
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2369c90
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2434390
    virtual ~GrantCityOwnerInfluenceTokenWonder();
    // XP2 declaration 0x24e29c0
    GrantCityOwnerInfluenceTokenWonder();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
