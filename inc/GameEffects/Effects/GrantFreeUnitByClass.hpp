#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantFreeUnitByClass final : public GameEffects::Effects::CityEffect {
    GameCore::UnitPromotionClassTypes m_eClass;
public:
    // XP2 declaration 0x236aff0
    static const char * GetTypeName();
    // XP2 declaration 0x236b000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b010
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236b080
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236b0e0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236b0f0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
