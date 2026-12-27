#pragma once

#include "Libraries.hpp"

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IRandomInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x254e760
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual int GetRandomValue(int) const = 0;
};

} // namespace GameEffects
