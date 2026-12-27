#pragma once

#include "Libraries.hpp"

namespace GameCore::Combat { class Results; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class ICombatResultsInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x245cd80
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameCore::Combat::Results * GetCombatResults() const = 0;
};

} // namespace GameEffects
