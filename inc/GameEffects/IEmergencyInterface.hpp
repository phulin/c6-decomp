#pragma once

#include "Libraries.hpp"

#include "GameEffects/EmergencyReference.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IEmergencyInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x25672b0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::EmergencyReference GetEmergency() const = 0;
};

} // namespace GameEffects
