#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class PurchaseProductionInCity final : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2370f10
    static const char * GetTypeName();
    // XP2 declaration 0x2370f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370f30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370f50
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2371070
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2371080
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
