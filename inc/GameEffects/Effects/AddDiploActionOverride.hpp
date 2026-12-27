#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddDiploActionOverride final : public GameEffects::Effects::PlayerEffect {
    GameCore::AI::DiplomaticActions m_eAction;
    GameCore::CivicTypes m_eCivic;
    GameCore::TechTypes m_eTech;
public:
    // XP2 declaration 0x23a09f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a0a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a0a10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a0af0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a0b20
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a0b30
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
