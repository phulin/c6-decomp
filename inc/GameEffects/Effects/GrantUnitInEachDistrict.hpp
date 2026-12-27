#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantUnitInEachDistrict final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitTypes m_UnitType;
    bool m_UniqueOverride;
    bool m_bIgnoreCenter;
public:
    // XP2 declaration 0x236dfa0
    static const char * GetTypeName();
    // XP2 declaration 0x236dfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236e060
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236e130
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236e370
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236e380
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
