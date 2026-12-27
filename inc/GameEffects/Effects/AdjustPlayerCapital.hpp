#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerCapital final : public GameEffects::Effects::PlayerEffect {
    GameCore::DistrictTypes m_MoveCapitalDistrict;
    GameCore::ProjectTypes m_MoveCapitalProject;
public:
    // XP2 declaration 0x23d3180
    static const char * GetTypeName();
    // XP2 declaration 0x23d3190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d31a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d3250
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3290
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
