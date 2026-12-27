#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EraTypes.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGreatPersonGuarantee final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::EraTypes m_Era;
public:
    // XP2 declaration 0x234cf70
    static const char * GetTypeName();
    // XP2 declaration 0x234cf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234cf90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234d040
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d080
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d090
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
