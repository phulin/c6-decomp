#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGreatWorkObjectNoTourism final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatWorkObjectTypes m_greatWorkObjectType;
    bool m_noTourism;
public:
    // XP2 declaration 0x23d12a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d12b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d12c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d1360
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d1380
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
