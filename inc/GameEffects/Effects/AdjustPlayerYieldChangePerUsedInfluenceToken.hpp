#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerYieldChangePerUsedInfluenceToken final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x2352970
    static const char * GetTypeName();
    // XP2 declaration 0x2352980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352990
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352a50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352aa0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
