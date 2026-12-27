#pragma once

#include "Libraries.hpp"

#include "GameEffects/BeliefReference.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IBeliefInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24d1530
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::BeliefReference GetBelief() const = 0;
};

} // namespace GameEffects
