#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantPlot final : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236c540
    static const char * GetTypeName();
    // XP2 declaration 0x236c550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c560
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236c600
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236c610
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
