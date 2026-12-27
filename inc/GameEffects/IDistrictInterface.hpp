#pragma once

#include "Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore::Player { class ComponentID; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IDistrictInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24569e0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::District::Instance * EditDistrict() = 0;
    virtual const GameCore::District::Instance * GetDistrict() const = 0;
    virtual GameCore::Player::ComponentID GetDistrictComponentId() const = 0;
};

} // namespace GameEffects
