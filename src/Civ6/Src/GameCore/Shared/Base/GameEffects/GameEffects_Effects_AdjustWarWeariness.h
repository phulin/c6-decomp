#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustWarWeariness final : public GameEffects::Effects::PlayerEffect {
    bool m_bEnemy;
    bool m_bDomestic;
    bool m_bOverall;
    int m_iAmount;
public:
    // XP2 declaration 0x235c440
    static const char * GetTypeName();
    // XP2 declaration 0x235c450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235c460
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235c560
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x235c5c0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
