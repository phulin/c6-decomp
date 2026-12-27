#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Instance; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IGameInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2459c00
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Game::Instance * EditGame() = 0;
    virtual const GameCore::Game::Instance * GetGame() const = 0;
};

} // namespace GameEffects
