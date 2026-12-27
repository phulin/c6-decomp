#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantHealAfterAction final : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236b9a0
    static const char * GetTypeName();
    // XP2 declaration 0x236b9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b9c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236b9e0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236ba00
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
