#pragma once

#include "Libraries.hpp"

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IUnitDeathInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2556550
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameCore::UnitTypes GetVictimUnitType() const = 0;
    virtual const GameCore::PlayerTypes GetVictimPlayerType() const = 0;
    virtual const GameCore::UnitTypes GetKillerUnitType() const = 0;
    virtual const GameCore::DistrictTypes GetKillerDistrictType() const = 0;
    virtual const GameCore::PlayerTypes GetKillerPlayerType() const = 0;
    virtual const int GetTurnOfDeath() const = 0;
};

} // namespace GameEffects
