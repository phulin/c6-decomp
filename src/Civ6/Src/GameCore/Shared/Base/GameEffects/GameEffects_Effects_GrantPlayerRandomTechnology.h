#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class GrantPlayerRandomTechnology final : public GameEffects::Effects::BaseEffect {
    int m_Amount;
public:
    // XP2 declaration 0x236bdc0
    static const char * GetTypeName();
    // XP2 declaration 0x236bdd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236bde0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236be60
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236bea0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
