#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IPlayerInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2456a00
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Player::Instance * EditPlayer() = 0;
    virtual const GameCore::Player::Instance * GetPlayer() const = 0;
    virtual const GameCore::PlayerTypes GetPlayerId() const = 0;
};

} // namespace GameEffects
