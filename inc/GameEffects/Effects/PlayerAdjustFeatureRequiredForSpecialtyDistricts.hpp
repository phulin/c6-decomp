#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerAdjustFeatureRequiredForSpecialtyDistricts final : public GameEffects::Effects::PlayerEffect {
    GameCore::FeatureTypes m_eFeatureType;
public:
    // XP2 declaration 0x236fe90
    static const char * GetTypeName();
    // XP2 declaration 0x236fea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236fee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ff50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236ff70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
