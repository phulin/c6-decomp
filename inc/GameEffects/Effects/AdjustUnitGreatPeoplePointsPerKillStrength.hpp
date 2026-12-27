#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitGreatPeoplePointsPerKillStrength final : public GameEffects::Effects::UnitEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
    int m_Amount;
public:
    // XP2 declaration 0x2357e60
    static const char * GetTypeName();
    // XP2 declaration 0x2357e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357e80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357f40
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357f60
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
