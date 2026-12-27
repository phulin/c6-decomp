#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/List.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class ITeamInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x245d690
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameCore::TeamTypes GetTeam() const = 0;
    virtual const GameCore::Player::List * GetTeamPlayers() const = 0;
};

} // namespace GameEffects
