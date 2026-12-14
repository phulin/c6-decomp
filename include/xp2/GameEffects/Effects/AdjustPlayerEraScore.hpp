#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScore : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5c80
    static const char * GetTypeName();
    // XP2 declaration 0x23a5c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5ca0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5d70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a5dc0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2435fd0
    virtual ~AdjustPlayerEraScore();
    // XP2 declaration 0x2586ad0
    AdjustPlayerEraScore();
private:
    int m_iAmount;  // 0x8
    int m_iMinScore;  // 0xc
};

} // namespace xp2::GameEffects::Effects
