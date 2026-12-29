#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerSendTradeRouteFavorByBonusType final : public GameEffects::Effects::PlayerEffect {
    GameCore::MinorCivBonusTypes m_eMinorCivType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d4ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23d4ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4f00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d4fc0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4ff0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d5020
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
