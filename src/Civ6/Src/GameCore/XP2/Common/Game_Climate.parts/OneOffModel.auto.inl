#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::OneOff * OneOffModel::GetOneOffByID(const GameCore::OneOffID kID) const {
    return ClimateData::GetOneOffByID(kID);
}
}
namespace GameCore::Game::Climate {
inline uint OneOffModel::GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetOneOffPlots(kOneOff, kPlots);
}
}
