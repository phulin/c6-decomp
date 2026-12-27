#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore { class OneOffID; }

#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "uint.hpp"

namespace GameCore::Game::Climate {

class OneOffModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x2cb74f0
    const GameCore::Game::Climate::OneOff * GetOneOffByID(const GameCore::OneOffID kID) const;
    uint GetOneOffPlots(const GameCore::OneOffID, GameCore::Game::Climate::PlotIndexVector &) const;
    // XP2 declaration 0x2cb7520
    uint GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
protected:
    // XP2 declaration 0x2730d20
    OneOffModel();
    OneOffModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate
