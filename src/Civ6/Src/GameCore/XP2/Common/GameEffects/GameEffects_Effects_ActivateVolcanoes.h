#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GameEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class ActivateVolcanoes final : public GameEffects::Effects::GameEffect {
    int m_Percentage;
public:
    // XP2 declaration 0x23cc680
    static const char * GetTypeName();
    // XP2 declaration 0x23cc690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cc6a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cc730
    virtual bool Apply(GameEffects::GameReference object);
    // XP2 declaration 0x23cc7d0
    virtual bool Remove(GameEffects::GameReference object);
};

} // namespace GameEffects::Effects
