#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitEnableWallAttackPromotionClass final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitPromotionClassTypes m_PromotionClass;
public:
    // XP2 declaration 0x23d7af0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7b10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7b80
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7ba0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
