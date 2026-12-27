#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantFreeUnitInCity final : public GameEffects::Effects::CityEffect {
    GameCore::UnitTypes m_UnitType;
    int m_Amount;
    bool m_AllowUniqueOverride;
public:
    // XP2 declaration 0x236b380
    static const char * GetTypeName();
    // XP2 declaration 0x236b390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b3a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236b490
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236b510
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236b520
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
