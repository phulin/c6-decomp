#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitGreatPeoplePointsPerKill final : public GameEffects::Effects::UnitEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
    int m_Amount;
public:
    // XP2 declaration 0x2357cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2357d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357d60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357e20
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357e40
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
