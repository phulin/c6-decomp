#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerAdjustSpecificDistrictGrantEnvoys final : public GameEffects::Effects::PlayerEffect {
    GameCore::DistrictTypes m_District;
    int m_Amount;
public:
    // XP2 declaration 0x2370220
    static const char * GetTypeName();
    // XP2 declaration 0x2370230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370240
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370300
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2370320
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
