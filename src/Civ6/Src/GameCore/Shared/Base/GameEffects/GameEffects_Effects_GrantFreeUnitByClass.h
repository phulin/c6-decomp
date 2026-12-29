#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantFreeUnitByClass final : public GameEffects::Effects::CityEffect {
    GameCore::UnitPromotionClassTypes m_eClass;
public:
    // XP2 declaration 0x236aff0
    static const char * GetTypeName();
    // XP2 declaration 0x236b000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b010
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236b080
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236b0e0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236b0f0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
