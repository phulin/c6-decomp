#pragma once

#include "Libraries.hpp"

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"
#include "GameEffects/ReligionReference.hpp"

namespace GameEffects {

class IReligionInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24fee20
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::ReligionReference GetReligion() const = 0;
};

} // namespace GameEffects
