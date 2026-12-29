#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerBanUnitProductionYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_eProductionYield;
public:
    // XP2 declaration 0x23d2bd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d2be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2c40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2cb0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2cd0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2cf0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
