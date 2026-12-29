#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustCondemnProhibited final : public GameEffects::Effects::BaseEffect {
    bool m_Prohibited;
    GameCore::ReligionTypes m_eReligion;
public:
    // XP2 declaration 0x23cfa80
    static const char * GetTypeName();
    // XP2 declaration 0x23cfa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cfaa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cfb60
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23cfba0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
