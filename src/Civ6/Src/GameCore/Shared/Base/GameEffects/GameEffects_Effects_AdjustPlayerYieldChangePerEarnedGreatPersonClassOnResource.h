#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::ResourceTypes m_Resource;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x2352640
    static const char * GetTypeName();
    // XP2 declaration 0x2352650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352660
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352790
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23527c0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
