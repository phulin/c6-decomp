#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerOpenBordersFromInfluence final : public GameEffects::Effects::PlayerEffect {
    GameCore::PlayerTypes m_OwnerID;
public:
    // XP2 declaration 0x234f5e0
    static const char * GetTypeName();
    // XP2 declaration 0x234f5f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234f600
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234f630
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234f650
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
