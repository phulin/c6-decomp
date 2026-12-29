#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantRandomTechnologyBoostsOnNewEra final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    bool m_ApplyImmediately;
public:
    // XP2 declaration 0x236ce10
    static const char * GetTypeName();
    // XP2 declaration 0x236ce20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ce30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236cee0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236cf00
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
