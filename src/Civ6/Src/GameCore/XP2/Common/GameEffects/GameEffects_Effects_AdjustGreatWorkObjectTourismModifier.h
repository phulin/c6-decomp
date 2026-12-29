#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustGreatWorkObjectTourismModifier final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatWorkObjectTypes m_greatWorkObjectType;
    int m_Amount;
public:
    // XP2 declaration 0x23d13b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d13c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d13d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d1490
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d14b0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
