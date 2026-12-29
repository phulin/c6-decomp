#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustPopulationFromPlot final : public GameEffects::Effects::BaseEffect {
    int m_Amount;
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x23534e0
    static const char * GetTypeName();
    // XP2 declaration 0x23534f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2353500
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23535d0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2353680
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2353690
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
