#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DiplomaticYieldSources.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddDiploCombatModifier final : public GameEffects::Effects::PlayerEffect {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iCombatBonus;
    bool m_bReligiousOnly;
public:
    // XP2 declaration 0x23a0b40
    static const char * GetTypeName();
    // XP2 declaration 0x23a0b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a0b60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a0e00
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a0e30
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a0e40
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
