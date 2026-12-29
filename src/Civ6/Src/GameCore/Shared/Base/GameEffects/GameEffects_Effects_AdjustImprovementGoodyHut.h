#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustImprovementGoodyHut final : public GameEffects::Effects::PlayerEffect {
    GameCore::ImprovementTypes m_Improvement;
    GameCore::ImprovementTypes m_GoodyHutImprovement;
public:
    // XP2 declaration 0x234d620
    static const char * GetTypeName();
    // XP2 declaration 0x234d630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234d640
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234d6f0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d710
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
