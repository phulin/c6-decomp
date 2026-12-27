#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass final : public GameEffects::Effects::PlayerEffect {
    GameCore::UnitPromotionClassTypes m_PromotionClass;
public:
    // XP2 declaration 0x2356f70
    static const char * GetTypeName();
    // XP2 declaration 0x2356f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2356f90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357000
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2357020
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
