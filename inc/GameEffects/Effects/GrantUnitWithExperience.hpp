#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantUnitWithExperience final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitTypes m_UnitType;
    int m_Experience;
    bool m_UniqueOverride;
public:
    // XP2 declaration 0x236e8b0
    static const char * GetTypeName();
    // XP2 declaration 0x236e8c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236e960
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ea50
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236ebb0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236ebc0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
