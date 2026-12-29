#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerRandomTechnologyBoostGoodyHut final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::BoostSource m_eSource;
public:
    // XP2 declaration 0x234fdf0
    static const char * GetTypeName();
    // XP2 declaration 0x234fe00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234fe10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ff30
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234ff50
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234ff60
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
