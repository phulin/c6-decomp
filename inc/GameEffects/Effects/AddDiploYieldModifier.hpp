#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DiplomaticYieldSources.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddDiploYieldModifier final : public GameEffects::Effects::PlayerEffect {
    GameCore::DiplomaticYieldSources m_eSource;
    GameCore::YieldTypes m_eYield;
    int m_iTurnsActive;
    int m_iYieldModifier;
    bool m_bStackWithOtherDiploYieldModifiers;
public:
    // XP2 declaration 0x23a1130
    static const char * GetTypeName();
    // XP2 declaration 0x23a1140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1150
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a1430
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a1460
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a1490
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
