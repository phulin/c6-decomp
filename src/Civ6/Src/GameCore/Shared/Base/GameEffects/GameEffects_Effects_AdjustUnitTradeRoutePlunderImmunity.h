#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitTradeRoutePlunderImmunity final : public GameEffects::Effects::UnitEffect {
    GameCore::DomainTypes m_DomainType;
public:
    // XP2 declaration 0x235bd10
    static const char * GetTypeName();
    // XP2 declaration 0x235bd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235bd30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235bde0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235be00
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
