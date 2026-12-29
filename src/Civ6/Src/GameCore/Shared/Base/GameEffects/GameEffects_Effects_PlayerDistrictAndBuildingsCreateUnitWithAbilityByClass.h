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

class PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass final : public GameEffects::Effects::PlayerEffect {
    GameCore::DistrictTypes m_DistrictType;
    GameCore::UnitPromotionClassTypes m_UnitPromotionClassTypes;
    GameCore::UnitAbilityTypes m_UnitAbilityType;
public:
    // XP2 declaration 0x23707f0
    static const char * GetTypeName();
    // XP2 declaration 0x2370800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370840
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370930
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2370960
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
