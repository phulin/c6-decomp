#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    bool m_ScaleWithGameSpeed;
public:
    // XP2 declaration 0x236ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x236ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ebf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ece0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236ed40
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236ed50
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
