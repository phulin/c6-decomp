#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddBelief : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23438c0
    static const char * GetTypeName();
    // XP2 declaration 0x23438d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343910
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23439a0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23439c0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23439d0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2430e30
    virtual ~AddBelief();
    // XP2 declaration 0x2468a70
    AddBelief();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
