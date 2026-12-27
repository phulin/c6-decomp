#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustTourismBombValueImprovement final : public GameEffects::Effects::UnitEffect {
    GameCore::ImprovementTypes m_eImprovementType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d74d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d74e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d74f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d75b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d75d0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
