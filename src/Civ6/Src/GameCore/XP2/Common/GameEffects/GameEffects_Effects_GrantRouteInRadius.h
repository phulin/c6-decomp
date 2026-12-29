#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class GrantRouteInRadius : public GameEffects::Effects::BaseEffect {
    int m_iRadius;
    GameCore::RouteTypes m_eRoute;
public:
    // XP2 declaration 0x261fa80
    GrantRouteInRadius() = default;
    GrantRouteInRadius(const GameEffects::Effects::GrantRouteInRadius &);
    GrantRouteInRadius(GameEffects::Effects::GrantRouteInRadius &&);
    GameEffects::Effects::GrantRouteInRadius & operator=(const GameEffects::Effects::GrantRouteInRadius &);
    GameEffects::Effects::GrantRouteInRadius & operator=(GameEffects::Effects::GrantRouteInRadius &&);
    // XP2 declaration 0x2438bc0
    virtual ~GrantRouteInRadius() = default;
    // XP2 declaration 0x23dd170
    static const char * GetTypeName();
    // XP2 declaration 0x23dd180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dd190
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23dd250
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23dd450
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
