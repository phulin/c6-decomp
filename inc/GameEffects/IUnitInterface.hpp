#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IUnitInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2456a20
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Unit::Instance * EditUnit() = 0;
    virtual const GameCore::Unit::Instance * GetUnit() const = 0;
    virtual GameCore::Player::ComponentID GetUnitComponentId() const = 0;
};

} // namespace GameEffects
