#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

// Native base: protected virtual GameCore::Game::Climate::ClimateData
class OneOffModel {
protected:
    // XP2 declaration 0x2730d20
    OneOffModel();
public:
    // XP2 declaration 0x2730d90
    ~OneOffModel();
    // XP2 declaration 0x2cb74f0
    const GameCore::Game::Climate::OneOff * GetOneOffByID(const GameCore::OneOffID kID) const;
    // XP2 declaration 0x2cb7520
    unsigned int GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
};

} // namespace xp2::GameCore::Game::Climate
