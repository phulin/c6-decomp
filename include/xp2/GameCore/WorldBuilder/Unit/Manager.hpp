#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

class Manager {
public:
    // XP2 declaration 0x2d73fe0
    Manager();
    // XP2 declaration 0x2d73ff0
    ~Manager();
    // XP2 declaration 0x2d74000
    void Initialize();
    // XP2 declaration 0x2d74010
    void Uninitialize();
    // XP2 declaration 0x2d74020
    GameCore::Player::UnitID Create(GameCore::UnitTypes eUnit, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d74130
    void Remove(const GameCore::Player::UnitID & kUnit);
    // XP2 declaration 0x2d741e0
    void RemoveAll(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d74310
    static GameCore::WorldBuilder::Unit::Manager & GetInstance();
};

} // namespace xp2::GameCore::WorldBuilder::Unit
