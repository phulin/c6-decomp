#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGamePromotionClass final : public GameEffects::Effects::PlayerEffect {
    GameCore::UnitPromotionClassTypes m_PromotionClass;
public:
    // XP2 declaration 0x23d7ca0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7cc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7d30
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d7d50
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
