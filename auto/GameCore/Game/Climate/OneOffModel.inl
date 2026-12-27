#pragma once
#include "GameCore/Game/Climate/OneOffModel.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/OneOffID.hpp"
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
