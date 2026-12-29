#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustAnyoneCondemnsFavor final : public GameEffects::Effects::BaseEffect {
    int m_iAmount;
    GameCore::ReligionTypes m_eReligion;
public:
    // XP2 declaration 0x23cd9a0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cd9c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cda80
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23cdac0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
