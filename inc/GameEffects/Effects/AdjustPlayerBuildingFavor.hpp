#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBuildingFavor final : public GameEffects::Effects::PlayerEffect {
    GameCore::BuildingTypes m_eBuilding;
    int m_iFavor;
public:
    // XP2 declaration 0x23d3010
    static const char * GetTypeName();
    // XP2 declaration 0x23d3020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3030
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d30f0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3130
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3170
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
