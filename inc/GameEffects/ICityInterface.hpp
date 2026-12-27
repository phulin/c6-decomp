#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class ComponentID; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class ICityInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24569c0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::City::Instance * EditCity() = 0;
    virtual const GameCore::City::Instance * GetCity() const = 0;
    virtual GameCore::Player::ComponentID GetCityComponentId() const = 0;
};

} // namespace GameEffects
