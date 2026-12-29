#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerAddChopYield final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
    GameCore::YieldTypes m_eYield;
    GameCore::FeatureTypes m_eFeature;
public:
    // XP2 declaration 0x23d2440
    static const char * GetTypeName();
    // XP2 declaration 0x23d2450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2460
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2550
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2570
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2590
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
