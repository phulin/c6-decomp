#pragma once

#include "Libraries.hpp"

#include "GameEffects/AllianceReference.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IAllianceInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2561e60
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::AllianceReference GetAlliance() const = 0;
};

} // namespace GameEffects
