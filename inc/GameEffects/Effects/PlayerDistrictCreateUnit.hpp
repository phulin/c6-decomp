#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerDistrictCreateUnit final : public GameEffects::Effects::PlayerEffect {
    GameCore::DistrictTypes m_DistrictType;
    GameCore::UnitTypes m_UnitType;
public:
    // XP2 declaration 0x2370990
    static const char * GetTypeName();
    // XP2 declaration 0x23709a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370a20
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370ad0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2370b20
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
