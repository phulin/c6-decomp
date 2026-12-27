#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitBypassWallsPromotionClass final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitPromotionClassTypes m_PromotionClass;
public:
    // XP2 declaration 0x23d7890
    static const char * GetTypeName();
    // XP2 declaration 0x23d78a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d78b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7920
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7940
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
