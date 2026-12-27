#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct ProposedCombat; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IProposedCombatInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2462910
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameEffects::ProposedCombat * EditCombat() = 0;
    virtual const GameEffects::ProposedCombat * GetCombat() const = 0;
};

} // namespace GameEffects
