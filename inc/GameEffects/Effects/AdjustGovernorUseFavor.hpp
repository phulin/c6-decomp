#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernorTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGovernorUseFavor final : public GameEffects::Effects::PlayerEffect {
    GameCore::GovernorTypes m_GovernorType;
    bool m_bNeutralize;
    int m_iFavorAmount;
public:
    // XP2 declaration 0x23d0f80
    static const char * GetTypeName();
    // XP2 declaration 0x23d0f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d1160
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d1220
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
