#pragma once

#include "Libraries.hpp"

namespace GameCore::Governor { class Instance; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/GovernorTypes.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IGovernorInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2583550
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Governor::Instance * EditGovernor() = 0;
    virtual const GameCore::Governor::Instance * GetGovernor() const = 0;
    virtual GameCore::Player::ComponentID GetGovernorComponentId() const = 0;
    virtual GameCore::GovernorTypes GetGovernorType() const = 0;
};

} // namespace GameEffects
