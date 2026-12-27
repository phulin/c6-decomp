#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustRockBandLevelImprovement final : public GameEffects::Effects::UnitEffect {
    GameCore::ImprovementTypes m_eImprovementType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d6780
    static const char * GetTypeName();
    // XP2 declaration 0x23d6790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d67a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6860
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d6880
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
